#pragma once

#include <string>
#include <memory>
#include <vector>

namespace cs {

struct RagResult {
    std::string content;
    std::string source;  // Document/file reference
    float relevance_score;  // 0.0 to 1.0
    std::string metadata_json;
};

class RagEngine {
public:
    static RagEngine& Instance();

    // Retrieve relevant chunks for a query
    std::vector<RagResult> Retrieve(const std::string& kbId, const std::string& query, 
                                   int topK = 5, bool useRerank = true) const;
    
    // Retrieve and format for LLM consumption
    std::string RetrieveAndFormat(const std::string& kbId, const std::string& query,
                                 int topK = 5, bool useRerank = true) const;

private:
    RagEngine();
    ~RagEngine();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs