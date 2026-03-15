#pragma once

#include "ILLMProvider.h"

namespace cs {

class DeepSeekProvider : public ILLMProvider {
public:
    DeepSeekProvider();
    
    bool Authenticate(const std::string& api_key) override;
    LLMResponse Call(const LLMRequest& request) override;
    void CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) override;
    std::vector<std::string> ListModels() override;

private:
    std::string api_key_;
    std::string api_base_;
    
    // 解析推理内容（DeepSeek R1 特有的 reasoning_content 字段）
    std::string ParseReasoningContent(const nlohmann::json& response);
};

} // namespace cs
