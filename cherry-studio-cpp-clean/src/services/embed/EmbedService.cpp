#include "EmbedService.h"
#include "infrastructure/Logger.h"
#include <algorithm>

namespace cs {

class EmbedService::Impl {
public:
    std::map<std::string, std::unique_ptr<IEmbedProvider>> providers;
    std::string default_provider_id;
};

EmbedService::EmbedService() : pimpl_(std::make_unique<Impl>()) {}

EmbedService::~EmbedService() {}

EmbedService& EmbedService::Instance() {
    static EmbedService instance;
    return instance;
}

bool EmbedService::RegisterProvider(const std::string& provider_id, std::unique_ptr<IEmbedProvider> provider) {
    pimpl_->providers[provider_id] = std::move(provider);
    CS_LOG_INFO("EmbedService", "Registered provider: %s", provider_id.c_str());
    return true;
}

bool EmbedService::SetDefaultProvider(const std::string& provider_id) {
    auto it = pimpl_->providers.find(provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("EmbedService", "Provider not found: %s", provider_id.c_str());
        return false;
    }
    
    pimpl_->default_provider_id = provider_id;
    CS_LOG_INFO("EmbedService", "Set default provider: %s", provider_id.c_str());
    return true;
}

EmbedResponse EmbedService::Embed(const std::string& model_id, const EmbedRequest& request) {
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
        CS_LOG_ERROR("EmbedService", "Provider not found: %s", provider_id.c_str());
        return EmbedResponse{};
    }
    
    // Create modified request with actual model
    EmbedRequest modified_request = request;
    modified_request.model_id = actual_model_id;
    modified_request.provider_id = provider_id;
    
    CS_LOG_INFO("EmbedService", "Embedding with provider: %s, model: %s", 
               provider_id.c_str(), actual_model_id.c_str());
    
    return it->second->Embed(modified_request);
}

EmbedResponse EmbedService::Embed(const EmbedRequest& request) {
    if (pimpl_->default_provider_id.empty()) {
        CS_LOG_ERROR("EmbedService", "No default provider set");
        return EmbedResponse{};
    }
    
    auto it = pimpl_->providers.find(pimpl_->default_provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("EmbedService", "Default provider not found: %s", 
                    pimpl_->default_provider_id.c_str());
        return EmbedResponse{};
    }
    
    CS_LOG_INFO("EmbedService", "Embedding with default provider: %s", 
               pimpl_->default_provider_id.c_str());
    
    return it->second->Embed(request);
}

int EmbedService::GetEmbeddingDimension(const std::string& model_id) {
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
        CS_LOG_ERROR("EmbedService", "Provider not found: %s", provider_id.c_str());
        return 0;
    }
    
    return it->second->GetEmbeddingDimension(actual_model_id);
}

std::vector<std::string> EmbedService::ListModels(const std::string& provider_id) {
    auto it = pimpl_->providers.find(provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("EmbedService", "Provider not found: %s", provider_id.c_str());
        return {};
    }
    
    return it->second->ListModels();
}

} // namespace cs