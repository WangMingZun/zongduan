#pragma once

#include "ILLMProvider.h"
#include <memory>
#include <map>
#include <functional>

namespace cs {

class LLMService {
public:
    static LLMService& Instance();

    bool RegisterProvider(const std::string& provider_id, std::unique_ptr<ILLMProvider> provider);
    bool SetDefaultProvider(const std::string& provider_id);
    
    LLMResponse Call(const std::string& model_id, const LLMRequest& request);
    LLMResponse Call(const LLMRequest& request);  // Uses default provider
    
    void CallStream(const std::string& model_id, const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk);
    void CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk);  // Uses default provider
    
    std::vector<std::string> ListModels(const std::string& provider_id);
    bool TestConnection(const std::string& provider_id);

    ~LLMService();

private:
    LLMService();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
