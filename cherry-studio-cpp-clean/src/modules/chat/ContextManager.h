#pragma once

#include <string>
#include <memory>

namespace cs {

class ContextManager {
public:
    static ContextManager& Instance();

    // Methods for managing conversation context
    std::vector<Message> GetContextForConversation(int64_t conversationId, int maxTokens = 8000) const;
    std::vector<Message> TrimContext(const std::vector<Message>& messages, int maxTokens) const;
    int64_t GetContextTokenCount(const std::vector<Message>& messages) const;
    void ClearContextForConversation(int64_t conversationId, int keepMessageCount = 0);

private:
    ContextManager();
    ~ContextManager();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs