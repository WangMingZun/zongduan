#include "AssistantManager.h"
#include "infrastructure/Logger.h"
#include "infrastructure/Database.h"
#include "infrastructure/Utils.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <sqlite3.h>

using json = nlohmann::json;

namespace cs {

class AssistantManager::Impl {
public:
    std::vector<Assistant> assistants;
};

AssistantManager::AssistantManager() : pimpl_(std::make_unique<Impl>()) {}

AssistantManager::~AssistantManager() {}

AssistantManager& AssistantManager::Instance() {
    static AssistantManager instance;
    return instance;
}

int64_t AssistantManager::CreateAssistant(const Assistant& assistant) {
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("AssistantManager", "Database not initialized");
        return -1;
    }

    const char* sql = "INSERT INTO assistants (name, system_prompt, model_id, description, avatar_url, created_at) VALUES (?, ?, ?, ?, ?, CURRENT_TIMESTAMP);";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("AssistantManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return -1;
    }

    sqlite3_bind_text(stmt, 1, assistant.name.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, assistant.system_prompt.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, assistant.model_id.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, assistant.category.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 5, assistant.icon_url.c_str(), -1, SQLITE_STATIC);

    rc = sqlite3_step(stmt);
    if (rc != SQLITE_DONE) {
        CS_LOG_ERROR("AssistantManager", std::string("Failed to execute statement: ") + sqlite3_errmsg(db));
        sqlite3_finalize(stmt);
        return -1;
    }

    sqlite3_finalize(stmt);
    return sqlite3_last_insert_rowid(db);
}

bool AssistantManager::DeleteAssistant(int64_t assistant_id) {
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("AssistantManager", "Database not initialized");
        return false;
    }

    const char* sql = "DELETE FROM assistants WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("AssistantManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_int64(stmt, 1, assistant_id);

    rc = sqlite3_step(stmt);
    bool success = (rc == SQLITE_DONE);

    sqlite3_finalize(stmt);
    return success;
}

std::vector<Assistant> AssistantManager::GetAssistants() {
    std::vector<Assistant> out;
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("AssistantManager", "Database not initialized");
        return out;
    }

    const char* sql = "SELECT id, name, system_prompt, model_id, description, avatar_url FROM assistants;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("AssistantManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return out;
    }

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
        Assistant a;
        a.id = sqlite3_column_int64(stmt, 0);
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        a.name = name ? std::string(name) : std::string();
        const char* system_prompt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        a.system_prompt = system_prompt ? std::string(system_prompt) : std::string();
        const char* model_id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        a.model_id = model_id ? std::string(model_id) : std::string();
        const char* category = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        a.category = category ? std::string(category) : std::string();
        const char* icon_url = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
        a.icon_url = icon_url ? std::string(icon_url) : std::string();
        a.is_builtin = false; // 根据实际情况设置
        out.push_back(std::move(a));
    }

    sqlite3_finalize(stmt);
    return out;
}

Assistant AssistantManager::GetAssistant(int64_t assistant_id) {
    Assistant assistant;
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("AssistantManager", "Database not initialized");
        return assistant;
    }

    const char* sql = "SELECT id, name, system_prompt, model_id, description, avatar_url FROM assistants WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("AssistantManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return assistant;
    }

    sqlite3_bind_int64(stmt, 1, assistant_id);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        assistant.id = sqlite3_column_int64(stmt, 0);
        const char* name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        assistant.name = name ? std::string(name) : std::string();
        const char* system_prompt = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        assistant.system_prompt = system_prompt ? std::string(system_prompt) : std::string();
        const char* model_id = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        assistant.model_id = model_id ? std::string(model_id) : std::string();
        const char* category = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        assistant.category = category ? std::string(category) : std::string();
        const char* icon_url = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 5));
        assistant.icon_url = icon_url ? std::string(icon_url) : std::string();
        assistant.is_builtin = false; // 根据实际情况设置
    }

    sqlite3_finalize(stmt);
    return assistant;
}

bool AssistantManager::UpdateAssistant(const Assistant& assistant) {
    sqlite3* db = Database::Instance().GetHandle();
    if (!db) {
        CS_LOG_ERROR("AssistantManager", "Database not initialized");
        return false;
    }

    const char* sql = "UPDATE assistants SET name = ?, system_prompt = ?, model_id = ?, description = ?, avatar_url = ? WHERE id = ?;";

    sqlite3_stmt* stmt;
    int rc = sqlite3_prepare_v2(db, sql, -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        CS_LOG_ERROR("AssistantManager", std::string("Failed to prepare statement: ") + sqlite3_errmsg(db));
        return false;
    }

    sqlite3_bind_text(stmt, 1, assistant.name.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, assistant.system_prompt.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 3, assistant.model_id.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 4, assistant.category.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 5, assistant.icon_url.c_str(), -1, SQLITE_STATIC);
    sqlite3_bind_int64(stmt, 6, assistant.id);

    rc = sqlite3_step(stmt);
    bool success = (rc == SQLITE_DONE);

    sqlite3_finalize(stmt);
    return success;
}

bool AssistantManager::ImportAssistants(const std::string& json_file) {
    try {
        std::ifstream file(json_file);
        if (!file.is_open()) {
            CS_LOG_ERROR("AssistantManager", "Could not open import file: " + json_file);
            return false;
        }

        json j;
        file >> j;
        file.close();

        if (j.is_array()) {
            for (const auto& item : j) {
                Assistant assistant;
                assistant.name = item.value("name", "");
                assistant.system_prompt = item.value("system_prompt", "");
                assistant.model_id = item.value("model_id", "");
                assistant.category = item.value("category", "");
                assistant.icon_url = item.value("icon_url", "");
                assistant.is_builtin = item.value("is_builtin", false);
                CreateAssistant(assistant);
            }
        }

        CS_LOG_INFO("AssistantManager", "Successfully imported assistants from: " + json_file);
        return true;
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("AssistantManager", std::string("Import failed: ") + ex.what());
        return false;
    }
}

bool AssistantManager::ExportAssistants(const std::string& output_file) {
    try {
        std::vector<Assistant> assistants = GetAssistants();
        json j = json::array();

        for (const auto& assistant : assistants) {
            json item;
            item["id"] = assistant.id;
            item["name"] = assistant.name;
            item["system_prompt"] = assistant.system_prompt;
            item["model_id"] = assistant.model_id;
            item["category"] = assistant.category;
            item["icon_url"] = assistant.icon_url;
            item["is_builtin"] = assistant.is_builtin;
            j.push_back(item);
        }

        std::ofstream file(output_file);
        if (!file.is_open()) {
            CS_LOG_ERROR("AssistantManager", "Could not create export file: " + output_file);
            return false;
        }

        file << j.dump(4);
        file.close();

        CS_LOG_INFO("AssistantManager", "Successfully exported assistants to: " + output_file);
        return true;
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("AssistantManager", std::string("Export failed: ") + ex.what());
        return false;
    }
}

} // namespace cs
