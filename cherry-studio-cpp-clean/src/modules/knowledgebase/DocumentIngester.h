#pragma once

#include <string>
#include <memory>

namespace cs {

class DocumentIngester {
public:
    static DocumentIngester& Instance();

    // Methods for ingesting different types of documents
    bool IngestFile(const std::string& kbId, const std::string& filePath);
    bool IngestUrl(const std::string& kbId, const std::string& url);
    bool IngestSitemap(const std::string& kbId, const std::string& sitemapUrl);
    bool IngestNotes(const std::string& kbId, int64_t noteId);

    // Get ingestion status
    std::string GetIngestionStatus(const std::string& documentId) const;

private:
    DocumentIngester();
    ~DocumentIngester();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs