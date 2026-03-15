#include "GeminiProvider.h"
#include "infrastructure/Logger.h"
#include "services/http/HttpClient.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace cs {

GeminiProvider::GeminiProvider() : api_base_("https://generativelanguage.googleapis.com") {}

bool GeminiProvider::Authenticate(const std::string& api_key) {
    api_key_ = api_key;
    CS_LOG_INFO("GeminiProvider", "Authentication successful");
    return true;
}

LLMResponse GeminiProvider::Call(const LLMRequest& request) {
    try {
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("User-Agent", "CherryStudioGemini/1.0");

        json j;
        j["model"] = request.model_id.empty() ? "gemini-2.0-flash" : request.model_id;
        j["temperature"] = request.temperature;
        j["topP"] = request.top_p;
        j["maxOutputTokens"] = request.max_tokens;
        if (!request.stop_sequences.empty()) {
            j["stopSequences"] = request.stop_sequences;
        }
        
        // Gemini 使用 contents 数组
        j["contents"] = json::array();
        for (const auto& m : request.messages) {
            json content;
            if (m.role == "system") {
                // Gemini 不直接支持 system，将其作为第一个 user 消息
                content["role"] = "user";
                content["parts"] = json::array({json{{"text", "System: " + m.content}}});
            } else if (m.role == "user") {
                content["role"] = "user";
                content["parts"] = json::array({json{{"text", m.content}}});
            } else if (m.role == "assistant") {
                content["role"] = "model";
                content["parts"] = json::array({json{{"text", m.content}}});
            }
            j["contents"].push_back(content);
        }

        // 推理模型支持 (Thinking Mode)
        if (request.enable_thinking && request.thinking_budget.has_value()) {
            j["generationConfig"] = json{
                {"thinkingConfig", {
                    {"thinkingBudget", request.thinking_budget.value()}
                }}
            };
        }

        // 工具调用 (Function Calling)
        if (request.tools.has_value()) {
            j["tools"] = request.tools.value();
        }

        std::string url = api_base_ + "/v1beta/models/" + j["model"].get<std::string>() + ":generateContent?key=" + api_key_;
        auto resp = http.PostJson(url, j.dump());
        if (resp.status_code != 200) {
            CS_LOG_ERROR("GeminiProvider", "HTTP error: " + std::to_string(resp.status_code) + ", body: " + resp.body);
            return LLMResponse{};
        }

        json rj = json::parse(resp.body);
        std::string content;
        std::string thinking_content;
        nlohmann::json tool_calls;

        if (rj.contains("candidates") && rj["candidates"].is_array() && !rj["candidates"].empty()) {
            auto& candidate = rj["candidates"][0];
            if (candidate.contains("content") && candidate["content"].contains("parts")) {
                for (const auto& part : candidate["content"]["parts"]) {
                    if (part.contains("text")) {
                        content += part["text"].get<std::string>();
                    }
                    // 检查思考内容
                    if (part.contains("thought")) {
                        thinking_content = part["thought"].get<std::string>();
                    }
                    // 检查函数调用
                    if (part.contains("functionCall")) {
                        json tc = json{
                            {"id", "call_" + std::to_string(tool_calls.size())},
                            {"type", "function"},
                            {"function", {
                                {"name", part["functionCall"]["name"]},
                                {"arguments", part["functionCall"]["args"].dump()}
                            }}
                        };
                        if (tool_calls.is_null()) {
                            tool_calls = json::array();
                        }
                        tool_calls.push_back(tc);
                    }
                }
            }
            if (candidate.contains("finishReason")) {
                // 转换 Gemini 的 finishReason 到标准格式
                std::string reason = candidate["finishReason"];
                if (reason == "STOP") reason = "stop";
                else if (reason == "MAX_TOKENS") reason = "length";
                else if (reason == "SAFETY") reason = "content_filter";
            }
        }

        LLMResponse out;
        out.content = content;
        if (!thinking_content.empty()) {
            out.thinking_content = thinking_content;
        }
        
        if (rj.contains("usageMetadata")) {
            out.prompt_tokens = rj["usageMetadata"].value("promptTokenCount", 0);
            out.completion_tokens = rj["usageMetadata"].value("candidatesTokenCount", 0);
        }

        if (!tool_calls.is_null()) {
            out.tool_calls = tool_calls;
        }

        return out;
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("GeminiProvider", std::string("Exception: ") + ex.what());
        return LLMResponse{};
    }
}

void GeminiProvider::CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) {
    try {
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("User-Agent", "CherryStudioGemini/1.0");

        json j;
        j["model"] = request.model_id.empty() ? "gemini-2.0-flash" : request.model_id;
        j["temperature"] = request.temperature;
        j["topP"] = request.top_p;
        j["maxOutputTokens"] = request.max_tokens;
        if (!request.stop_sequences.empty()) {
            j["stopSequences"] = request.stop_sequences;
        }
        
        j["contents"] = json::array();
        for (const auto& m : request.messages) {
            json content;
            if (m.role == "system") {
                content["role"] = "user";
                content["parts"] = json::array({json{{"text", "System: " + m.content}}});
            } else if (m.role == "user") {
                content["role"] = "user";
                content["parts"] = json::array({json{{"text", m.content}}});
            } else if (m.role == "assistant") {
                content["role"] = "model";
                content["parts"] = json::array({json{{"text", m.content}}});
            }
            j["contents"].push_back(content);
        }

        if (request.enable_thinking && request.thinking_budget.has_value()) {
            j["generationConfig"] = json{
                {"thinkingConfig", {
                    {"thinkingBudget", request.thinking_budget.value()}
                }}
            };
        }

        if (request.tools.has_value()) {
            j["tools"] = request.tools.value();
        }

        std::string url = api_base_ + "/v1beta/models/" + j["model"].get<std::string>() + ":streamGenerateContent?key=" + api_key_;
        
        // 实现流式处理
        http.StreamPost(url, j.dump(),
            [on_chunk](const std::string& chunk) {
                // Gemini 流式响应格式是 JSON 行
                try {
                    json rj = json::parse(chunk);
                    
                    LLMStreamChunk stream_chunk;
                    if (rj.contains("candidates") && rj["candidates"].is_array() && !rj["candidates"].empty()) {
                        auto& candidate = rj["candidates"][0];
                        if (candidate.contains("content") && candidate["content"].contains("parts")) {
                            for (const auto& part : candidate["content"]["parts"]) {
                                if (part.contains("text")) {
                                    stream_chunk.delta += part["text"].get<std::string>();
                                }
                                // 检查思考内容
                                if (part.contains("thought")) {
                                    stream_chunk.thinking_delta = part["thought"].get<std::string>();
                                }
                            }
                        }
                        if (candidate.contains("finishReason")) {
                            std::string reason = candidate["finishReason"];
                            if (reason == "STOP") stream_chunk.finish_reason = "stop";
                            else if (reason == "MAX_TOKENS") stream_chunk.finish_reason = "length";
                            else if (reason == "SAFETY") stream_chunk.finish_reason = "content_filter";
                        }
                    }

                    if (rj.contains("usageMetadata")) {
                        stream_chunk.prompt_tokens = rj["usageMetadata"].value("promptTokenCount", 0);
                        stream_chunk.completion_tokens = rj["usageMetadata"].value("candidatesTokenCount", 0);
                    }

                    on_chunk(stream_chunk);
                } catch (const std::exception&) {
                    CS_LOG_ERROR("GeminiProvider", "Parse exception");
                }
            });

    } catch (const std::exception&) {
        CS_LOG_ERROR("GeminiProvider", "Stream exception occurred");
    }
}

std::vector<std::string> GeminiProvider::ListModels() {
    return {"gemini-2.0-flash", "gemini-2.0-flash-exp", "gemini-1.5-pro", "gemini-1.5-flash", "text-embedding-004"};
}

} // namespace cs
