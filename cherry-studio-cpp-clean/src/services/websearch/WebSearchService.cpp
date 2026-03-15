#include "WebSearchService.h"
#include "infrastructure/Logger.h"
#include <algorithm>

namespace cs {

class WebSearchService::Impl {
public:
    std::map<std::string, std::unique_ptr<IWebSearchProvider>> providers;
    std::string default_provider_id;
};

WebSearchService::WebSearchService() : pimpl_(std::make_unique<Impl>()) {}

WebSearchService::~WebSearchService() {}

WebSearchService& WebSearchService::Instance() {
    static WebSearchService instance;
    return instance;
}

bool WebSearchService::RegisterProvider(const std::string& provider_id, std::unique_ptr<IWebSearchProvider> provider) {
    pimpl_->providers[provider_id] = std::move(provider);
    CS_LOG_INFO("WebSearchService", "Registered provider: %s", provider_id.c_str());
    return true;
}

bool WebSearchService::SetDefaultProvider(const std::string& provider_id) {
    auto it = pimpl_->providers.find(provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("WebSearchService", "Provider not found: %s", provider_id.c_str());
        return false;
    }
    
    pimpl_->default_provider_id = provider_id;
    CS_LOG_INFO("WebSearchService", "Set default provider: %s", provider_id.c_str());
    return true;
}

WebSearchResponse WebSearchService::Search(const std::string& provider_id, const WebSearchRequest& request) {
    auto it = pimpl_->providers.find(provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("WebSearchService", "Provider not found: %s", provider_id.c_str());
        return WebSearchResponse{};
    }
    
    WebSearchRequest modified_request = request;
    
    CS_LOG_INFO("WebSearchService", "Searching with provider: %s, query: %s", 
               provider_id.c_str(), request.query.c_str());
    
    return it->second->Search(modified_request);
}

WebSearchResponse WebSearchService::Search(const WebSearchRequest& request) {
    if (pimpl_->default_provider_id.empty()) {
        CS_LOG_ERROR("WebSearchService", "No default provider set");
        return WebSearchResponse{};
    }
    
    auto it = pimpl_->providers.find(pimpl_->default_provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("WebSearchService", "Default provider not found: %s", 
                    pimpl_->default_provider_id.c_str());
        return WebSearchResponse{};
    }
    
    CS_LOG_INFO("WebSearchService", "Searching with default provider: %s, query: %s", 
               pimpl_->default_provider_id.c_str(), request.query.c_str());
    
    return it->second->Search(request);
}

std::vector<std::string> WebSearchService::ListProviders() const {
    std::vector<std::string> providerIds;
    for (const auto& pair : pimpl_->providers) {
        providerIds.push_back(pair.first);
    }
    return providerIds;
}

std::vector<std::string> WebSearchService::ListSearchTypes(const std::string& provider_id) {
    auto it = pimpl_->providers.find(provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("WebSearchService", "Provider not found: %s", provider_id.c_str());
        return {};
    }
    
    return it->second->ListSearchTypes();
}

} // namespace cs