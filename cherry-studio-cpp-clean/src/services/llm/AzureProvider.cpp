#include "AzureProvider.h"
#include "infrastructure/Logger.h"
#include "services/http/HttpClient.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace cs {

AzureProvider::AzureProvider() : api_base_(""), resource_name_(""), api_version_("2024-02-15-preview") {}

bool AzureProvider::Authenticate(const std::string& api_key) {
    api_key_ = api_key;
    CS_LOG_INFO("AzureProvider", "Authentication successful");
    return true;
}

void AzureProvider::SetResourceName(const std::string& resource_name) {
    resource_name_ = resource_name;
    // 构建 Azure OpenAI API 基础 URL
    api_base_ = "https://" + resource_name_ + ".openai.azure.com";
}

void AzureProvider::SetApiVersion(const std::string& api_version) {
    api_version_ = api_version;
}

LLMResponse AzureProvider::Call(const LLMRequest& request) {
    if (resource_name_.empty()) {
        CS_LOG_ERROR("AzureProvider", "Resource name not set. Call SetResourceName() first.");
        return LLMResponse{};
    }
    
    try {
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("api-key", api_key_);
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("User-Agent", "CherryStudioAzure/1.0");

        json j;
        j["model"] = request.model_id.empty() ? "gpt-4" : request.model_id;
        j["temperature"] = request.temperature;
        j["top_p"] = request.top_p;
        j["max_tokens"] = request.max_tokens;
        j["frequency_penalty"] = request.frequency_penalty;
        j["presence_penalty"] = request.presence_penalty;
        if (!request.stop_sequences.empty()) {
            j["stop"] = request.stop_sequences;
        }
        j["stream"] = false;
        j["messages"] = json::array();
        
        for (const auto& m : request.messages) {
            json jm;
            jm["role"] = m.role;
            jm["content"] = m.content;
            if (m.tool_call_id.has_value()) {
                jm["tool_call_id"] = m.tool_call_id.value();
            }
            if (m.name.has_value()) {
                jm["name"] = m.name.value();
            }
            j["messages"].push_back(jm);
        }

        // 工具调用
        if (request.tools.has_value()) {
            j["tools"] = request.tools.value();
        }
        if (request.tool_choice.has_value()) {
            j["tool_choice"] = request.tool_choice.value();
        }

        // 合并自定义参数
        for (auto& [key, value] : request.custom_params.items()) {
            j[key] = value;
        }

        std::string url = api_base_ + "/openai/deployments/" + j["model"].get<std::string>() + "/chat/completions?api-version=" + api_version_;
        auto resp = http.PostJson(url, j.dump());
        if (resp.status_code != 200) {
            CS_LOG_ERROR("AzureProvider", "HTTP error: " + std::to_string(resp.status_code) + ", body: " + resp.body);
            return LLMResponse{};
        }

        json rj = json::parse(resp.body);
        std::string content;
        nlohmann::json tool_calls;

        if (rj.contains("choices") && rj["choices"].is_array() && !rj["choices"].empty()) {
            auto& choice = rj["choices"][0];
            if (choice.contains("message")) {
                auto& msg = choice["message"];
                if (msg.contains("content")) {
                    content = msg["content"].get<std::string>();
                }
                if (msg.contains("tool_calls")) {
                    tool_calls = msg["tool_calls"];
                }
            }
        }

        LLMResponse out;
        out.content = content;
        
        if (rj.contains("usage")) {
            out.prompt_tokens = rj["usage"].value("prompt_tokens", 0);
            out.completion_tokens = rj["usage"].value("completion_tokens", 0);
        }
        if (rj.contains("choices") && rj["choices"].is_array() && !rj["choices"].empty()) {
            out.finish_reason = rj["choices"][0].value("finish_reason", "");
        }

        if (!tool_calls.is_null()) {
            out.tool_calls = tool_calls;
        }

        return out;
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("AzureProvider", std::string("Exception: ") + ex.what());
        return LLMResponse{};
    }
}

void AzureProvider::CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) {
    if (resource_name_.empty()) {
        CS_LOG_ERROR("AzureProvider", "Resource name not set. Call SetResourceName() first.");
        return;
    }
    
    try {
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("api-key", api_key_);
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("User-Agent", "CherryStudioAzure/1.0");

        json j;
        j["model"] = request.model_id.empty() ? "gpt-4" : request.model_id;
        j["temperature"] = request.temperature;
        j["top_p"] = request.top_p;
        j["max_tokens"] = request.max_tokens;
        j["frequency_penalty"] = request.frequency_penalty;
        j["presence_penalty"] = request.presence_penalty;
        if (!request.stop_sequences.empty()) {
            j["stop"] = request.stop_sequences;
        }
        j["stream"] = true;
        j["stream_options"] = {{"include_usage", true}};
        j["messages"] = json::array();
        
        for (const auto& m : request.messages) {
            json jm;
            jm["role"] = m.role;
            jm["content"] = m.content;
            if (m.tool_call_id.has_value()) {
                jm["tool_call_id"] = m.tool_call_id.value();
            }
            if (m.name.has_value()) {
                jm["name"] = m.name.value();
            }
            j["messages"].push_back(jm);
        }

        // 工具调用
        if (request.tools.has_value()) {
            j["tools"] = request.tools.value();
        }
        if (request.tool_choice.has_value()) {
            j["tool_choice"] = request.tool_choice.value();
        }

        // 合并自定义参数
        for (auto& [key, value] : request.custom_params.items()) {
            j[key] = value;
        }

        std::string url = api_base_ + "/openai/deployments/" + j["model"].get<std::string>() + "/chat/completions?api-version=" + api_version_;
        
        // 实现流式处理
        http.StreamPost(url, j.dump(),
            [on_chunk](const std::string& chunk) {
                if (chunk.substr(0, 6) == "data: ") {
                    std::string data = chunk.substr(6);
                    if (data == "[DONE]") {
                        LLMStreamChunk done_chunk;
                        done_chunk.is_done = true;
                        on_chunk(done_chunk);
                        return;
                    }

                    try {
                        json rj = json::parse(data);
                        
                        LLMStreamChunk stream_chunk;
                        if (rj.contains("choices") && rj["choices"].is_array() && !rj["choices"].empty()) {
                            auto& choice = rj["choices"][0];
                            if (choice.contains("delta")) {
                                auto& delta = choice["delta"];
                                if (delta.contains("content")) {
                                    stream_chunk.delta = delta["content"].get<std::string>();
                                }
                                if (delta.contains("tool_calls")) {
                                    stream_chunk.tool_calls = delta["tool_calls"];
                                }
                            }
                            stream_chunk.finish_reason = choice.value("finish_reason", "");
                        }

                        if (rj.contains("usage")) {
                            stream_chunk.prompt_tokens = rj["usage"].value("prompt_tokens", 0);
                            stream_chunk.completion_tokens = rj["usage"].value("completion_tokens", 0);
                        }

                        on_chunk(stream_chunk);
                    } catch (const std::exception&) {
                        // 解析错误，跳过该块
                    }
                }
            });

    } catch (const std::exception&) {
        CS_LOG_ERROR("AzureProvider", "Stream exception occurred");
    }
}

std::vector<std::string> AzureProvider::ListModels() {
    return {"gpt-4", "gpt-35-turbo", "gpt-4o", "gpt-4o-mini"};
}

} // namespace cs
