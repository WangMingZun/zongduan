#pragma once

#include "ILLMProvider.h"
#include <memory>
#include <vector>
#include <map>

namespace cs {

class LLMProviderFactory {
public:
    static LLMProviderFactory& Instance();
    
    // 注册所有内置 Provider
    void RegisterAllProviders();
    
    // 创建特定 Provider 实例
    std::unique_ptr<ILLMProvider> CreateProvider(const std::string& provider_id);
    
    // 获取所有支持的 Provider ID
    std::vector<std::string> GetSupportedProviders();
    
    // 获取 Provider 显示名称
    std::string GetProviderDisplayName(const std::string& provider_id);

private:
    LLMProviderFactory() = default;
    
    std::map<std::string, std::string> provider_info_; // provider_id -> display_name
};

} // namespace cs
