#pragma once

#include <string>
#include <memory>

namespace cs {

class KnowledgeBase {
public:
    int64_t id = 0;
    std::string name;
    std::string description;
    std::string embed_model_id;
    std::string embed_provider_id;
    int embed_dim = 0;
    int chunk_size = 1000;
    int chunk_overlap = 100;
    std::string rerank_model_id;
    int64_t created_at = 0;

    // Methods
    void SetEmbeddingModel(const std::string& providerId, const std::string& modelId, int dimension);
    void SetChunkingParams(int size, int overlap);
    void SetRerankModel(const std::string& modelId);
};

} // namespace cs