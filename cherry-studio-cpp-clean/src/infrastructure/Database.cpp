#include "Database.h"
#include "Logger.h"
#include "Utils.h"
#include "DatabaseSchema.h"
#include <filesystem>

namespace cs {

Database& Database::Instance() {
    static Database inst;
    return inst;
}

Database::Database() : db_(nullptr) {}

Database::~Database() {
    Close();
}

bool Database::Initialize(const std::string& db_path, const std::string& password) {
    std::lock_guard<std::mutex> lock(mutex_);

    // 确保目录存在
    std::filesystem::path db_file(db_path);
    Utils::EnsureDirectoryExists(db_file.parent_path().string());

    // 打开数据库连接
    if (sqlite3_open(db_path.c_str(), &db_) != SQLITE_OK) {
        CS_LOG_ERROR("Database", std::string("Failed to open database: ") + db_path);
        return false;
    }

    // 如果提供了密钥（sqlcipher），执行初始化
    if (!password.empty()) {
        std::string pragma = std::string("PRAGMA key = '") + password + "';";
        if (sqlite3_exec(db_, pragma.c_str(), nullptr, nullptr, nullptr) != SQLITE_OK) {
            CS_LOG_WARN("Database", "Failed to set database encryption key");
        }
    }

    // 启用外键约束
    sqlite3_exec(db_, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);

    // 创建所有必需的表
    if (!CreateTables()) {
        Close();
        return false;
    }

    CS_LOG_INFO("Database", std::string("Database initialized: ") + db_path);
    return true;
}

bool Database::CreateTables() {
    const std::vector<std::string> tables = {
        // 应用元数据表
        "CREATE TABLE IF NOT EXISTS app_meta ("
        "    key TEXT PRIMARY KEY,"
        "    value TEXT"
        ");",

        // 对话表
        "CREATE TABLE IF NOT EXISTS conversations ("
        "    id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "    title TEXT NOT NULL,"
        "    model_id TEXT NOT NULL,"
        "    system_prompt TEXT,"
        "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
        "    updated_at DATETIME DEFAULT CURRENT_TIMESTAMP"
        ");",

        // 消息表
        "CREATE TABLE IF NOT EXISTS messages ("
        "    id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "    conv_id INTEGER NOT NULL,"
        "    role TEXT NOT NULL,"
        "    content_blob BLOB NOT NULL,"
        "    metadata TEXT,"
        "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
        "    FOREIGN KEY(conv_id) REFERENCES conversations(id) ON DELETE CASCADE"
        ");",

        // 助手表
        "CREATE TABLE IF NOT EXISTS assistants ("
        "    id TEXT PRIMARY KEY,"
        "    name TEXT UNIQUE NOT NULL,"
        "    system_prompt TEXT,"
        "    model_id TEXT,"
        "    description TEXT,"
        "    avatar_url TEXT,"
        "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
        ");",

        // 模型表
        "CREATE TABLE IF NOT EXISTS models ("
        "    id TEXT PRIMARY KEY,"
        "    provider_id TEXT NOT NULL,"
        "    display_name TEXT NOT NULL,"
        "    vision INTEGER DEFAULT 0,"
        "    function_call INTEGER DEFAULT 0,"
        "    max_tokens INTEGER DEFAULT 4096,"
        "    context_size INTEGER DEFAULT 8000,"
        "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
        ");",

        // 提供商表
        "CREATE TABLE IF NOT EXISTS providers ("
        "    id TEXT PRIMARY KEY,"
        "    name TEXT UNIQUE NOT NULL,"
        "    api_key_enc TEXT,"
        "    api_base TEXT,"
        "    api_version TEXT,"
        "    config_json TEXT,"
        "    enabled INTEGER DEFAULT 1,"
        "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
        ");",

        // 知识库表
        "CREATE TABLE IF NOT EXISTS knowledge_bases ("
        "    id TEXT PRIMARY KEY,"
        "    name TEXT UNIQUE NOT NULL,"
        "    description TEXT,"
        "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP"
        ");",

        // 文档表
        "CREATE TABLE IF NOT EXISTS documents ("
        "    id TEXT PRIMARY KEY,"
        "    kb_id TEXT NOT NULL,"
        "    file_name TEXT,"
        "    file_size INTEGER,"
        "    vector_count INTEGER DEFAULT 0,"
        "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
        "    FOREIGN KEY(kb_id) REFERENCES knowledge_bases(id) ON DELETE CASCADE"
        ");",

        // 向量表
        "CREATE TABLE IF NOT EXISTS vectors ("
        "    id TEXT PRIMARY KEY,"
        "    doc_id TEXT NOT NULL,"
        "    chunk_text TEXT,"
        "    embedding BLOB,"
        "    metadata TEXT,"
        "    created_at DATETIME DEFAULT CURRENT_TIMESTAMP,"
        "    FOREIGN KEY(doc_id) REFERENCES documents(id) ON DELETE CASCADE"
        ");"
    };

    for (const auto& sql : tables) {
        if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, nullptr) != SQLITE_OK) {
            CS_LOG_ERROR("Database", std::string("Failed to create table: ") + sqlite3_errmsg(db_));
            return false;
        }
    }

    return true;
}

bool Database::ExecuteSQL(const std::string& sql) {
    std::lock_guard<std::mutex> lock(mutex_);

    if (!db_) {
        CS_LOG_ERROR("Database", "Database not initialized");
        return false;
    }

    char* errMsg = nullptr;
    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
        CS_LOG_ERROR("Database", std::string("SQL execution error: ") + errMsg + " (SQL: " + sql + ")");
        sqlite3_free(errMsg);
        return false;
    }

    return true;
}

std::vector<DatabaseRow> Database::Query(const std::string& sql) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<DatabaseRow> results;

    if (!db_) {
        CS_LOG_ERROR("Database", "Database not initialized");
        return results;
    }

    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
        CS_LOG_ERROR("Database", std::string("SQL prepare error: ") + sqlite3_errmsg(db_));
        return results;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        DatabaseRow row;
        int colCount = sqlite3_column_count(stmt);

        for (int i = 0; i < colCount; i++) {
            const char* colName = sqlite3_column_name(stmt, i);
            const char* colValue = reinterpret_cast<const char*>(sqlite3_column_text(stmt, i));

            if (colName && colValue) {
                row[colName] = colValue;
            }
        }

        results.push_back(row);
    }

    sqlite3_finalize(stmt);
    return results;
}

std::optional<std::string> Database::QueryScalar(const std::string& sql) {
    auto results = Query(sql);
    if (results.empty()) {
        return std::nullopt;
    }

    // 返回第一列的第一个值
    for (const auto& [key, value] : results[0]) {
        return value;
    }

    return std::nullopt;
}

bool Database::BeginTransaction() {
    return ExecuteSQL("BEGIN TRANSACTION;");
}

bool Database::CommitTransaction() {
    return ExecuteSQL("COMMIT;");
}

bool Database::RollbackTransaction() {
    return ExecuteSQL("ROLLBACK;");
}

long long Database::GetLastInsertId() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (!db_) return -1;
    return sqlite3_last_insert_rowid(db_);
}

void Database::Close() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (db_) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

sqlite3* Database::GetHandle() {
    return db_;
}

} // namespace cs
