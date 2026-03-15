#pragma once

#include <string>
#include <memory>

// Forward declarations for exporter classes
namespace cs {
    class JsonExporter;
    class MarkdownExporter;
    class ImageExporter;
    class WordExporter;
}

namespace cs {

class ExportManager {
public:
    static ExportManager& Instance();

    // Export methods
    bool ExportConversationToMarkdown(int64_t conversationId, const std::string& filePath) const;
    bool ExportConversationToWord(int64_t conversationId, const std::string& filePath) const;
    bool ExportConversationToImage(int64_t conversationId, const std::string& filePath) const;
    bool ExportConversationToNotion(int64_t conversationId, const std::string& notionDbId) const;
    bool ExportConversationToObsidian(int64_t conversationId, const std::string& vaultPath) const;
    bool ExportConversationToSiyuan(int64_t conversationId, const std::string& siyuanUrl) const;
    bool ExportConversationToYuque(int64_t conversationId, const std::string& repoId) const;
    bool ExportConversationToJoplin(int64_t conversationId, const std::string& joplinUrl) const;
    bool ExportConversationToJson(int64_t conversationId, const std::string& filePath) const;

    // Configuration for third-party exports
    void SetNotionConfig(const std::string& token, const std::string& dbId);
    void SetObsidianConfig(const std::string& vaultPath);
    void SetSiyuanConfig(const std::string& apiUrl, const std::string& token);
    void SetYuqueConfig(const std::string& token, const std::string& space, const std::string& repo);
    void SetJoplinConfig(const std::string& apiUrl, const std::string& token);

private:
    ExportManager();
    ~ExportManager();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs