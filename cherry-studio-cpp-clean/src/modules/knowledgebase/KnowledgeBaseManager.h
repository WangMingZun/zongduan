#pragma once

#include <string>
#include <memory>
#include <vector>

namespace cs {

class KnowledgeBaseManager {
public:
    static KnowledgeBaseManager& Instance();

    int64_t CreateKnowledgeBase(const std::string& name, const std::string& description);
    bool DeleteKnowledgeBase(int64_t kb_id);
    std::vector<std::string> GetKnowledgeBases();
    
    bool AddDocument(int64_t kb_id, const std::string& doc_path);
    bool AddUrl(int64_t kb_id, const std::string& url);
    bool AddSitemap(int64_t kb_id, const std::string& sitemap_url);
    
    std::vector<std::string> Search(int64_t kb_id, const std::string& query, int k = 5);
    
    ~KnowledgeBaseManager();

private:
    KnowledgeBaseManager();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
