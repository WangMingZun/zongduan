#include "ExportManager.h"
#include "infrastructure/Logger.h"
#include "JsonExporter.h"
#include "MarkdownExporter.h"
#include "ImageExporter.h"
#include "WordExporter.h"
#include <nlohmann/json.hpp>

namespace cs {

class ExportManager::Impl {
public:
    // Configuration for third-party exports
    std::string notion_token;
    std::string notion_db_id;
    std::string obsidian_vault_path;
    std::string siyuan_api_url;
    std::string siyuan_token;
    std::string yuque_token;
    std::string yuque_space;
    std::string yuque_repo;
    std::string joplin_api_url;
    std::string joplin_token;
};

ExportManager::ExportManager() : pimpl_(std::make_unique<Impl>()) {}

ExportManager::~ExportManager() {}

ExportManager& ExportManager::Instance() {
    static ExportManager instance;
    return instance;
}

bool ExportManager::ExportConversationToMarkdown(int64_t conversationId, const std::string& filePath) const {
    CS_LOG_INFO("ExportManager", "Exporting conversation %lld to Markdown: %s", 
               conversationId, filePath.c_str());
    return MarkdownExporter::Instance().ExportConversation(conversationId, filePath);
}

bool ExportManager::ExportConversationToWord(int64_t conversationId, const std::string& filePath) const {
    CS_LOG_INFO("ExportManager", "Exporting conversation %lld to Word: %s", 
               conversationId, filePath.c_str());
    return WordExporter::Instance().ExportConversation(conversationId, filePath);
}

bool ExportManager::ExportConversationToImage(int64_t conversationId, const std::string& filePath) const {
    CS_LOG_INFO("ExportManager", "Exporting conversation %lld to Image: %s", 
               conversationId, filePath.c_str());
    return ImageExporter::Instance().ExportConversation(conversationId, filePath);
}

bool ExportManager::ExportConversationToNotion(int64_t conversationId, const std::string& notionDbId) const {
    CS_LOG_INFO("ExportManager", "Exporting conversation %lld to Notion DB: %s", 
               conversationId, notionDbId.c_str());
    // TODO: Implement Notion API export
    return false;
}

bool ExportManager::ExportConversationToObsidian(int64_t conversationId, const std::string& vaultPath) const {
    CS_LOG_INFO("ExportManager", "Exporting conversation %lld to Obsidian vault: %s", 
               conversationId, vaultPath.c_str());
    // TODO: Implement Obsidian export (write .md file to vault)
    return false;
}

bool ExportManager::ExportConversationToSiyuan(int64_t conversationId, const std::string& siyuanUrl) const {
    CS_LOG_INFO("ExportManager", "Exporting conversation %lld to Siyuan: %s", 
               conversationId, siyuanUrl.c_str());
    // TODO: Implement Siyuan API export
    return false;
}

bool ExportManager::ExportConversationToYuque(int64_t conversationId, const std::string& repoId) const {
    CS_LOG_INFO("ExportManager", "Exporting conversation %lld to Yuque: %s", 
               conversationId, repoId.c_str());
    // TODO: Implement Yuque API export
    return false;
}

bool ExportManager::ExportConversationToJoplin(int64_t conversationId, const std::string& joplinUrl) const {
    CS_LOG_INFO("ExportManager", "Exporting conversation %lld to Joplin: %s", 
               conversationId, joplinUrl.c_str());
    // TODO: Implement Joplin API export
    return false;
}

bool ExportManager::ExportConversationToJson(int64_t conversationId, const std::string& filePath) const {
    CS_LOG_INFO("ExportManager", "Exporting conversation %lld to JSON: %s", 
               conversationId, filePath.c_str());
    return JsonExporter::Instance().ExportConversation(conversationId, filePath);
}

void ExportManager::SetNotionConfig(const std::string& token, const std::string& dbId) {
    pimpl_->notion_token = token;
    pimpl_->notion_db_id = dbId;
}

void ExportManager::SetObsidianConfig(const std::string& vaultPath) {
    pimpl_->obsidian_vault_path = vaultPath;
}

void ExportManager::SetSiyuanConfig(const std::string& apiUrl, const std::string& token) {
    pimpl_->siyuan_api_url = apiUrl;
    pimpl_->siyuan_token = token;
}

void ExportManager::SetYuqueConfig(const std::string& token, const std::string& space, const std::string& repo) {
    pimpl_->yuque_token = token;
    pimpl_->yuque_space = space;
    pimpl_->yuque_repo = repo;
}

void ExportManager::SetJoplinConfig(const std::string& apiUrl, const std::string& token) {
    pimpl_->joplin_api_url = apiUrl;
    pimpl_->joplin_token = token;
}

} // namespace cs
