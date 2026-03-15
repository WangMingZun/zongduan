#include "KnowledgeBase.h"
#include "infrastructure/Logger.h"

namespace cs {

void KnowledgeBase::SetEmbeddingModel(const std::string& providerId, const std::string& modelId, int dimension) {
    embed_provider_id = providerId;
    embed_model_id = modelId;
    embed_dim = dimension;
}

void KnowledgeBase::SetChunkingParams(int size, int overlap) {
    chunk_size = size;
    chunk_overlap = overlap;
}

void KnowledgeBase::SetRerankModel(const std::string& modelId) {
    rerank_model_id = modelId;
}

} // namespace cs