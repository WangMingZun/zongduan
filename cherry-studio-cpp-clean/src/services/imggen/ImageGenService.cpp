#include "ImageGenService.h"
#include "infrastructure/Logger.h"
#include <algorithm>

namespace cs {

class ImageGenService::Impl {
public:
    std::map<std::string, std::unique_ptr<IImageGenProvider>> providers;
    std::string default_provider_id;
};

ImageGenService::ImageGenService() : pimpl_(std::make_unique<Impl>()) {}

ImageGenService::~ImageGenService() {}

ImageGenService& ImageGenService::Instance() {
    static ImageGenService instance;
    return instance;
}

bool ImageGenService::RegisterProvider(const std::string& provider_id, std::unique_ptr<IImageGenProvider> provider) {
    pimpl_->providers[provider_id] = std::move(provider);
    CS_LOG_INFO("ImageGenService", "Registered provider: %s", provider_id.c_str());
    return true;
}

bool ImageGenService::SetDefaultProvider(const std::string& provider_id) {
    auto it = pimpl_->providers.find(provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("ImageGenService", "Provider not found: %s", provider_id.c_str());
        return false;
    }
    
    pimpl_->default_provider_id = provider_id;
    CS_LOG_INFO("ImageGenService", "Set default provider: %s", provider_id.c_str());
    return true;
}

ImageGenResponse ImageGenService::GenerateImage(const std::string& model_id, const ImageGenRequest& request) {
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
        CS_LOG_ERROR("ImageGenService", "Provider not found: %s", provider_id.c_str());
        return ImageGenResponse{};
    }
    
    // Create modified request with actual model
    ImageGenRequest modified_request = request;
    modified_request.model_id = actual_model_id;
    modified_request.provider_id = provider_id;
    
    CS_LOG_INFO("ImageGenService", "Generating image with provider: %s, model: %s", 
               provider_id.c_str(), actual_model_id.c_str());
    
    return it->second->Generate(modified_request);
}

ImageGenResponse ImageGenService::GenerateImage(const ImageGenRequest& request) {
    if (pimpl_->default_provider_id.empty()) {
        CS_LOG_ERROR("ImageGenService", "No default provider set");
        return ImageGenResponse{};
    }
    
    auto it = pimpl_->providers.find(pimpl_->default_provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("ImageGenService", "Default provider not found: %s", 
                    pimpl_->default_provider_id.c_str());
        return ImageGenResponse{};
    }
    
    CS_LOG_INFO("ImageGenService", "Generating image with default provider: %s", 
               pimpl_->default_provider_id.c_str());
    
    return it->second->Generate(request);
}

std::vector<std::string> ImageGenService::ListModels(const std::string& provider_id) {
    auto it = pimpl_->providers.find(provider_id);
    if (it == pimpl_->providers.end()) {
        CS_LOG_ERROR("ImageGenService", "Provider not found: %s", provider_id.c_str());
        return {};
    }
    
    return it->second->ListModels();
}

} // namespace cs