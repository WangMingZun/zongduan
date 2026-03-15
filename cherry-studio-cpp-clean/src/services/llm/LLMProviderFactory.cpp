#include "LLMProviderFactory.h"
#include "LLMService.h"
#include "infrastructure/Logger.h"

// 包含所有 Provider 头文件
#include "OpenAIProvider.h"
#include "AnthropicProvider.h"
#include "GeminiProvider.h"
#include "AzureProvider.h"
#include "DeepSeekProvider.h"
#include "QwenProvider.h"
#include "ZhipuProvider.h"
#include "MoonshotProvider.h"
#include "BaiduProvider.h"
#include "GroqProvider.h"
#include "MistralProvider.h"
#include "FireworksProvider.h"
#include "SiliconFlowProvider.h"
#include "TogetherProvider.h"
#include "PerplexityProvider.h"
#include "CustomProvider.h"

namespace cs {

LLMProviderFactory& LLMProviderFactory::Instance() {
    static LLMProviderFactory instance;
    return instance;
}

void LLMProviderFactory::RegisterAllProviders() {
    LLMService& service = LLMService::Instance();
    
    // 初始化 Provider 信息
    provider_info_ = {
        {"openai", "OpenAI"},
        {"anthropic", "Anthropic"},
        {"google", "Google Gemini"},
        {"azure", "Azure OpenAI"},
        {"deepseek", "DeepSeek"},
        {"qwen", "通义千问 (Qwen)"},
        {"zhipu", "智谱 AI"},
        {"moonshot", "Kimi (Moonshot)"},
        {"baidu", "文心一言 (ERNIE)"},
        {"groq", "Groq"},
        {"mistral", "Mistral AI"},
        {"fireworks", "Fireworks AI"},
        {"siliconflow", "SiliconFlow"},
        {"together", "Together AI"},
        {"perplexity", "Perplexity"},
        {"custom", "自定义 Provider"}
    };
    
    // 注册所有 Provider
    service.RegisterProvider("openai", std::make_unique<OpenAIProvider>());
    service.RegisterProvider("anthropic", std::make_unique<AnthropicProvider>());
    service.RegisterProvider("google", std::make_unique<GeminiProvider>());
    service.RegisterProvider("azure", std::make_unique<AzureProvider>());
    service.RegisterProvider("deepseek", std::make_unique<DeepSeekProvider>());
    service.RegisterProvider("qwen", std::make_unique<QwenProvider>());
    service.RegisterProvider("zhipu", std::make_unique<ZhipuProvider>());
    service.RegisterProvider("moonshot", std::make_unique<MoonshotProvider>());
    service.RegisterProvider("baidu", std::make_unique<BaiduProvider>());
    service.RegisterProvider("groq", std::make_unique<GroqProvider>());
    service.RegisterProvider("mistral", std::make_unique<MistralProvider>());
    service.RegisterProvider("fireworks", std::make_unique<FireworksProvider>());
    service.RegisterProvider("siliconflow", std::make_unique<SiliconFlowProvider>());
    service.RegisterProvider("together", std::make_unique<TogetherProvider>());
    service.RegisterProvider("perplexity", std::make_unique<PerplexityProvider>());
    service.RegisterProvider("custom", std::make_unique<CustomProvider>());
    
    // 设置默认 Provider
    service.SetDefaultProvider("openai");
    
    CS_LOG_INFO("LLMProviderFactory", "All LLM providers registered successfully");
}

std::unique_ptr<ILLMProvider> LLMProviderFactory::CreateProvider(const std::string& provider_id) {
    if (provider_id == "openai") {
        return std::make_unique<OpenAIProvider>();
    } else if (provider_id == "anthropic") {
        return std::make_unique<AnthropicProvider>();
    } else if (provider_id == "google") {
        return std::make_unique<GeminiProvider>();
    } else if (provider_id == "azure") {
        return std::make_unique<AzureProvider>();
    } else if (provider_id == "deepseek") {
        return std::make_unique<DeepSeekProvider>();
    } else if (provider_id == "qwen") {
        return std::make_unique<QwenProvider>();
    } else if (provider_id == "zhipu") {
        return std::make_unique<ZhipuProvider>();
    } else if (provider_id == "moonshot") {
        return std::make_unique<MoonshotProvider>();
    } else if (provider_id == "baidu") {
        return std::make_unique<BaiduProvider>();
    } else if (provider_id == "groq") {
        return std::make_unique<GroqProvider>();
    } else if (provider_id == "mistral") {
        return std::make_unique<MistralProvider>();
    } else if (provider_id == "fireworks") {
        return std::make_unique<FireworksProvider>();
    } else if (provider_id == "siliconflow") {
        return std::make_unique<SiliconFlowProvider>();
    } else if (provider_id == "together") {
        return std::make_unique<TogetherProvider>();
    } else if (provider_id == "perplexity") {
        return std::make_unique<PerplexityProvider>();
    } else if (provider_id == "custom") {
        return std::make_unique<CustomProvider>();
    }
    
    CS_LOG_WARN("LLMProviderFactory", "Unknown provider: " + provider_id);
    return nullptr;
}

std::vector<std::string> LLMProviderFactory::GetSupportedProviders() {
    std::vector<std::string> providers;
    for (const auto& [id, name] : provider_info_) {
        providers.push_back(id);
    }
    return providers;
}

std::string LLMProviderFactory::GetProviderDisplayName(const std::string& provider_id) {
    auto it = provider_info_.find(provider_id);
    return it != provider_info_.end() ? it->second : provider_id;
}

} // namespace cs
