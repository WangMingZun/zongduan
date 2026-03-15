#pragma once

#include <string>
#include <memory>
#include <vector>

namespace cs {

struct SearchResult {
    int64_t conversation_id;
    int64_t message_id;
    std::string content;
    float relevance_score;  // 0.0 to 1.0
    int64_t timestamp;
};

class MessageSearch {
public:
    static MessageSearch& Instance();

    std::vector<SearchResult> SearchInConversation(int64_t conversationId, const std::string& query) const;
    std::vector<SearchResult> SearchInAllConversations(const std::string& query) const;
    std::vector<SearchResult> SearchInTimeRange(const std::string& query, int64_t fromTime, int64_t toTime) const;

private:
    MessageSearch();
    ~MessageSearch();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs