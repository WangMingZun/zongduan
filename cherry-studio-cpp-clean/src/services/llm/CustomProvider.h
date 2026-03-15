#pragma once

#include "ILLMProvider.h"

namespace cs {

class CustomProvider : public ILLMProvider {
public:
    CustomProvider();
    
    bool Authenticate(const std::string& api_key) override;
    LLMResponse Call(const LLMRequest& request) override;
    void CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) override;
    std::vector<std::string> ListModels() override;
    
    // 设置自定义 API 基础 URL
    void SetApiBase(const std::string& api_base);

private:
    std::string api_key_;
    std::string api_base_;
};

} // namespace cs
