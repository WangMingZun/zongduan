#pragma once

#include <string>
#include <memory>
#include <vector>

namespace cs {

class MultiModelRunner {
public:
    static MultiModelRunner& Instance();

    // Run a single query across multiple models in parallel
    void RunParallelQuery(const std::string& query, 
                         const std::vector<std::string>& modelIds,
                         std::function<void(const std::string& modelId, const std::string& result)> resultCallback,
                         std::function<void(const std::string& modelId, const std::string& error)> errorCallback);

private:
    MultiModelRunner();
    ~MultiModelRunner();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs