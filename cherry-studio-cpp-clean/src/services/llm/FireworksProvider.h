#pragma once

#include "ILLMProvider.h"

namespace cs {

class FireworksProvider : public ILLMProvider {
public:
    FireworksProvider();
    
    bool Authenticate(const std::string& api_key) override;
    LLMResponse Call(const LLMRequest& request) override;
    void CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) override;
    std::vector<std::string> ListModels() override;

private:
    std::string api_key_;
    std::string api_base_;
    
    // 解析推理内容（Fireworks 推理模型）
    std::string ParseReasoningContent(const nlohmann::json& response);
};

} // namespace cs
