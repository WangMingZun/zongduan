#include "TavilySearchProvider.h"
#include "infrastructure/Logger.h"
#include "services/http/HttpClient.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace cs {

TavilySearchProvider::TavilySearchProvider() : api_base_("https://api.tavily.com") {}

bool TavilySearchProvider::Authenticate(const std::string& api_key) {
    api_key_ = api_key;
    CS_LOG_INFO("TavilySearchProvider", "Tavily provider authenticated");
    return true;
}

WebSearchResponse TavilySearchProvider::Search(const WebSearchRequest& request) {
    try {
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("User-Agent", "CherryStudioTavily/1.0");

        json j;
        j["api_key"] = api_key_;
        j["query"] = request.query;
        j["search_depth"] = "basic";  // Could be "basic" or "advanced"
        j["include_answer"] = true;   // Include AI-generated answer
        j["include_images"] = false;  // We'll handle images separately if needed
        j["include_raw_content"] = request.include_raw_content;
        j["max_results"] = request.max_results > 0 ? request.max_results : 5;
        j["include_domains"] = json::array();  // Restrict to specific domains (empty = no restriction)
        j["exclude_domains"] = json::array();  // Exclude specific domains (empty = no exclusion)

        auto resp = http.PostJson(api_base_ + "/search", j.dump());
        if (resp.status_code != 200) {
            CS_LOG_ERROR("TavilySearchProvider", "HTTP error: " + std::to_string(resp.status_code) + ", body: " + resp.body);
            return WebSearchResponse{};
        }

        json rj = json::parse(resp.body);
        
        WebSearchResponse result;
        result.provider_used = "tavily";
        result.query_id = rj.value("query_id", "");
        
        if (rj.contains("results") && rj["results"].is_array()) {
            int position = 1;
            for (const auto& item : rj["results"]) {
                SearchResult sr;
                sr.title = item.value("title", "");
                sr.url = item.value("url", "");
                sr.snippet = item.value("content", "");  // Tavily uses "content" instead of "snippet"
                
                if (request.include_raw_content && item.contains("raw_content")) {
                    sr.content = item.value("raw_content", "");
                }
                
                sr.position = position++;
                sr.relevance_score = 1.0f;  // Tavily doesn't provide explicit relevance scores
                
                result.results.push_back(sr);
            }
        }
        
        result.total_results = static_cast<int>(result.results.size());
        
        // If the response contains an AI answer, we might want to add it as the first result
        if (rj.contains("answer") && !rj["answer"].get<std::string>().empty()) {
            SearchResult answerResult;
            answerResult.title = "AI Summary";
            answerResult.url = "";
            answerResult.snippet = rj.value("answer", "");
            answerResult.position = 0;  // Special position for AI summary
            answerResult.relevance_score = 1.0f;
            
            // Insert at the beginning
            result.results.insert(result.results.begin(), answerResult);
            result.total_results = static_cast<int>(result.results.size());
        }
        
        return result;
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("TavilySearchProvider", std::string("Exception: ") + ex.what());
        return WebSearchResponse{};
    }
}

std::vector<std::string> TavilySearchProvider::ListSearchTypes() {
    // Tavily primarily supports web search, but we'll list what's conceptually applicable
    return {"web", "qa"};  // Web search and question answering
}

} // namespace cs