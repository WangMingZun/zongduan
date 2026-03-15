#pragma once

#include <string>
#include <vector>
#include <memory>
#include <nlohmann/json.hpp>

namespace cs {

struct RerankRequest {
    std::string model_id;
    std::string provider_id;
    std::string query;
    std::vector<std::string> texts;  // Texts to rerank
    int top_k = 5;  // Number of top results to return
    bool return_documents = true;  // Whether to return full documents or just indices/scores
    nlohmann::json custom_params = nlohmann::json::object();
};

struct RerankResult {
    int index;           // Original index in the input texts
    float relevance_score;  // Score between 0.0 and 1.0
    std::string text;    // Text content (if return_documents was true)
};

struct RerankResponse {
    std::vector<RerankResult> results;  // Reranked results sorted by relevance score (descending)
    std::string model_used;
    int total_texts_reranked = 0;
    nlohmann::json extra_info;  // Additional provider-specific info
};

class IRerankProvider {
public:
    virtual ~IRerankProvider() = default;
    
    virtual bool Authenticate(const std::string& api_key) = 0;
    virtual RerankResponse Rerank(const RerankRequest& request) = 0;
    virtual std::vector<std::string> ListModels() = 0;
};

} // namespace cs