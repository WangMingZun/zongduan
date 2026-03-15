#pragma once

#include <string>
#include <memory>

namespace cs {

class ProviderRegistry {
public:
    static ProviderRegistry& Instance();

    void RegisterProvider(const std::string& providerId, std::unique_ptr<ILLMProvider> provider);
    ILLMProvider* GetProvider(const std::string& providerId) const;
    std::vector<std::string> GetRegisteredProviders() const;

private:
    ProviderRegistry();
    ~ProviderRegistry();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs