#pragma once

#include "ILLMProvider.h"

namespace cs {

class SiliconFlowProvider : public ILLMProvider {
public:
    SiliconFlowProvider();
    
    bool Authenticate(const std::string& api_key) override;
    LLMResponse Call(const LLMRequest& request) override;
    void CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) override;
    std::vector<std::string> ListModels() override;

private:
    std::string api_key_;
    std::string api_base_;
};

} // namespace cs
