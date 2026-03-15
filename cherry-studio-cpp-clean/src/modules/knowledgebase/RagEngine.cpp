#include "RagEngine.h"
#include "infrastructure/Logger.h"
#include "services/embed/EmbedService.h"
#include "services/rerank/RerankService.h"
#include "infrastructure/VectorStore.h"

namespace cs {

class RagEngine::Impl {
public:
    // Implementation would go here
};

RagEngine::RagEngine() : pimpl_(std::make_unique<Impl>()) {}

RagEngine::~RagEngine() {}

RagEngine& RagEngine::Instance() {
    static RagEngine instance;
    return instance;
}

std::vector<RagResult> RagEngine::Retrieve(const std::string& kbId, const std::string& query, 
                                          int topK, bool useRerank) const {
    CS_LOG_INFO("RagEngine", "Retrieving top %d results for query in KB %s, rerank: %s", 
               topK, kbId.c_str(), useRerank ? "true" : "false");
    
    std::vector<RagResult> results;
    
    try {
        // Step 1: Embed the query
        EmbedRequest embedReq;
        embedReq.texts = {query};
        EmbedResponse embedResp = EmbedService::Instance().Embed(embedReq);
        
        if (embedResp.embeddings.empty() || embedResp.embeddings[0].empty()) {
            CS_LOG_ERROR("RagEngine", "Failed to embed query");
            return results;
        }
        
        // Step 2: Search in vector store
        auto& vectorStore = VectorStore::Instance();
        auto searchResults = vectorStore.Search(kbId, embedResp.embeddings[0], topK * 2); // Get more results for reranking
        
        // Convert search results to RagResults
        std::vector<RagResult> initialResults;
        for (const auto& result : searchResults) {
            RagResult ragResult;
            ragResult.content = result.content;
            ragResult.source = result.metadata.value_or("");
            ragResult.relevance_score = result.similarity;
            initialResults.push_back(ragResult);
        }
        
        // Step 3: Rerank if requested
        if (useRerank && !initialResults.empty()) {
            // Prepare texts for reranking
            std::vector<std::string> texts;
            for (const auto& result : initialResults) {
                texts.push_back(result.content);
            }
            
            // Perform reranking
            RerankRequest rerankReq;
            rerankReq.query = query;
            rerankReq.texts = texts;
            rerankReq.top_k = topK;
            rerankReq.return_documents = false; // We'll map back to our results
            
            // For now, we'll simulate reranking by sorting by relevance
            // In a full implementation, we would call the rerank service
            std::sort(initialResults.begin(), initialResults.end(), 
                     [](const RagResult& a, const RagResult& b) {
                         return a.relevance_score > b.relevance_score;
                     });
            
            // Take top K after reranking
            int actualTopK = std::min(topK, static_cast<int>(initialResults.size()));
            for (int i = 0; i < actualTopK; ++i) {
                results.push_back(initialResults[i]);
            }
        } else {
            // Just take top K without reranking
            int actualTopK = std::min(topK, static_cast<int>(initialResults.size()));
            for (int i = 0; i < actualTopK; ++i) {
                results.push_back(initialResults[i]);
            }
        }
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("RagEngine", "Exception during RAG retrieval: " + std::string(ex.what()));
    }
    
    CS_LOG_INFO("RagEngine", "Found %zu results", results.size());
    return results;
}

std::string RagEngine::RetrieveAndFormat(const std::string& kbId, const std::string& query,
                                        int topK, bool useRerank) const {
    CS_LOG_INFO("RagEngine", "Retrieving and formatting results for query in KB %s", kbId.c_str());
    
    auto results = Retrieve(kbId, query, topK, useRerank);
    
    std::string formatted;
    formatted += "## RAG Search Results\n\n";
    
    for (size_t i = 0; i < results.size(); ++i) {
        const auto& result = results[i];
        formatted += "### Result " + std::to_string(i + 1) + " (Score: " + 
                    std::to_string(result.relevance_score) + ")\n";
        formatted += result.content + "\n";
        if (!result.source.empty()) {
            formatted += "\n*Source: " + result.source + "*\n";
        }
        formatted += "\n---\n\n";
    }
    
    if (results.empty()) {
        formatted += "No relevant results found.\n";
    }
    
    return formatted;
}

} // namespace cs