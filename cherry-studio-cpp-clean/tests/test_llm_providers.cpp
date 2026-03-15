#include "../src/services/llm/LLMProviderFactory.h"
#include "../src/services/llm/LLMService.h"
#include "../src/infrastructure/Logger.h"
#include <gtest/gtest.h>
#include <iostream>

using namespace cs;

class LLMProviderTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 初始化 Logger
        Logger::Instance().Initialize();
        
        // 注册所有 Provider
        LLMProviderFactory::Instance().RegisterAllProviders();
    }
};

TEST_F(LLMProviderTest, ProviderFactoryRegistration) {
    auto& factory = LLMProviderFactory::Instance();
    auto providers = factory.GetSupportedProviders();
    
    // 验证所有 Provider 都已注册
    EXPECT_GT(providers.size(), 15); // 至少有 16 个 Provider
    
    // 检查关键 Provider
    EXPECT_TRUE(std::find(providers.begin(), providers.end(), "openai") != providers.end());
    EXPECT_TRUE(std::find(providers.begin(), providers.end(), "anthropic") != providers.end());
    EXPECT_TRUE(std::find(providers.begin(), providers.end(), "deepseek") != providers.end());
    EXPECT_TRUE(std::find(providers.begin(), providers.end(), "qwen") != providers.end());
    EXPECT_TRUE(std::find(providers.begin(), providers.end(), "custom") != providers.end());
}

TEST_F(LLMProviderTest, ProviderCreation) {
    auto& factory = LLMProviderFactory::Instance();
    
    // 测试创建各种 Provider
    auto openai_provider = factory.CreateProvider("openai");
    EXPECT_NE(openai_provider, nullptr);
    
    auto anthropic_provider = factory.CreateProvider("anthropic");
    EXPECT_NE(anthropic_provider, nullptr);
    
    auto deepseek_provider = factory.CreateProvider("deepseek");
    EXPECT_NE(deepseek_provider, nullptr);
    
    auto custom_provider = factory.CreateProvider("custom");
    EXPECT_NE(custom_provider, nullptr);
    
    // 测试不存在的 Provider
    auto invalid_provider = factory.CreateProvider("invalid");
    EXPECT_EQ(invalid_provider, nullptr);
}

TEST_F(LLMProviderTest, ProviderAuthentication) {
    auto& factory = LLMProviderFactory::Instance();
    auto provider = factory.CreateProvider("openai");
    
    ASSERT_NE(provider, nullptr);
    
    // 测试认证 (使用假的 API key，只测试不崩溃)
    bool auth_result = provider->Authenticate("test-api-key");
    // 大多数 Provider 不会验证 API key 格式，所以应该返回 true
    EXPECT_TRUE(auth_result);
}

TEST_F(LLMProviderTest, ProviderModelListing) {
    auto& factory = LLMProviderFactory::Instance();
    
    std::vector<std::string> test_providers = {
        "openai", "anthropic", "deepseek", "qwen", "zhipu", 
        "moonshot", "baidu", "groq", "mistral"
    };
    
    for (const auto& provider_id : test_providers) {
        auto provider = factory.CreateProvider(provider_id);
        ASSERT_NE(provider, nullptr) << "Failed to create provider: " << provider_id;
        
        auto models = provider->ListModels();
        EXPECT_GT(models.size(), 0) << "Provider " << provider_id << " should have at least one model";
        
        // 打印模型列表用于调试
        std::cout << provider_id << " models: ";
        for (const auto& model : models) {
            std::cout << model << " ";
        }
        std::cout << std::endl;
    }
}

TEST_F(LLMProviderTest, ProviderDisplayName) {
    auto& factory = LLMProviderFactory::Instance();
    
    EXPECT_EQ(factory.GetProviderDisplayName("openai"), "OpenAI");
    EXPECT_EQ(factory.GetProviderDisplayName("anthropic"), "Anthropic");
    EXPECT_EQ(factory.GetProviderDisplayName("deepseek"), "DeepSeek");
    EXPECT_EQ(factory.GetProviderDisplayName("qwen"), "通义千问 (Qwen)");
    EXPECT_EQ(factory.GetProviderDisplayName("custom"), "自定义 Provider");
    
    // 测试不存在的 Provider
    EXPECT_EQ(factory.GetProviderDisplayName("invalid"), "invalid");
}

TEST_F(LLMProviderTest, LLMServiceIntegration) {
    auto& service = LLMService::Instance();
    
    // 测试设置默认 Provider
    EXPECT_TRUE(service.SetDefaultProvider("openai"));
    EXPECT_FALSE(service.SetDefaultProvider("invalid"));
    
    // 测试 Provider 列表
    auto models = service.ListModels("openai");
    EXPECT_GT(models.size(), 0);
}

// 主函数用于运行测试
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
