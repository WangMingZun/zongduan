#include "ProviderRegistry.h"
#include "infrastructure/Logger.h"

namespace cs {

class ProviderRegistry::Impl {
public:
    std::map<std::string, std::unique_ptr<ILLMProvider>> providers;
};

ProviderRegistry::ProviderRegistry() : pimpl_(std::make_unique<Impl>()) {}

ProviderRegistry::~ProviderRegistry() {}

ProviderRegistry& ProviderRegistry::Instance() {
    static ProviderRegistry instance;
    return instance;
}

void ProviderRegistry::RegisterProvider(const std::string& providerId, std::unique_ptr<ILLMProvider> provider) {
    CS_LOG_INFO("ProviderRegistry", "Registering provider: %s", providerId.c_str());
    pimpl_->providers[providerId] = std::move(provider);
}

ILLMProvider* ProviderRegistry::GetProvider(const std::string& providerId) const {
    auto it = pimpl_->providers.find(providerId);
    if (it != pimpl_->providers.end()) {
        return it->second.get();
    }
    return nullptr;
}

std::vector<std::string> ProviderRegistry::GetRegisteredProviders() const {
    std::vector<std::string> result;
    for (const auto& pair : pimpl_->providers) {
        result.push_back(pair.first);
    }
    return result;
}

} // namespace cs