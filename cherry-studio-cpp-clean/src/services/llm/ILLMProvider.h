#pragma once

#include <string>
#include <vector>
#include <optional>
#include <memory>
#include <nlohmann/json.hpp>

namespace cs {

struct LLMMessage {
    std::string role;        // "system", "user", "assistant", "tool"
    std::string content;     // text content or JSON for multimodal (images, etc.)
    std::optional<std::string> tool_call_id;  // for tool_result messages
    std::optional<nlohmann::json> tool_calls; // for assistant tool calls
    std::optional<std::string> name;          // for named tools
};

struct LLMRequest {
    std::string model_id;
    std::string provider_id;
    std::vector<LLMMessage> messages;
    double temperature = 0.7;
    double top_p = 1.0;
    int max_tokens = 4096;
    double frequency_penalty = 0.0;
    double presence_penalty = 0.0;
    std::vector<std::string> stop_sequences;
    bool stream = true;
    // 推理模型专项
    std::optional<int> thinking_budget;      // Anthropic: budget_tokens; Gemini: thinkingBudget
    bool enable_thinking = false;
    // 工具调用
    std::optional<std::vector<nlohmann::json>> tools;
    std::optional<std::string> tool_choice;  // "auto"|"none"|"required"
    // 自定义覆盖
    nlohmann::json custom_params = nlohmann::json::object();
};

struct LLMStreamChunk {
    std::string delta;
    std::string thinking_delta;   // 推理模型 thinking 增量
    bool is_done = false;
    std::string finish_reason;    // "stop"|"tool_calls"|"length"|"content_filter"
    std::optional<nlohmann::json> tool_calls;
    int prompt_tokens = 0;
    int completion_tokens = 0;
};

struct LLMResponse {
    std::string content;
    int prompt_tokens = 0;
    int completion_tokens = 0;
    std::string finish_reason;
    std::optional<nlohmann::json> tool_calls;  // 工具调用结果
    std::optional<std::string> thinking_content;  // 推理模型思考内容
};

class ILLMProvider {
public:
    virtual ~ILLMProvider() = default;
    
    virtual bool Authenticate(const std::string& api_key) = 0;
    virtual LLMResponse Call(const LLMRequest& request) = 0;
    virtual void CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) = 0;
    virtual std::vector<std::string> ListModels() = 0;
};

} // namespace cs
