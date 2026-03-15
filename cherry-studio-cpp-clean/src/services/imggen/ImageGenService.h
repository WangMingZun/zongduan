#pragma once

#include "IImageGenProvider.h"
#include <string>
#include <memory>

namespace cs {

class ImageGenService {
public:
    static ImageGenService& Instance();

    bool RegisterProvider(const std::string& provider_id, std::unique_ptr<IImageGenProvider> provider);
    bool SetDefaultProvider(const std::string& provider_id);
    
    ImageGenResponse GenerateImage(const std::string& model_id, const ImageGenRequest& request);
    ImageGenResponse GenerateImage(const ImageGenRequest& request);  // Uses default provider
    
    std::vector<std::string> ListModels(const std::string& provider_id);

    ~ImageGenService();

private:
    ImageGenService();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs