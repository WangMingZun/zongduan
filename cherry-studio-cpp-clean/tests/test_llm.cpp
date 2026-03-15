#include <gtest/gtest.h>
#include "../src/services/llm/LLMService.h"
#include "../src/services/llm/OpenAIProvider.h"

using namespace cs;

TEST(LLMServiceTest, ProviderRegistration) {
    LLMService& service = LLMService::Instance();
    auto provider = std::make_unique<OpenAIProvider>();
    provider->Authenticate("test-key");
    
    EXPECT_TRUE(service.RegisterProvider("openai", std::move(provider)));
    EXPECT_TRUE(service.SetDefaultProvider("openai"));
}

TEST(LLMServiceTest, ModelListing) {
    LLMService& service = LLMService::Instance();
    auto models = service.ListModels("openai");
    EXPECT_FALSE(models.empty());
}
