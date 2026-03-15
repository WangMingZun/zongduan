#include "AnthropicProvider.h"
#include "infrastructure/Logger.h"
#include "services/http/HttpClient.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace cs {

AnthropicProvider::AnthropicProvider() : api_base_("https://api.anthropic.com") {}

bool AnthropicProvider::Authenticate(const std::string& api_key) {
    api_key_ = api_key;
    CS_LOG_INFO("AnthropicProvider", "Authentication successful");
    return true;
}

LLMResponse AnthropicProvider::Call(const LLMRequest& request) {
    try {
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("x-api-key", api_key_);
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("anthropic-version", "2023-06-01");
        http.SetHeader("User-Agent", "CherryStudioAnthropic/1.0");

        json j;
        j["model"] = request.model_id.empty() ? "claude-3-sonnet-20240229" : request.model_id;
        j["max_tokens"] = request.max_tokens;
        j["temperature"] = request.temperature;
        j["top_p"] = request.top_p;
        if (!request.stop_sequences.empty()) {
            j["stop_sequences"] = request.stop_sequences;
        }
        
        // Anthropic 使用 messages 数组，但格式略有不同
        j["messages"] = json::array();
        for (const auto& m : request.messages) {
            // 跳过 system 消息，Anthropic 单独处理
            if (m.role == "system") continue;
            
            json jm;
            jm["role"] = m.role == "assistant" ? "assistant" : "user";
            jm["content"] = m.content;
            j["messages"].push_back(jm);
        }

        // 处理 system 消息
        std::string system_prompt;
        for (const auto& m : request.messages) {
            if (m.role == "system") {
                system_prompt = m.content;
                break;
            }
        }
        if (!system_prompt.empty()) {
            j["system"] = system_prompt;
        }

        // 推理模型支持 (Extended Thinking)
        if (request.enable_thinking && request.thinking_budget.has_value()) {
            j["thinking"] = json{
                {"type", "enabled"},
                {"budget_tokens", request.thinking_budget.value()}
            };
        }

        // 工具调用
        if (request.tools.has_value()) {
            j["tools"] = request.tools.value();
        }

        auto resp = http.PostJson(api_base_ + "/v1/messages", j.dump());
        if (resp.status_code != 200) {
            CS_LOG_ERROR("AnthropicProvider", "HTTP error: " + std::to_string(resp.status_code) + ", body: " + resp.body);
            return LLMResponse{};
        }

        json rj = json::parse(resp.body);
        std::string content;
        std::string thinking_content;
        nlohmann::json tool_calls;

        if (rj.contains("content") && rj["content"].is_array() && !rj["content"].empty()) {
            for (const auto& content_block : rj["content"]) {
                if (content_block.contains("type")) {
                    std::string type = content_block["type"];
                    if (type == "text" && content_block.contains("text")) {
                        content += content_block["text"].get<std::string>();
                    } else if (type == "thinking" && content_block.contains("thinking")) {
                        thinking_content = content_block["thinking"].get<std::string>();
                    } else if (type == "tool_use" && content_block.contains("id")) {
                        // 转换为 OpenAI 格式的 tool_calls
                        json tc = json{
                            {"id", content_block["id"]},
                            {"type", "function"},
                            {"function", {
                                {"name", content_block["name"]},
                                {"arguments", content_block["input"].dump()}
                            }}
                        };
                        if (tool_calls.is_null()) {
                            tool_calls = json::array();
                        }
                        tool_calls.push_back(tc);
                    }
                }
            }
        }

        LLMResponse out;
        out.content = content;
        if (!thinking_content.empty()) {
            out.thinking_content = thinking_content;
        }
        
        if (rj.contains("usage")) {
            out.prompt_tokens = rj["usage"].value("input_tokens", 0);
            out.completion_tokens = rj["usage"].value("output_tokens", 0);
        }
        if (rj.contains("stop_reason")) {
            out.finish_reason = rj["stop_reason"].get<std::string>();
        }

        if (!tool_calls.is_null()) {
            out.tool_calls = tool_calls;
        }

        return out;
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("AnthropicProvider", std::string("Exception: ") + ex.what());
        return LLMResponse{};
    }
}

void AnthropicProvider::CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) {
    try {
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("x-api-key", api_key_);
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("anthropic-version", "2023-06-01");
        http.SetHeader("User-Agent", "CherryStudioAnthropic/1.0");

        json j;
        j["model"] = request.model_id.empty() ? "claude-3-sonnet-20240229" : request.model_id;
        j["max_tokens"] = request.max_tokens;
        j["temperature"] = request.temperature;
        j["top_p"] = request.top_p;
        if (!request.stop_sequences.empty()) {
            j["stop_sequences"] = request.stop_sequences;
        }
        j["stream"] = true;
        
        j["messages"] = json::array();
        for (const auto& m : request.messages) {
            if (m.role == "system") continue;
            
            json jm;
            jm["role"] = m.role == "assistant" ? "assistant" : "user";
            jm["content"] = m.content;
            j["messages"].push_back(jm);
        }

        std::string system_prompt;
        for (const auto& m : request.messages) {
            if (m.role == "system") {
                system_prompt = m.content;
                break;
            }
        }
        if (!system_prompt.empty()) {
            j["system"] = system_prompt;
        }

        if (request.enable_thinking && request.thinking_budget.has_value()) {
            j["thinking"] = json{
                {"type", "enabled"},
                {"budget_tokens", request.thinking_budget.value()}
            };
        }

        if (request.tools.has_value()) {
            j["tools"] = request.tools.value();
        }

        // 实现流式处理
        http.StreamPost(api_base_ + "/v1/messages", j.dump(),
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
                        if (rj.contains("type")) {
                            std::string type = rj["type"];
                            if (type == "content_block_delta" && rj.contains("delta")) {
                                auto& delta = rj["delta"];
                                if (delta.contains("type") && delta["type"] == "text_delta" && delta.contains("text")) {
                                    stream_chunk.delta = delta["text"].get<std::string>();
                                }
                            } else if (type == "content_block_stop") {
                                stream_chunk.finish_reason = "stop";
                            }
                        }

                        if (rj.contains("usage")) {
                            stream_chunk.prompt_tokens = rj["usage"].value("input_tokens", 0);
                            stream_chunk.completion_tokens = rj["usage"].value("output_tokens", 0);
                        }

                        on_chunk(stream_chunk);
                    } catch (const std::exception&) {
                        // 解析错误，跳过该块
                    }
                }
            });

    } catch (const std::exception&) {
        CS_LOG_ERROR("AnthropicProvider", "Stream exception occurred");
    }
}

std::vector<std::string> AnthropicProvider::ListModels() {
    return {"claude-opus-4-5", "claude-sonnet-4-5", "claude-haiku-4-5-20251001"};
}

} // namespace cs
