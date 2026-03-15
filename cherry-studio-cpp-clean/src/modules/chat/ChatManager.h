#pragma once

#include <string>
#include <vector>
#include <memory>
#include <cstdint>
#include <future>

namespace cs {

struct Message {
    int64_t id;
    int64_t conversation_id;
    std::string role;  // "user", "assistant", "system"
    std::string content;
    int tokens = 0;
    int64_t created_at = 0;
    bool is_starred = false;
};

struct Conversation {
    int64_t id;
    int64_t assistant_id;
    std::string title;
    std::string system_prompt;
    std::string model_id;
    std::vector<Message> messages;
    int64_t created_at = 0;
    int64_t updated_at = 0;
    bool pinned = false;
};

class ChatManager {
public:
    static ChatManager& Instance();

    int64_t CreateConversation(const std::string& title, int64_t assistant_id);
    bool DeleteConversation(int64_t conv_id);
    std::vector<Conversation> GetConversations();
    Conversation GetConversation(int64_t conv_id);
    
    int64_t AddMessage(int64_t conv_id, const std::string& role, const std::string& content);
    bool UpdateMessage(int64_t msg_id, const std::string& content);
    bool DeleteMessage(int64_t msg_id);
    
    bool PinConversation(int64_t conv_id);
    bool UnpinConversation(int64_t conv_id);
    
    // 新增：发送消息并调用 LLM
    std::future<std::string> SendMessageAndCallLLM(int64_t conv_id, const std::string& user_message, const std::string& model_id = "");
    
    ~ChatManager();

private:
    ChatManager();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
