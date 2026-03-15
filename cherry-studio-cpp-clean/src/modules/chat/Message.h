#pragma once

#include <string>
#include <memory>

namespace cs {

class Message {
public:
    static Message CreateFromText(const std::string& role, const std::string& content);
    static Message CreateFromToolCall(const std::string& toolCallJson);
    static Message CreateFromToolResult(const std::string& toolCallId, const std::string& result);

    int64_t id = 0;
    int64_t conversation_id = 0;
    std::string role;  // "user", "assistant", "system", "tool"
    std::string content;
    std::string content_type;  // "text", "image", "code", "tool_call", "tool_result"
    std::string tool_call_id;  // For tool_result messages
    std::string tool_calls_json;  // For assistant messages with tool calls
    int tokens = 0;
    int64_t created_at = 0;
    std::string status;  // "sending", "streaming", "complete", "error"
    bool is_starred = false;
    std::string finish_reason;  // "stop", "length", "tool_calls", etc.
    std::string extra_json;  // Additional metadata as JSON
    std::string thinking_content;  // Content for reasoning/thinking models
};

} // namespace cs