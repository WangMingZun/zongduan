#pragma once

#include <string>
#include <memory>
#include <optional>
#include <map>
#include <vector>
#include <sqlite3.h>
#include <mutex>

namespace cs {

/// 数据库行记录（列名 -> 值的映射）
using DatabaseRow = std::map<std::string, std::string>;

/// SQLite 数据库管理器（单例）
/// 支持：基础 CRUD、事务、加密（sqlcipher）、查询结果映射
class Database {
public:
    static Database& Instance();

    /// 初始化数据库连接并创建所有必需的表
    /// \param db_path 数据库文件路径
    /// \param password 如使用 sqlcipher，可提供密钥（可选）
    bool Initialize(const std::string& db_path, const std::string& password = "");

    /// 执行 SQL 语句（INSERT, UPDATE, DELETE, CREATE TABLE 等）
    bool ExecuteSQL(const std::string& sql);

    /// 查询数据（SELECT）
    /// \return 结果行向量，每行是列名->值的映射
    std::vector<DatabaseRow> Query(const std::string& sql);

    /// 查询单个值（常用于 COUNT, MAX 等）
    std::optional<std::string> QueryScalar(const std::string& sql);

    /// 事务支持
    bool BeginTransaction();
    bool CommitTransaction();
    bool RollbackTransaction();

    /// 获取最后插入行的 ID
    long long GetLastInsertId();

    /// 关闭数据库连接
    void Close();

    /// 获取原始 sqlite3* 句柄（仅用于高级操作）
    sqlite3* GetHandle();

    ~Database();

private:
    Database();
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool CreateTables();

    sqlite3* db_;
    mutable std::mutex mutex_;
};

} // namespace cs

