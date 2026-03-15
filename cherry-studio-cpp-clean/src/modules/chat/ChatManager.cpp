#include "ChatManager.h"
#include "infrastructure/Logger.h"
#include "infrastructure/Database.h"
#include "infrastructure/Utils.h"
#include "services/llm/LLMService.h"
#include <sstream>
#include <sqlite3.h>

namespace cs {

class ChatManager::Impl {
public:
    std::vector<Conversation> conversations;
};

ChatManager::ChatManager() : pimpl_(std::make_unique<Impl>()) {}

ChatManager::~ChatManager() {}

ChatManager& ChatManager::Instance() {
    static ChatManager instance;
    return instance;
}

int64_t ChatManager::CreateConversation(const std::string& title, int64_t assistant_id) {
    (void)assistant_id; // unused for now
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("ChatManager", "Database not initialized");
        return -1;
    }

    const char* sql = "INSERT INTO conversations (title, created_at, updated_at) VALUES (?, CURRENT_TIMESTAMP, CURRENT_TIMESTAMP);";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return -1;
    }

    sqlite3_bind_text(stmt, 1, title.c_str(), -1, SQLITE_STATIC);

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to execute statement: ") + sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return -1;
    }

    sqlite3_finalize(stmt);
    return sqlite3_last_insert_rowid(db);
}

bool ChatManager::DeleteConversation(int64_t conv_id) {
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("ChatManager", "Database not initialized");
        return false;
    }

    const char* sql = "DELETE FROM conversations WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_int64(stmt, 1, conv_id);

    rc = sqlite3_step(stmt);
    bool success = (rc == SQLITE_DONE);

    sqlite3_finalize(stmt);
    return success;
}

std::vector<Conversation> ChatManager::GetConversations() {
    std::vector<Conversation> out;
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("ChatManager", "Database not initialized");
        return out;
    }

    const char* sql = "SELECT id, title, model_id, created_at, updated_at FROM conversations ORDER BY updated_at DESC;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return out;
    }

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        Conversation c;
        c.id = sqlite3_column_int64(stmt, 0);
        const char* title = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        c.title = title ? std::string(title) : std::string();
        const char* model_id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        c.model_id = model_id ? std::string(model_id) : std::string();
        c.created_at = 0;
        c.updated_at = 0;
        out.push_back(std::move(c));
    }

    sqlite3_finalize(stmt);
    return out;
}

Conversation ChatManager::GetConversation(int64_t conv_id) {
    Conversation conv;
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("ChatManager", "Database not initialized");
        return conv;
    }

    // Get conversation details
    const char* sql = "SELECT id, title, model_id, system_prompt FROM conversations WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return conv;
    }

    sqlite3_bind_int64(stmt, 1, conv_id);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        conv.id = sqlite3_column_int64(stmt, 0);
        const char* title = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        conv.title = title ? std::string(title) : std::string();
        const char* model_id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        conv.model_id = model_id ? std::string(model_id) : std::string();
        const char* system_prompt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        conv.system_prompt = system_prompt ? std::string(system_prompt) : std::string();
    }

    sqlite3_finalize(stmt);

    // Get messages
    const char* msg_sql = "SELECT id, role, content_blob FROM messages WHERE conv_id = ? ORDER BY id ASC;";

    sqlite3_stmt* msg_stmt;
    rc = sqlite3_prepare_v2(db, msg_sql, -1, &msg_stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to prepare messages statement: ") + sqlite3_errmsg(db));
        return conv;
    }

    sqlite3_bind_int64(msg_stmt, 1, conv_id);

    while ((rc = sqlite3_step(msg_stmt)) == SQLITE_ROW) {
        Message m;
        m.id = sqlite3_column_int64(msg_stmt, 0);
        m.conversation_id = conv_id;
        const char* role = reinterpret_cast<const char*>(sqlite3_column_text(msg_stmt, 1));
        m.role = role ? std::string(role) : std::string();
        const char* content = reinterpret_cast<const char*>(sqlite3_column_text(msg_stmt, 2));
        m.content = content ? std::string(content) : std::string();
        conv.messages.push_back(std::move(m));
    }

    sqlite3_finalize(msg_stmt);
    return conv;
}

int64_t ChatManager::AddMessage(int64_t conv_id, const std::string& role, const std::string& content) {
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("ChatManager", "Database not initialized");
        return -1;
    }

    const char* sql = "INSERT INTO messages (conv_id, role, content_blob, created_at) VALUES (?, ?, ?, CURRENT_TIMESTAMP);";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return -1;
    }

    sqlite3_bind_int64(stmt, 1, conv_id);
    sqlite3_bind_text(stmt, 2, role.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, content.c_str(), -1, SQLITE_STATIC);

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to execute statement: ") + sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return -1;
    }

    sqlite3_finalize(stmt);
    return sqlite3_last_insert_rowid(db);
}

bool ChatManager::UpdateMessage(int64_t msg_id, const std::string& content) {
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("ChatManager", "Database not initialized");
        return false;
    }

    const char* sql = "UPDATE messages SET content_blob = ? WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_text(stmt, 1, content.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int64(stmt, 2, msg_id);

    rc = sqlite3_step(stmt);
    bool success = (rc == SQLITE_DONE);

    sqlite3_finalize(stmt);
    return success;
}

bool ChatManager::DeleteMessage(int64_t msg_id) {
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("ChatManager", "Database not initialized");
        return false;
    }

    const char* sql = "DELETE FROM messages WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_int64(stmt, 1, msg_id);

    rc = sqlite3_step(stmt);
    bool success = (rc == SQLITE_DONE);

    sqlite3_finalize(stmt);
    return success;
}

bool ChatManager::PinConversation(int64_t conv_id) {
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("ChatManager", "Database not initialized");
        return false;
    }

    const char* sql = "UPDATE conversations SET pinned = 1 WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_int64(stmt, 1, conv_id);

    rc = sqlite3_step(stmt);
    bool success = (rc == SQLITE_DONE);

    sqlite3_finalize(stmt);
    return success;
}

bool ChatManager::UnpinConversation(int64_t conv_id) {
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("ChatManager", "Database not initialized");
        return false;
    }

    const char* sql = "UPDATE conversations SET pinned = 0 WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("ChatManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_int64(stmt, 1, conv_id);

    rc = sqlite3_step(stmt);
    bool success = (rc == SQLITE_DONE);

    sqlite3_finalize(stmt);
    return success;
}

// 新增：发送消息并调用 LLM
std::future<std::string> ChatManager::SendMessageAndCallLLM(int64_t conv_id, const std::string& user_message, const std::string& model_id) {
    return std::async(std::launch::async, [this, conv_id, user_message, model_id]() -> std::string {
        CS_LOG_INFO("ChatManager", "Sending message to conversation %lld with model %s", 
                   conv_id, model_id.c_str());
        
        // 获取对话信息
        Conversation conv = GetConversation(conv_id);
        if (conv.id == -1) {
            CS_LOG_ERROR("ChatManager", "Conversation not found: " + std::to_string(conv_id));
            return "Error: Conversation not found";
        }
        
        // 构建 LLM 请求
        cs::LLMRequest request;
        request.model_id = model_id.empty() ? conv.model_id : model_id;
        request.provider_id = ""; // 使用默认 provider
        
        // 添加系统提示词
        if (!conv.system_prompt.empty()) {
            request.messages.push_back({"system", conv.system_prompt, std::nullopt, std::nullopt, std::nullopt});
        }
        
        // 添加历史消息（最近的 10 条）
        size_t start_idx = conv.messages.size() > 10 ? conv.messages.size() - 10 : 0;
        for (size_t i = start_idx; i < conv.messages.size(); ++i) {
            const auto& msg = conv.messages[i];
            request.messages.push_back({msg.role, msg.content, std::nullopt, std::nullopt, std::nullopt});
        }
        
        // 添加当前用户消息
        request.messages.push_back({"user", user_message, std::nullopt, std::nullopt, std::nullopt});
        
        request.temperature = 0.7;
        request.max_tokens = 4096;
        request.stream = false;
        
        // 调用 LLMService
        try {
            cs::LLMResponse response = cs::LLMService::Instance().Call(request);
            if (!response.content.empty()) {
                CS_LOG_INFO("ChatManager", "Got LLM response for conversation %lld", conv_id);
                
                // 保存助手回复到数据库
                AddMessage(conv_id, "assistant", response.content);
                
                return response.content;
            } else {
                CS_LOG_ERROR("ChatManager", "Empty LLM response for conversation %lld", conv_id);
                return "Error: Empty response";
            }
        } catch (const std::exception& ex) {
            CS_LOG_ERROR("ChatManager", std::string("LLM call failed: ") + ex.what());
            return "Error: LLM call failed - " + std::string(ex.what());
        }
    });
}

} // namespace cs
