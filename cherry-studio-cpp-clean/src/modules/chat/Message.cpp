#include "Message.h"
#include "infrastructure/Logger.h"

namespace cs {

Message Message::CreateFromText(const std::string& role, const std::string& content) {
    Message msg;
    msg.role = role;
    msg.content = content;
    msg.content_type = "text";
    msg.created_at = static_cast<int64_t>(time(nullptr));
    msg.status = "complete";
    return msg;
}

Message Message::CreateFromToolCall(const std::string& toolCallJson) {
    Message msg;
    msg.role = "assistant";
    msg.tool_calls_json = toolCallJson;
    msg.content_type = "tool_call";
    msg.created_at = static_cast<int64_t>(time(nullptr));
    msg.status = "complete";
    return msg;
}

Message Message::CreateFromToolResult(const std::string& toolCallId, const std::string& result) {
    Message msg;
    msg.role = "tool";
    msg.tool_call_id = toolCallId;
    msg.content = result;
    msg.content_type = "tool_result";
    msg.created_at = static_cast<int64_t>(time(nullptr));
    msg.status = "complete";
    return msg;
}

} // namespace cs