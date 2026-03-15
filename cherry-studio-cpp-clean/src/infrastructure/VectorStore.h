#pragma once

#include <string>
#include <memory>
#include <vector>

namespace cs {

struct VectorStoreQueryResult {
    int64_t chunk_id;
    float similarity;
    std::string content;
};

class VectorStore {
public:
    static VectorStore& Instance();

    bool Initialize(const std::string& db_path);
    bool InsertVector(int64_t chunk_id, const std::vector<float>& embedding, const std::string& content);
    std::vector<VectorStoreQueryResult> Search(const std::vector<float>& query_embedding, int k = 5);
    void Close();

    ~VectorStore();

private:
    VectorStore();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
