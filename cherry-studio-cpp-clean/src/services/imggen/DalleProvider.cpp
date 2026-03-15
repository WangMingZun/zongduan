#include "DalleProvider.h"
#include "infrastructure/Logger.h"
#include "services/http/HttpClient.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace cs {

DalleProvider::DalleProvider() : api_base_("https://api.openai.com/v1") {}

bool DalleProvider::Authenticate(const std::string& api_key) {
    api_key_ = api_key;
    CS_LOG_INFO("DalleProvider", "DALL-E provider authenticated");
    return true;
}

ImageGenResponse DalleProvider::Generate(const ImageGenRequest& request) {
    try {
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("Authorization", "Bearer " + api_key_);
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("User-Agent", "CherryStudioDalle/1.0");

        json j;
        j["model"] = request.model_id.empty() ? "dall-e-3" : request.model_id;
        j["prompt"] = request.prompt;
        j["n"] = std::min(request.num_images, 1); // DALL-E 3 only supports 1 image at a time
        j["size"] = std::to_string(request.width) + "x" + std::to_string(request.height);
        
        // Handle different DALL-E models
        if (request.model_id == "dall-e-2") {
            // DALL-E 2 supports 256x256, 512x512, 1024x1024
            if (request.width == 256 && request.height == 256) {
                j["size"] = "256x256";
            } else if (request.width == 512 && request.height == 512) {
                j["size"] = "512x512";
            } else {
                j["size"] = "1024x1024";  // Default for DALL-E 2
            }
        } else {
            // DALL-E 3 supports 1024x1024, 1024x1792, 1792x1024
            if (request.width == 1024 && request.height == 1024) {
                j["size"] = "1024x1024";
            } else if (request.width == 1024 && request.height == 1792) {
                j["size"] = "1024x1792";
            } else if (request.width == 1792 && request.height == 1024) {
                j["size"] = "1792x1024";
            } else {
                j["size"] = "1024x1024";  // Default for DALL-E 3
            }
        }

        // Add quality parameter if supported by model
        if (request.model_id == "dall-e-3" && !request.quality.empty()) {
            j["quality"] = request.quality;
        }
        
        // Add style parameter if supported by model
        if (request.model_id == "dall-e-3" && !request.style.empty()) {
            j["style"] = request.style;
        }

        auto resp = http.PostJson(api_base_ + "/images/generations", j.dump());
        if (resp.status_code != 200) {
            CS_LOG_ERROR("DalleProvider", "HTTP error: " + std::to_string(resp.status_code) + ", body: " + resp.body);
            return ImageGenResponse{};
        }

        json rj = json::parse(resp.body);
        
        ImageGenResponse result;
        if (rj.contains("data") && rj["data"].is_array()) {
            for (const auto& item : rj["data"]) {
                if (item.contains("url")) {
                    result.image_urls.push_back(item["url"].get<std::string>());
                }
            }
        }
        
        result.model_used = request.model_id;
        result.width = request.width;
        result.height = request.height;
        result.num_images = static_cast<int>(result.image_urls.size());
        
        return result;
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("DalleProvider", std::string("Exception: ") + ex.what());
        return ImageGenResponse{};
    }
}

std::vector<std::string> DalleProvider::ListModels() {
    return {"dall-e-3", "dall-e-2"};
}

} // namespace cs