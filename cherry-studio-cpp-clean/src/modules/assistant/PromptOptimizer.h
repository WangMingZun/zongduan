#pragma once

#include <string>
#include <memory>

namespace cs {

class PromptOptimizer {
public:
    static PromptOptimizer& Instance();

    std::string OptimizePrompt(const std::string& originalPrompt, const std::string& modelId = "");

private:
    PromptOptimizer();
    ~PromptOptimizer();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs