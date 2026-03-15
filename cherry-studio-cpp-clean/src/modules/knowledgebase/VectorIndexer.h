#pragma once

#include <string>
#include <memory>
#include <vector>

namespace cs {

class VectorIndexer {
public:
    static VectorIndexer& Instance();

    // Build vector index for a knowledge base
    bool BuildIndexForKnowledgeBase(const std::string& kbId);
    
    // Add documents to index
    bool AddDocumentToIndex(const std::string& kbId, const std::string& docId, 
                           const std::vector<std::string>& chunks);
    
    // Update index when documents change
    bool UpdateIndexForDocument(const std::string& kbId, const std::string& docId);
    
    // Remove from index
    bool RemoveDocumentFromIndex(const std::string& kbId, const std::string& docId);

private:
    VectorIndexer();
    ~VectorIndexer();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs