#pragma once

#include <string>
#include <vector>
#include <memory>
#include <nlohmann/json.hpp>

namespace cs {

struct ImageGenRequest {
    std::string model_id;
    std::string provider_id;
    std::string prompt;
    std::string negative_prompt;
    int width = 1024;
    int height = 1024;
    int num_images = 1;
    int steps = 20;
    double cfg_scale = 7.0;
    std::string style = "default";
    std::string quality = "standard";
    nlohmann::json custom_params = nlohmann::json::object();
};

struct ImageGenResponse {
    std::vector<std::string> image_urls;  // Local file paths or URLs
    std::string model_used;
    int width = 0;
    int height = 0;
    int num_images = 0;
    nlohmann::json extra_info;  // Additional provider-specific info
};

class IImageGenProvider {
public:
    virtual ~IImageGenProvider() = default;
    
    virtual bool Authenticate(const std::string& api_key) = 0;
    virtual ImageGenResponse Generate(const ImageGenRequest& request) = 0;
    virtual std::vector<std::string> ListModels() = 0;
};

} // namespace cs