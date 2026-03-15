#include "SearchProxy.h"
#include "infrastructure/Logger.h"
#include "infrastructure/ThreadPool.h"
#include <algorithm>
#include <sstream>

namespace cs {

class SearchProxy::Impl {
public:
    SearchProxyConfig config;
    SearchProvider provider;
    std::mutex mutex;
    std::map<std::string, SearchResults> cache;
    
    struct Stats {
        int total_searches = 0;
        int cache_hits = 0;
        int cache_misses = 0;
        double total_time_ms = 0.0;
    } stats;
};

SearchProxy::SearchProxy() : pimpl_(std::make_unique<Impl>()) {
    CS_LOG_INFO("SearchProxy", "SearchProxy initialized");
}

SearchProxy::~SearchProxy() = default;

SearchProxy& SearchProxy::Instance() {
    static SearchProxy instance;
    return instance;
}

void SearchProxy::SetConfig(const SearchProxyConfig& config) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->config = config;
    CS_LOG_INFO("SearchProxy", "Config updated");
}

const SearchProxyConfig& SearchProxy::GetConfig() const {
    return pimpl_->config;
}

bool SearchProxy::IsEnabled() const {
    return pimpl_->config.enabled;
}

void SearchProxy::SetStrategy(EnhancementStrategy strategy) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->config.strategy = strategy;
}

bool SearchProxy::NeedsAssistance(const ModelCapabilities& caps) const {
    return !caps.supports_search;
}

// ==================== Search Execution ====================

SearchResults SearchProxy::Search(const std::string& query, int count) {
    auto start_time = std::chrono::steady_clock::now();
    
    CS_LOG_INFO("SearchProxy", "Searching for: " + query);
    
    // 检查缓存
    if (auto cached = GetCachedResults(query)) {
        CS_LOG_INFO("SearchProxy", "Cache hit for query: " + query);
        return *cached;
    }
    
    SearchResults results;
    results.query = query;
    results.total_results = 0;
    results.search_time_ms = 0;
    results.timestamp = std::chrono::system_clock::now();
    
    // 简化的搜索模拟（实际应调用搜索API）
    for (int i = 0; i < count; i++) {
        SearchResult result;
        result.rank = i + 1;
        result.title = "Result " + std::to_string(i + 1) + " for \"" + query + "\"";
        result.snippet = "This is a snippet of the search result that contains relevant information about " + query;
        result.url = "https://example.com/result" + std::to_string(i + 1);
        result.domain = "example.com";
        result.relevance_score = 1.0 - (i * 0.1);
        results.results.push_back(result);
        results.total_results++;
    }
    
    auto end_time = std::chrono::steady_clock::now();
    results.search_time_ms = static_cast<int>(
        std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time).count()
    );
    
    // 缓存结果
    CacheResults(query, results);
    
    {
        std::lock_guard<std::mutex> lock(pimpl_->mutex);
        pimpl_->stats.total_searches++;
        pimpl_->stats.cache_misses++;
        pimpl_->stats.total_time_ms += results.search_time_ms;
    }
    
    CS_LOG_INFO("SearchProxy", "Search completed in " + std::to_string(results.search_time_ms) + "ms, " +
                std::to_string(results.total_results) + " results");
    
    return results;
}

std::future<SearchResults> SearchProxy::SearchAsync(const std::string& query, int count) {
    return ThreadPool::Instance().SubmitIO([this, query, count]() {
        return Search(query, count);
    });
}

void SearchProxy::SetSearchProvider(SearchProvider provider) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->provider = provider;
}

// ==================== Smart Detection ====================

bool SearchProxy::NeedsSearch(const std::string& query) {
    std::string lower_query = query;
    std::transform(lower_query.begin(), lower_query.end(), lower_query.begin(), ::tolower);
    
    // 检查是否包含搜索关键词
    for (const auto& keyword : pimpl_->config.auto_search_keywords) {
        if (lower_query.find(keyword) != std::string::npos) {
            CS_LOG_INFO("SearchProxy", "Query contains search keyword: " + keyword);
            return true;
        }
    }
    
    // 检查时效性
    if (IsTimeSensitive(query)) {
        CS_LOG_INFO("SearchProxy", "Query is time-sensitive");
        return true;
    }
    
    // 检查事实性
    if (IsFactual(query)) {
        CS_LOG_INFO("SearchProxy", "Query is factual");
        return true;
    }
    
    return false;
}

std::string SearchProxy::ExtractSearchQuery(const std::string& user_message) {
    // 简化的查询提取
    // 实际应使用NLP技术提取核心查询词
    std::string query = user_message;
    
    // 移除常见停用词
    std::vector<std::string> stop_words = {"what", "is", "the", "a", "an", "in", "on", "at", "to", "for", "of", "with", "by"};
    
    std::string lower_query = query;
    std::transform(lower_query.begin(), lower_query.end(), lower_query.begin(), ::tolower);
    
    for (const auto& stop_word : stop_words) {
        size_t pos = lower_query.find(" " + stop_word + " ");
        while (pos != std::string::npos) {
            query.erase(pos + 1, stop_word.length() + 1);
            lower_query.erase(pos + 1, stop_word.length() + 1);
            pos = lower_query.find(" " + stop_word + " ");
        }
    }
    
    // 限制查询长度
    if (query.length() > 100) {
        query = query.substr(0, 100);
    }
    
    CS_LOG_INFO("SearchProxy", "Extracted search query: " + query);
    
    return query;
}

bool SearchProxy::IsTimeSensitive(const std::string& query) {
    return SearchHelper::ContainsTimeKeywords(query);
}

bool SearchProxy::IsFactual(const std::string& query) {
    std::string lower_query = query;
    std::transform(lower_query.begin(), lower_query.end(), lower_query.begin(), ::tolower);
    
    // 事实性问题通常包含这些词
    std::vector<std::string> factual_keywords = {
        "who", "what", "when", "where", "why", "how",
        "is", "are", "was", "were", "will", "would",
        "define", "explain", "describe", "list", "compare"
    };
    
    for (const auto& keyword : factual_keywords) {
        if (lower_query.find(keyword) == 0 || // 在开头
            lower_query.find(" " + keyword + " ") != std::string::npos) {
            return true;
        }
    }
    
    return false;
}

// ==================== Result Processing ====================

std::string SearchProxy::CompressResults(const SearchResults& results, const std::string& mode, int max_length) {
    CS_LOG_INFO("SearchProxy", "Compressing results using mode: " + mode);
    
    std::string compressed;
    
    if (mode == "none") {
        // 不压缩
        for (const auto& result : results.results) {
            compressed += result.title + "\n" + result.snippet + "\n" + result.url + "\n\n";
        }
    } else if (mode == "truncate") {
        // 截断模式
        for (const auto& result : results.results) {
            std::string snippet = result.snippet;
            if (snippet.length() > 200) {
                snippet = snippet.substr(0, 200) + "...";
            }
            compressed += result.title + ": " + snippet + "\n";
        }
    } else if (mode == "rag") {
        // RAG模式 - 使用LLM压缩（简化版）
        compressed = "Based on search results about \"" + results.query + "\":\n\n";
        for (const auto& result : results.results) {
            compressed += "- " + result.snippet + "\n";
        }
    }
    
    // 确保不超过最大长度
    if (compressed.length() > static_cast<size_t>(max_length)) {
        compressed = compressed.substr(0, max_length - 3) + "...";
    }
    
    CS_LOG_INFO("SearchProxy", "Compressed to " + std::to_string(compressed.length()) + " characters");
    
    return compressed;
}

std::string SearchProxy::FormatResultsAsText(const SearchResults& results) {
    std::ostringstream oss;
    oss << "Search results for \"" << results.query << "\":\n\n";
    for (const auto& result : results.results) {
        oss << result.rank << ". " << result.title << "\n";
        oss << "   " << result.snippet << "\n";
        oss << "   " << result.url << "\n\n";
    }
    return oss.str();
}

std::string SearchProxy::FormatResultsAsMarkdown(const SearchResults& results) {
    std::ostringstream oss;
    oss << "## Search Results for \"" << results.query << "\"\n\n";
    for (const auto& result : results.results) {
        oss << "### " << result.rank << ". " << result.title << "\n\n";
        oss << result.snippet << "\n\n";
        oss << "[Source](" << result.url << ")\n\n";
    }
    return oss.str();
}

// ==================== Result Injection ====================

std::string SearchProxy::InjectSearchResults(const std::string& user_query, const SearchResults& results) {
    std::string injection = pimpl_->config.injection_template;
    
    std::string results_str = FormatResultsAsText(results);
    
    size_t pos = injection.find("{{search_results}}");
    if (pos != std::string::npos) {
        injection.replace(pos, 18, results_str);
    }
    
    std::string enhanced_query = user_query + "\n\n" + injection;
    
    CS_LOG_INFO("SearchProxy", "Search results injected into query");
    
    return enhanced_query;
}

std::string SearchProxy::EnhanceWithSearch(const std::string& user_message) {
    if (!NeedsSearch(user_message)) {
        CS_LOG_INFO("SearchProxy", "Query does not need search enhancement");
        return user_message;
    }
    
    std::string search_query = ExtractSearchQuery(user_message);
    auto results = Search(search_query);
    
    return InjectSearchResults(user_message, results);
}

std::future<std::string> SearchProxy::EnhanceWithSearchAsync(const std::string& user_message) {
    return ThreadPool::Instance().SubmitIO([this, user_message]() {
        return EnhanceWithSearch(user_message);
    });
}

// ==================== Cache Management ====================

std::optional<SearchResults> SearchProxy::GetCachedResults(const std::string& query) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    
    auto it = pimpl_->cache.find(query);
    if (it != pimpl_->cache.end()) {
        auto age = std::chrono::system_clock::now() - it->second.timestamp;
        if (age < std::chrono::hours(1)) { // 缓存1小时
            pimpl_->stats.cache_hits++;
            CS_LOG_INFO("SearchProxy", "Cache hit for query: " + query);
            return it->second;
        }
        // 过期，移除
        pimpl_->cache.erase(it);
    }
    
    return std::nullopt;
}

void SearchProxy::CacheResults(const std::string& query, const SearchResults& results) {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->cache[query] = results;
}

void SearchProxy::ClearCache() {
    std::lock_guard<std::mutex> lock(pimpl_->mutex);
    pimpl_->cache.clear();
    CS_LOG_INFO("SearchProxy", "Cache cleared");
}

// ==================== SearchHelper ====================

bool SearchHelper::ContainsTimeKeywords(const std::string& query) {
    std::string lower_query = query;
    std::transform(lower_query.begin(), lower_query.end(), lower_query.begin(), ::tolower);
    
    std::vector<std::string> time_keywords = {
        "latest", "recent", "new", "today", "yesterday", "tomorrow",
        "this week", "this month", "this year",
        "2024", "2025", "2026", "2027",
        "current", "now", "update", "news"
    };
    
    for (const auto& keyword : time_keywords) {
        if (lower_query.find(keyword) != std::string::npos) {
            return true;
        }
    }
    
    return false;
}

std::vector<std::string> SearchHelper::GetTimeKeywords() {
    return {
        "latest", "recent", "new", "today", "yesterday", "tomorrow",
        "this week", "this month", "this year",
        "2024", "2025", "2026", "2027",
        "current", "now", "update", "news"
    };
}

double SearchHelper::CalculateRelevance(const std::string& query, const SearchResult& result) {
    // 简化的相关度计算
    double score = 0.0;
    
    // 标题匹配
    if (result.title.find(query) != std::string::npos) {
        score += 0.5;
    }
    
    // 摘要匹配
    if (result.snippet.find(query) != std::string::npos) {
        score += 0.3;
    }
    
    // URL匹配
    if (result.url.find(query) != std::string::npos) {
        score += 0.1;
    }
    
    // 排名加权
    score += (1.0 / result.rank) * 0.1;
    
    return std::min(1.0, score);
}

std::string SearchHelper::TruncateText(const std::string& text, int max_length) {
    if (static_cast<int>(text.length()) <= max_length) {
        return text;
    }
    return text.substr(0, max_length - 3) + "...";
}

std::string SearchHelper::RAGCompress(const std::string& query, const std::vector<SearchResult>& results) {
    // 简化的RAG压缩（实际应调用LLM）
    std::string compressed = "Key information about \"" + query + "\":\n\n";
    
    for (const auto& result : results) {
        if (result.relevance_score > 0.7) {
            compressed += "- " + result.snippet + "\n";
        }
    }
    
    return compressed;
}

} // namespace cs
