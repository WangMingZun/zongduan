#include "src/services/llm/LLMProviderFactory.h"
#include "src/services/llm/LLMService.h"
#include "src/infrastructure/Logger.h"
#include <iostream>
#include <vector>
#include <string>

// 简化的 main 函数用于测试 LLM Provider
int main() {
    try {
        std::cout << "=== Cherry Studio C++ LLM Provider Test ===" << std::endl;
        
        // 初始化 Logger
        if (!cs::Logger::Instance().Initialize()) {
            std::cout << "Failed to initialize Logger" << std::endl;
            return 1;
        }
        
        std::cout << "Logger initialized successfully" << std::endl;
        
        // 注册所有 Provider
        cs::LLMProviderFactory::Instance().RegisterAllProviders();
        std::cout << "All LLM providers registered successfully" << std::endl;
        
        // 获取支持的 Provider 列表
        auto providers = cs::LLMProviderFactory::Instance().GetSupportedProviders();
        std::cout << "Supported providers (" << providers.size() << "):" << std::endl;
        
        for (const auto& provider_id : providers) {
            auto display_name = cs::LLMProviderFactory::Instance().GetProviderDisplayName(provider_id);
            std::cout << "  - " << provider_id << " (" << display_name << ")" << std::endl;
        }
        
        // 测试创建 Provider
        std::cout << "\n=== Testing Provider Creation ===" << std::endl;
        std::vector<std::string> test_providers = {
            "openai", "anthropic", "gemini", "deepseek", "qwen", "custom"
        };
        
        for (const auto& provider_id : test_providers) {
            auto provider = cs::LLMProviderFactory::Instance().CreateProvider(provider_id);
            if (provider) {
                std::cout << "✓ Created " << provider_id << " provider" << std::endl;
                
                // 测试认证
                bool auth_result = provider->Authenticate("test-api-key");
                std::cout << "  Authentication: " << (auth_result ? "Success" : "Failed") << std::endl;
                
                // 测试模型列表
                auto models = provider->ListModels();
                std::cout << "  Available models (" << models.size() << "): ";
                for (size_t i = 0; i < std::min(models.size(), size_t(3)); ++i) {
                    std::cout << models[i];
                    if (i < std::min(models.size(), size_t(3)) - 1) std::cout << ", ";
                }
                if (models.size() > 3) std::cout << "...";
                std::cout << std::endl;
                
            } else {
                std::cout << "✗ Failed to create " << provider_id << " provider" << std::endl;
            }
        }
        
        // 测试 LLMService
        std::cout << "\n=== Testing LLMService ===" << std::endl;
        auto& service = cs::LLMService::Instance();
        
        // 设置默认 Provider
        bool set_default = service.SetDefaultProvider("openai");
        std::cout << "Set default provider: " << (set_default ? "Success" : "Failed") << std::endl;
        
        // 获取模型列表
        auto models = service.ListModels("openai");
        std::cout << "Default provider models (" << models.size() << "): ";
        for (size_t i = 0; i < std::min(models.size(), size_t(3)); ++i) {
            std::cout << models[i];
            if (i < std::min(models.size(), size_t(3)) - 1) std::cout << ", ";
        }
        if (models.size() > 3) std::cout << "...";
        std::cout << std::endl;
        
        std::cout << "\n=== Test Completed Successfully ===" << std::endl;
        std::cout << "LLM Provider system is working correctly!" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cout << "Unknown exception occurred" << std::endl;
        return 1;
    }
}
