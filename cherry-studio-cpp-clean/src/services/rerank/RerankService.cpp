#include "RerankService.h"
#include "infrastructure/Logger.h"
#include <algorithm>
#include <map>

namespace cs {

class RerankService::Impl {
public:
    std::map<std::string, std::unique_ptr<IRerankProvider>> providers;
    std::string default_provider_id;
};

RerankService::RerankService() : pimpl_(std::make_unique<Impl>()) {}

RerankService::~RerankService() {}

RerankService& RerankService::Instance() {
    static RerankService instance;
    return instance;
}

bool RerankService::RegisterProvider(const std::string& provider_id, std::unique_ptr<IRerankProvider> provider) {
    pimpl_->providers[provider_id] = std::move(provider);
    CS_LOG_INFO("RerankService", "Registered provider: %s", provider_id.c_str());
    return true;
}

bool RerankService::SetDefaultProvider(const std::string& provider_id) {
    auto it = pimpl_->providers.find(provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("RerankService", "Provider not found: %s", provider_id.c_str());
        return false;
    }
    
    pimpl_->default_provider_id = provider_id;
    CS_LOG_INFO("RerankService", "Set default provider: %s", provider_id.c_str());
    return true;
}

RerankResponse RerankService::Rerank(const std::string& model_id, const RerankRequest& request) {
    // Find provider from model_id (format: provider:model)
    std::string provider_id;
    std::string actual_model_id = model_id;
    
    size_t pos = model_id.find(':');
    if (pos != std::string::npos) {
        provider_id = model_id.substr(0, pos);
        actual_model_id = model_id.substr(pos + 1);
    } else {
        // Use default provider
        provider_id = pimpl_->default_provider_id;
    }
    
    auto it = pimpl_->providers.find(provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("RerankService", "Provider not found: %s", provider_id.c_str());
        return RerankResponse{};
    }
    
    // Create modified request with actual model
    RerankRequest modified_request = request;
    modified_request.model_id = actual_model_id;
    modified_request.provider_id = provider_id;
    
    CS_LOG_INFO("RerankService", "Reranking with provider: %s, model: %s", 
               provider_id.c_str(), actual_model_id.c_str());
    
    return it->second->Rerank(modified_request);
}

RerankResponse RerankService::Rerank(const RerankRequest& request) {
    if (pimpl_->default_provider_id.empty()) {
        CS_LOG_ERROR("RerankService", "No default provider set");
        return RerankResponse{};
    }
    
    auto it = pimpl_->providers.find(pimpl_->default_provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("RerankService", "Default provider not found: %s", 
                    pimpl_->default_provider_id.c_str());
        return RerankResponse{};
    }
    
    CS_LOG_INFO("RerankService", "Reranking with default provider: %s", 
               pimpl_->default_provider_id.c_str());
    
    return it->second->Rerank(request);
}

std::vector<std::string> RerankService::ListModels(const std::string& provider_id) {
    auto it = pimpl_->providers.find(provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("RerankService", "Provider not found: %s", provider_id.c_str());
        return {};
    }
    
    return it->second->ListModels();
}

} // namespace cs