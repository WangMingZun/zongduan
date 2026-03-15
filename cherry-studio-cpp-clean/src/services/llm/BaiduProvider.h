#pragma once

#include "ILLMProvider.h"

namespace cs {

class BaiduProvider : public ILLMProvider {
public:
    BaiduProvider();
    
    bool Authenticate(const std::string& api_key) override;
    LLMResponse Call(const LLMRequest& request) override;
    void CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) override;
    std::vector<std::string> ListModels() override;

private:
    std::string api_key_;
    std::string secret_key_;
    std::string api_base_;
    std::string access_token_;
    
    // 获取百度 API 的 access_token
    bool GetAccessToken();
    // 刷新 access_token
    bool RefreshAccessToken();
};

} // namespace cs
