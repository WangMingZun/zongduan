#pragma once

#include <string>
#include <memory>

namespace cs {

struct ModelTestResult {
    std::string model_id;
    bool success;
    int response_time_ms;
    std::string error_message;
    int prompt_tokens = 0;
    int completion_tokens = 0;
};

class ModelTester {
public:
    static ModelTester& Instance();

    ModelTestResult TestModel(const std::string& modelId, const std::string& providerId) const;
    std::vector<ModelTestResult> TestAllModelsForProvider(const std::string& providerId) const;

private:
    ModelTester();
    ~ModelTester();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs