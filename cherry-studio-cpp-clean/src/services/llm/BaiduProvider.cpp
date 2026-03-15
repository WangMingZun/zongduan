#include "BaiduProvider.h"
#include "infrastructure/Logger.h"
#include "services/http/HttpClient.h"
#include <nlohmann/json.hpp>
#include <sstream>
#include <regex>

using json = nlohmann::json;

namespace cs {

BaiduProvider::BaiduProvider() : api_base_("https://aip.baidubce.com") {}

bool BaiduProvider::Authenticate(const std::string& api_key) {
    // 百度需要 api_key 和 secret_key，格式为 "api_key:secret_key"
    auto pos = api_key.find(':');
    if (pos == std::string::npos) {
        CS_LOG_ERROR("BaiduProvider", "Invalid api_key format, expected 'api_key:secret_key'");
        return false;
    }
    
    api_key_ = api_key.substr(0, pos);
    secret_key_ = api_key.substr(pos + 1);
    
    return GetAccessToken();
}

bool BaiduProvider::GetAccessToken() {
    try {
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("Accept", "application/json");
        
        // 构建请求获取 access_token
        std::string url = api_base_ + "/oauth/2.0/token";
        std::string body = "grant_type=client_credentials&client_id=" + api_key_ + "&client_secret=" + secret_key_;
        
        auto resp_body = http.Post(url, body);
        // 对于简单的 Post 请求，我们假设成功，实际应该解析状态
        if (resp_body.empty()) {
            CS_LOG_ERROR("BaiduProvider", "Failed to get access token: empty response");
            return false;
        }
        
        json rj = json::parse(resp_body);
        if (rj.contains("access_token")) {
            access_token_ = rj["access_token"].get<std::string>();
            CS_LOG_INFO("BaiduProvider", "Access token obtained successfully");
            return true;
        } else {
            CS_LOG_ERROR("BaiduProvider", "No access_token in response: " + resp_body);
            return false;
        }
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("BaiduProvider", std::string("GetAccessToken exception: ") + ex.what());
        return false;
    }
}

bool BaiduProvider::RefreshAccessToken() {
    try {
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("Accept", "application/json");
        
        // 构建请求获取 access_token
        std::string url = api_base_ + "/oauth/2.0/token";
        std::string body = "grant_type=client_credentials&client_id=" + api_key_ + "&client_secret=" + secret_key_;
        
        auto resp_body = http.Post(url, body);
        // 对于简单的 Post 请求，我们假设成功，实际应该解析状态
        if (resp_body.empty()) {
            CS_LOG_ERROR("BaiduProvider", "Failed to get access token: empty response");
            return false;
        }
        
        json rj = json::parse(resp_body);
        if (rj.contains("access_token")) {
            access_token_ = rj["access_token"].get<std::string>();
            CS_LOG_INFO("BaiduProvider", "Access token obtained successfully");
            return true;
        } else {
            CS_LOG_ERROR("BaiduProvider", "No access_token in response: " + resp_body);
            return false;
        }
    } catch (const std::exception&) {
        CS_LOG_ERROR("BaiduProvider", "RefreshAccessToken exception occurred");
        return false;
    }
}

LLMResponse BaiduProvider::Call(const LLMRequest& request) {
    try {
        if (access_token_.empty()) {
            if (!GetAccessToken()) {
                return LLMResponse{};
            }
        }
        
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("User-Agent", "CherryStudioBaidu/1.0");

        json j;
        j["model"] = request.model_id.empty() ? "ernie-4.0" : request.model_id;
        j["temperature"] = request.temperature;
        j["top_p"] = request.top_p;
        j["max_output_tokens"] = request.max_tokens;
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

        std::string url = api_base_ + "/rpc/2.0/ai_custom/v1/wenxinworkshop/chat/completions?access_token=" + access_token_;
        auto resp = http.PostJson(url, j.dump());
        
        if (resp.status_code != 200) {
            CS_LOG_ERROR("BaiduProvider", "HTTP error: " + std::to_string(resp.status_code) + ", body: " + resp.body);
            // 可能是 token 过期，尝试刷新
            if (resp.status_code == 403 || resp.status_code == 401) {
                if (RefreshAccessToken()) {
                    url = api_base_ + "/rpc/2.0/ai_custom/v1/wenxinworkshop/chat/completions?access_token=" + access_token_;
                    resp = http.PostJson(url, j.dump());
                }
            }
            if (resp.status_code != 200) {
                return LLMResponse{};
            }
        }

        json rj = json::parse(resp.body);
        std::string content;
        nlohmann::json tool_calls;

        if (rj.contains("result")) {
            content = rj["result"].get<std::string>();
        }

        LLMResponse out;
        out.content = content;
        
        if (rj.contains("usage")) {
            out.prompt_tokens = rj["usage"].value("prompt_tokens", 0);
            out.completion_tokens = rj["usage"].value("completion_tokens", 0);
        }
        if (rj.contains("is_end")) {
            out.finish_reason = rj["is_end"].get<bool>() ? "stop" : "";
        }

        if (!tool_calls.is_null()) {
            out.tool_calls = tool_calls;
        }

        return out;
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("BaiduProvider", std::string("Exception: ") + ex.what());
        return LLMResponse{};
    }
}

void BaiduProvider::CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) {
    try {
        if (access_token_.empty()) {
            if (!GetAccessToken()) {
                return;
            }
        }
        
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("User-Agent", "CherryStudioBaidu/1.0");

        json j;
        j["model"] = request.model_id.empty() ? "ernie-4.0" : request.model_id;
        j["temperature"] = request.temperature;
        j["top_p"] = request.top_p;
        j["max_output_tokens"] = request.max_tokens;
        j["frequency_penalty"] = request.frequency_penalty;
        j["presence_penalty"] = request.presence_penalty;
        if (!request.stop_sequences.empty()) {
            j["stop"] = request.stop_sequences;
        }
        j["stream"] = true;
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

        std::string url = api_base_ + "/rpc/2.0/ai_custom/v1/wenxinworkshop/chat/completions?access_token=" + access_token_;
        
        // 实现流式处理
        http.StreamPost(url, j.dump(),
            [on_chunk](const std::string& chunk) {
                // 百度流式响应格式不同，直接是 JSON 行
                try {
                    json rj = json::parse(chunk);
                    
                    LLMStreamChunk stream_chunk;
                    if (rj.contains("result")) {
                        stream_chunk.delta = rj["result"].get<std::string>();
                    }
                    
                    if (rj.contains("is_end") && rj["is_end"].get<bool>()) {
                        stream_chunk.is_done = true;
                        stream_chunk.finish_reason = "stop";
                    }
                    
                    if (rj.contains("usage")) {
                        stream_chunk.prompt_tokens = rj["usage"].value("prompt_tokens", 0);
                        stream_chunk.completion_tokens = rj["usage"].value("completion_tokens", 0);
                    }

                    on_chunk(stream_chunk);
                } catch (const std::exception&) {
                    // 解析错误，跳过该块
                }
            });

    } catch (const std::exception&) {
        CS_LOG_ERROR("BaiduProvider", "Stream exception occurred");
    }
}

std::vector<std::string> BaiduProvider::ListModels() {
    return {"ernie-4.0", "ernie-3.5", "ernie-speed"};
}

} // namespace cs
