#pragma once

#include <string>
#include <vector>
#include <memory>
#include <nlohmann/json.hpp>

namespace cs {

struct WebSearchRequest {
    std::string provider_id;
    std::string query;
    int max_results = 10;
    std::string search_type = "web";  // "web", "image", "news", "video"
    std::string region = "en-US";     // Search region/language
    bool include_snippets = true;     // Whether to include result snippets
    bool include_raw_content = false; // Whether to fetch full content of results
    nlohmann::json custom_params = nlohmann::json::object();
};

struct SearchResult {
    std::string title;
    std::string url;
    std::string snippet;      // Brief description
    std::string content;      // Full content if fetched
    int position = 0;         // Position in search results
    float relevance_score = 0.0f;  // Relevance score if provided by API
};

struct WebSearchResponse {
    std::vector<SearchResult> results;
    std::string provider_used;
    int total_results = 0;
    float search_time_ms = 0.0f;
    std::string query_id;     // Unique ID for this search query
    nlohmann::json extra_info;  // Additional provider-specific info
};

class IWebSearchProvider {
public:
    virtual ~IWebSearchProvider() = default;
    
    virtual bool Authenticate(const std::string& api_key) = 0;
    virtual WebSearchResponse Search(const WebSearchRequest& request) = 0;
    virtual std::vector<std::string> ListSearchTypes() = 0;  // Supported search types
};

} // namespace cs