#include "VectorStore.h"
#include "Logger.h"
#include "Database.h"
#include <sstream>
#include <cmath>
#include <algorithm>

namespace cs {

class VectorStore::Impl {
public:
    bool Initialize(const std::string& db_path) {
        // 初始化向量数据库，使用sqlite-vec扩展
        // 在这里我们使用sqlite3的C API来初始化向量存储
        sqlite3* db = Database::Instance().GetHandle();
        if (!db) {
            CS_LOG_ERROR("VectorStore", "Database not initialized");
            return false;
        }

        // 创建向量表
        const char* create_table_sql = R"(
            CREATE TABLE IF NOT EXISTS vector_chunks (
                id INTEGER PRIMARY KEY,
                chunk_id INTEGER NOT NULL,
                content TEXT NOT NULL,
                embedding BLOB NOT NULL
            );
        )";

        int rc = sqlite3_exec(db, create_table_sql, 0, 0, 0);
        if (rc != SQLITE_OK) {
            CS_LOG_ERROR("VectorStore", std::string("Failed to create vector table: ") + sqlite3_errmsg(db));
            return false;
        }

        CS_LOG_INFO("VectorStore", "Vector store initialized at: " + db_path);
        return true;
    }

    bool InsertVector(int64_t chunk_id, const std::vector<float>& embedding, const std::string& content) {
        sqlite3* db = Database::Instance().GetHandle();
        if (!db) {
            CS_LOG_ERROR("VectorStore", "Database not initialized");
            return false;
        }

        // 准备插入语句
        const char* insert_sql = R"(
            INSERT INTO vector_chunks (chunk_id, content, embedding)
            VALUES (?, ?, ?);
        )";

        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db, insert_sql, -1, &stmt, NULL);
        if (rc != SQLITE_OK) {
            CS_LOG_ERROR("VectorStore", std::string("Failed to prepare insert statement: ") + sqlite3_errmsg(db));
            return false;
        }

        // 绑定参数
        sqlite3_bind_int64(stmt, 1, chunk_id);
        sqlite3_bind_text(stmt, 2, content.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_blob(stmt, 3, embedding.data(), static_cast<int>(embedding.size() * sizeof(float)), SQLITE_STATIC);

        // 执行插入
        rc = sqlite3_step(stmt);
        if (rc != SQLITE_DONE) {
            CS_LOG_ERROR("VectorStore", std::string("Failed to insert vector: ") + sqlite3_errmsg(db));
            sqlite3_finalize(stmt);
            return false;
        }

        sqlite3_finalize(stmt);
        return true;
    }

    std::vector<VectorStoreQueryResult> Search(const std::vector<float>& query_embedding, int k) {
        std::vector<VectorStoreQueryResult> results;

        sqlite3* db = Database::Instance().GetHandle();
        if (!db) {
            CS_LOG_ERROR("VectorStore", "Database not initialized");
            return results;
        }

        // 简单的余弦相似度搜索实现
        // 实际应用中应该使用sqlite-vec扩展来执行向量搜索
        const char* select_sql = R"(
            SELECT chunk_id, content, embedding FROM vector_chunks;
        )";

        sqlite3_stmt* stmt;
        int rc = sqlite3_prepare_v2(db, select_sql, -1, &stmt, NULL);
        if (rc != SQLITE_OK) {
            CS_LOG_ERROR("VectorStore", std::string("Failed to prepare select statement: ") + sqlite3_errmsg(db));
            return results;
        }

        // 存储所有向量及其相似度
        std::vector<std::pair<float, VectorStoreQueryResult>> all_results;

        while ((rc = sqlite3_step(stmt)) == SQLITE_ROW) {
            int64_t chunk_id = sqlite3_column_int64(stmt, 0);
            const char* content = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
            const void* blob_data = sqlite3_column_blob(stmt, 2);
            int blob_size = sqlite3_column_bytes(stmt, 2);

            // 从BLOB恢复嵌入向量
            size_t float_count = blob_size / sizeof(float);
            const float* embedding_data = static_cast<const float*>(blob_data);
            std::vector<float> stored_embedding(embedding_data, embedding_data + float_count);

            // 计算余弦相似度
            float similarity = CalculateCosineSimilarity(query_embedding, stored_embedding);

            VectorStoreQueryResult result;
            result.chunk_id = chunk_id;
            result.similarity = similarity;
            result.content = std::string(content);

            all_results.emplace_back(similarity, result);
        }

        sqlite3_finalize(stmt);

        // 按相似度排序并取前k个
        std::sort(all_results.begin(), all_results.end(), [](const auto& a, const auto& b) {
            return a.first > b.first; // 降序排列
        });

        // 取前k个结果
        size_t count = std::min(static_cast<size_t>(k), all_results.size());
        for (size_t i = 0; i < count; ++i) {
            results.push_back(all_results[i].second);
        }

        return results;
    }

    void Close() {
        // 向量存储通常不需要专门的关闭操作，因为依赖于底层数据库
    }

private:
    float CalculateCosineSimilarity(const std::vector<float>& a, const std::vector<float>& b) {
        if (a.size() != b.size()) {
            return 0.0f;
        }

        float dot_product = 0.0f;
        float norm_a = 0.0f;
        float norm_b = 0.0f;

        for (size_t i = 0; i < a.size(); ++i) {
            dot_product += a[i] * b[i];
            norm_a += a[i] * a[i];
            norm_b += b[i] * b[i];
        }

        if (norm_a == 0.0f || norm_b == 0.0f) {
            return 0.0f;
        }

        return dot_product / (std::sqrt(norm_a) * std::sqrt(norm_b));
    }
};

VectorStore::VectorStore() : pimpl_(std::make_unique<Impl>()) {}

VectorStore::~VectorStore() {
    pimpl_->Close();
}

VectorStore& VectorStore::Instance() {
    static VectorStore instance;
    return instance;
}

bool VectorStore::Initialize(const std::string& db_path) {
    return pimpl_->Initialize(db_path);
}

bool VectorStore::InsertVector(int64_t chunk_id, const std::vector<float>& embedding, const std::string& content) {
    return pimpl_->InsertVector(chunk_id, embedding, content);
}

std::vector<VectorStoreQueryResult> VectorStore::Search(const std::vector<float>& query_embedding, int k) {
    return pimpl_->Search(query_embedding, k);
}

void VectorStore::Close() {
    pimpl_->Close();
}

} // namespace cs
