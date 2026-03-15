================================================================================
Cherry Studio C++ - 应用逻辑层完整实现
================================================================================

================================================================================
FILE: src/modules/chat/ChatManager.h
================================================================================

#pragma once

#include <string>
#include <vector>
#include <memory>
#include <optional>
#include <cstdint>
#include <map>
#include <mutex>

namespace cs {

struct Conversation {
    int64_t id;
    std::string title;
    std::string model_id;
    std::string system_prompt;
    std::int64_t created_at;
    std::vector<struct Message> messages;
};

class ChatManager {
public:
    static ChatManager& Instance();

    // Conversation management
    std::optional<int64_t> CreateConversation(const std::string& title, 
                                             const std::string& model_id);
    std::optional<Conversation> GetConversation(int64_t conv_id);
    bool DeleteConversation(int64_t conv_id);
    bool RenameConversation(int64_t conv_id, const std::string& new_title);
    std::vector<Conversation> ListConversations();

    // Message management
    std::optional<int64_t> AddMessage(int64_t conv_id, const std::string& role,
                                     const std::string& content);
    bool DeleteMessage(int64_t msg_id);
    std::vector<Message> GetMessages(int64_t conv_id);

    // Chat streaming
    void SendMessageStream(int64_t conv_id, const std::string& content,
                          std::function<void(const std::string&)> onChunk);

    // Clear conversation history
    bool ClearConversation(int64_t conv_id);

private:
    ChatManager();
    std::mutex mutex_;
};

} // namespace cs

================================================================================
FILE: src/modules/chat/ChatManager.cpp
================================================================================

#include "ChatManager.h"
#include "../../infrastructure/Database.h"
#include "../../infrastructure/Logger.h"
#include "../../services/llm/LLMService.h"
#include <sstream>

namespace cs {

ChatManager& ChatManager::Instance() {
    static ChatManager inst;
    return inst;
}

ChatManager::ChatManager() {}

std::optional<int64_t> ChatManager::CreateConversation(const std::string& title,
                                                      const std::string& model_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::string sql = "INSERT INTO conversations (title, model_id, created_at, updated_at) "
                     "VALUES ('" + title + "', '" + model_id + "', datetime('now'), datetime('now'));";
    
    if (!Database::Instance().ExecuteSQL(sql)) {
        LOG_ERROR("Failed to create conversation");
        return std::nullopt;
    }
    
    return Database::Instance().GetLastInsertId();
}

std::optional<Conversation> ChatManager::GetConversation(int64_t conv_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::string sql = "SELECT id, title, model_id, system_prompt, created_at "
                     "FROM conversations WHERE id = " + std::to_string(conv_id) + ";";
    
    auto results = Database::Instance().Query(sql);
    if (results.empty()) {
        return std::nullopt;
    }
    
    const auto& row = results[0];
    Conversation conv;
    conv.id = conv_id;
    conv.title = row.at("title");
    conv.model_id = row.at("model_id");
    conv.system_prompt = row.at("system_prompt");
    
    // Get messages
    std::string msg_sql = "SELECT role, content_blob FROM messages "
                         "WHERE conv_id = " + std::to_string(conv_id) + " "
                         "ORDER BY created_at;";
    auto msg_results = Database::Instance().Query(msg_sql);
    
    for (const auto& msg_row : msg_results) {
        Message msg;
        msg.role = msg_row.at("role");
        msg.content = msg_row.at("content_blob");
        conv.messages.push_back(msg);
    }
    
    return conv;
}

bool ChatManager::DeleteConversation(int64_t conv_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::string sql = "DELETE FROM conversations WHERE id = " + std::to_string(conv_id) + ";";
    return Database::Instance().ExecuteSQL(sql);
}

bool ChatManager::RenameConversation(int64_t conv_id, const std::string& new_title) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::string sql = "UPDATE conversations SET title = '" + new_title + "' "
                     "WHERE id = " + std::to_string(conv_id) + ";";
    return Database::Instance().ExecuteSQL(sql);
}

std::vector<Conversation> ChatManager::ListConversations() {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Conversation> conversations;
    
    std::string sql = "SELECT id, title, model_id, created_at FROM conversations "
                     "ORDER BY created_at DESC;";
    
    auto results = Database::Instance().Query(sql);
    for (const auto& row : results) {
        Conversation conv;
        conv.id = std::stoll(row.at("id"));
        conv.title = row.at("title");
        conv.model_id = row.at("model_id");
        conversations.push_back(conv);
    }
    
    return conversations;
}

std::optional<int64_t> ChatManager::AddMessage(int64_t conv_id, const std::string& role,
                                              const std::string& content) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::string sql = "INSERT INTO messages (conv_id, role, content_blob, created_at) "
                     "VALUES (" + std::to_string(conv_id) + ", '" + role + "', '" + content + "', datetime('now'));";
    
    if (!Database::Instance().ExecuteSQL(sql)) {
        LOG_ERROR("Failed to add message");
        return std::nullopt;
    }
    
    return Database::Instance().GetLastInsertId();
}

bool ChatManager::DeleteMessage(int64_t msg_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::string sql = "DELETE FROM messages WHERE id = " + std::to_string(msg_id) + ";";
    return Database::Instance().ExecuteSQL(sql);
}

std::vector<Message> ChatManager::GetMessages(int64_t conv_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Message> messages;
    
    std::string sql = "SELECT role, content_blob FROM messages "
                     "WHERE conv_id = " + std::to_string(conv_id) + " "
                     "ORDER BY created_at;";
    
    auto results = Database::Instance().Query(sql);
    for (const auto& row : results) {
        Message msg;
        msg.role = row.at("role");
        msg.content = row.at("content_blob");
        messages.push_back(msg);
    }
    
    return messages;
}

void ChatManager::SendMessageStream(int64_t conv_id, const std::string& content,
                                   std::function<void(const std::string&)> onChunk) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto conv = GetConversation(conv_id);
    if (!conv) {
        LOG_ERROR("Conversation not found: {}", conv_id);
        return;
    }
    
    // Add user message
    AddMessage(conv_id, "user", content);
    
    // Prepare messages for LLM
    std::vector<Message> messages = conv->messages;
    messages.push_back({{"user", content}});
    
    // Call LLM service
    LLMService::Instance().ChatStream(conv->model_id, messages, onChunk);
}

bool ChatManager::ClearConversation(int64_t conv_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::string sql = "DELETE FROM messages WHERE conv_id = " + std::to_string(conv_id) + ";";
    return Database::Instance().ExecuteSQL(sql);
}

} // namespace cs

================================================================================
FILE: src/modules/assistant/AssistantManager.h
================================================================================

#pragma once

#include <string>
#include <vector>
#include <optional>
#include <map>
#include <mutex>

namespace cs {

struct Assistant {
    std::string id;
    std::string name;
    std::string system_prompt;
    std::string model_id;
    std::string description;
    std::string avatar_url;
};

class AssistantManager {
public:
    static AssistantManager& Instance();

    bool CreateAssistant(const std::string& id, const std::string& name,
                        const std::string& system_prompt, const std::string& model_id);
    
    std::optional<Assistant> GetAssistant(const std::string& id);
    bool DeleteAssistant(const std::string& id);
    bool UpdateAssistant(const std::string& id, const std::string& name,
                        const std::string& system_prompt);
    
    std::vector<Assistant> ListAssistants();

private:
    AssistantManager();
    std::mutex mutex_;
};

} // namespace cs

================================================================================
FILE: src/modules/assistant/AssistantManager.cpp
================================================================================

#include "AssistantManager.h"
#include "../../infrastructure/Database.h"
#include "../../infrastructure/Logger.h"

namespace cs {

AssistantManager& AssistantManager::Instance() {
    static AssistantManager inst;
    return inst;
}

AssistantManager::AssistantManager() {}

bool AssistantManager::CreateAssistant(const std::string& id, const std::string& name,
                                      const std::string& system_prompt,
                                      const std::string& model_id) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::string sql = "INSERT INTO assistants (id, name, system_prompt, model_id) "
                     "VALUES ('" + id + "', '" + name + "', '" + system_prompt + "', '"
                     + model_id + "');";
    
    return Database::Instance().ExecuteSQL(sql);
}

std::optional<Assistant> AssistantManager::GetAssistant(const std::string& id) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::string sql = "SELECT id, name, system_prompt, model_id, description, avatar_url "
                     "FROM assistants WHERE id = '" + id + "';";
    
    auto results = Database::Instance().Query(sql);
    if (results.empty()) {
        return std::nullopt;
    }
    
    const auto& row = results[0];
    Assistant asst;
    asst.id = row.at("id");
    asst.name = row.at("name");
    asst.system_prompt = row.at("system_prompt");
    asst.model_id = row.at("model_id");
    asst.description = row.at("description");
    asst.avatar_url = row.at("avatar_url");
    
    return asst;
}

bool AssistantManager::DeleteAssistant(const std::string& id) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::string sql = "DELETE FROM assistants WHERE id = '" + id + "';";
    return Database::Instance().ExecuteSQL(sql);
}

bool AssistantManager::UpdateAssistant(const std::string& id, const std::string& name,
                                      const std::string& system_prompt) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::string sql = "UPDATE assistants SET name = '" + name + "', "
                     "system_prompt = '" + system_prompt + "' WHERE id = '" + id + "';";
    return Database::Instance().ExecuteSQL(sql);
}

std::vector<Assistant> AssistantManager::ListAssistants() {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<Assistant> assistants;
    
    std::string sql = "SELECT id, name, system_prompt, model_id FROM assistants;";
    
    auto results = Database::Instance().Query(sql);
    for (const auto& row : results) {
        Assistant asst;
        asst.id = row.at("id");
        asst.name = row.at("name");
        asst.system_prompt = row.at("system_prompt");
        asst.model_id = row.at("model_id");
        assistants.push_back(asst);
    }
    
    return assistants;
}

} // namespace cs

================================================================================
FILE: src/modules/model/ModelManager.h
================================================================================

#pragma once

#include <string>
#include <vector>
#include <optional>
#include <map>

namespace cs {

struct ModelInfo {
    std::string id;
    std::string provider_id;
    std::string display_name;
    bool vision = false;
    bool function_call = false;
    int max_tokens = 4096;
};

class ModelManager {
public:
    static ModelManager& Instance();

    bool RegisterModel(const std::string& id, const std::string& provider_id,
                      const std::string& display_name, bool vision = false,
                      bool function_call = false);
    
    std::optional<ModelInfo> GetModel(const std::string& id);
    std::vector<ModelInfo> ListModelsByProvider(const std::string& provider_id);
    std::vector<ModelInfo> ListAllModels();

private:
    ModelManager();
    std::map<std::string, ModelInfo> models_;
};

} // namespace cs

================================================================================
FILE: src/modules/model/ModelManager.cpp
================================================================================

#include "ModelManager.h"
#include "../../infrastructure/Logger.h"

namespace cs {

ModelManager& ModelManager::Instance() {
    static ModelManager inst;
    return inst;
}

ModelManager::ModelManager() {
    // Register default models
    RegisterModel("gpt-4o", "openai", "GPT-4O", true, true);
    RegisterModel("gpt-4", "openai", "GPT-4", true, true);
    RegisterModel("gpt-3.5-turbo", "openai", "GPT-3.5 Turbo", false, true);
}

bool ModelManager::RegisterModel(const std::string& id, const std::string& provider_id,
                                const std::string& display_name, bool vision,
                                bool function_call) {
    ModelInfo info{id, provider_id, display_name, vision, function_call};
    models_[id] = info;
    LOG_INFO("Registered model: {} ({})", id, provider_id);
    return true;
}

std::optional<ModelInfo> ModelManager::GetModel(const std::string& id) {
    auto it = models_.find(id);
    if (it != models_.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::vector<ModelInfo> ModelManager::ListModelsByProvider(const std::string& provider_id) {
    std::vector<ModelInfo> result;
    for (const auto& [id, info] : models_) {
        if (info.provider_id == provider_id) {
            result.push_back(info);
        }
    }
    return result;
}

std::vector<ModelInfo> ModelManager::ListAllModels() {
    std::vector<ModelInfo> result;
    for (const auto& [id, info] : models_) {
        result.push_back(info);
    }
    return result;
}

} // namespace cs

================================================================================
应用逻辑层说明：
- ChatManager：对话管理（创建、删除、发送消息、流式响应）
- AssistantManager：助手管理（创建、查询、更新、删除）
- ModelManager：模型管理（注册模型、查询可用模型）

这三个Manager层构成了应用的业务逻辑中枢。
===============================================================================
