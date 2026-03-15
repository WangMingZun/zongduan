#pragma once

#include <string>
#include <vector>
#include <memory>
#include <nlohmann/json.hpp>

namespace cs {

struct EmbedRequest {
    std::string model_id;
    std::string provider_id;
    std::vector<std::string> texts;  // Can embed multiple texts at once
    std::string input_type = "document";  // "document", "query", "passage"
    nlohmann::json custom_params = nlohmann::json::object();
};

struct EmbedResponse {
    std::vector<std::vector<float>> embeddings;  // Each text gets a vector of floats
    std::string model_used;
    int embedding_dimension = 0;
    int total_tokens = 0;
    nlohmann::json extra_info;  // Additional provider-specific info
};

class IEmbedProvider {
public:
    virtual ~IEmbedProvider() = default;
    
    virtual bool Authenticate(const std::string& api_key) = 0;
    virtual EmbedResponse Embed(const EmbedRequest& request) = 0;
    virtual std::vector<std::string> ListModels() = 0;
    virtual int GetEmbeddingDimension(const std::string& model_id) = 0;
};

} // namespace cs