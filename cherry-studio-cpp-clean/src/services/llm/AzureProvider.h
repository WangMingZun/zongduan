#pragma once

#include "ILLMProvider.h"

namespace cs {

class AzureProvider : public ILLMProvider {
public:
    AzureProvider();
    
    bool Authenticate(const std::string& api_key) override;
    LLMResponse Call(const LLMRequest& request) override;
    void CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) override;
    std::vector<std::string> ListModels() override;
    
    // 设置 Azure 特定配置
    void SetResourceName(const std::string& resource_name);
    void SetApiVersion(const std::string& api_version);

private:
    std::string api_key_;
    std::string api_base_;
    std::string resource_name_;
    std::string api_version_;
};

} // namespace cs
