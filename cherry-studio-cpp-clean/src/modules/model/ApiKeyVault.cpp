#include "ApiKeyVault.h"
#include "infrastructure/Logger.h"

namespace cs {

class ApiKeyVault::Impl {
public:
    std::map<std::string, std::vector<std::string>> providerKeys;
    std::map<std::string, size_t> currentIndex; // For round-robin selection
};

ApiKeyVault::ApiKeyVault() : pimpl_(std::make_unique<Impl>()) {}

ApiKeyVault::~ApiKeyVault() {}

ApiKeyVault& ApiKeyVault::Instance() {
    static ApiKeyVault instance;
    return instance;
}

void ApiKeyVault::StoreApiKey(const std::string& providerId, const std::string& apiKey) {
    CS_LOG_INFO("ApiKeyVault", "Storing API key for provider: %s", providerId.c_str());
    pimpl_->providerKeys[providerId].push_back(apiKey);
    pimpl_->currentIndex[providerId] = 0; // Reset index when adding new key
}

void ApiKeyVault::StoreMultipleApiKeys(const std::string& providerId, const std::vector<std::string>& apiKeys) {
    for (const auto& key : apiKeys) {
        StoreApiKey(providerId, key);
    }
}

std::string ApiKeyVault::GetNextApiKey(const std::string& providerId) {
    auto it = pimpl_->providerKeys.find(providerId);
    if (it != pimpl_->providerKeys.end() && !it->second.empty()) {
        size_t& index = pimpl_->currentIndex[providerId];
        std::string key = it->second[index];
        index = (index + 1) % it->second.size(); // Round-robin
        return key;
    }
    return ""; // No key available
}

bool ApiKeyVault::ValidateApiKey(const std::string& providerId, const std::string& apiKey) const {
    // In a real implementation, this would validate the key with the provider
    auto it = pimpl_->providerKeys.find(providerId);
    if (it != pimpl_->providerKeys.end()) {
        for (const auto& storedKey : it->second) {
            if (storedKey == apiKey) {
                return true;
            }
        }
    }
    return false;
}

} // namespace cs