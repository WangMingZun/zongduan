#pragma once

#include <string>
#include <memory>
#include <vector>

namespace cs {

class ApiKeyVault {
public:
    static ApiKeyVault& Instance();

    void StoreApiKey(const std::string& providerId, const std::string& apiKey);
    void StoreMultipleApiKeys(const std::string& providerId, const std::vector<std::string>& apiKeys);
    std::string GetNextApiKey(const std::string& providerId);  // Round-robin selection
    bool ValidateApiKey(const std::string& providerId, const std::string& apiKey) const;

private:
    ApiKeyVault();
    ~ApiKeyVault();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs