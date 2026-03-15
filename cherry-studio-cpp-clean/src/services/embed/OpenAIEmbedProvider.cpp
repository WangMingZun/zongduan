#include "OpenAIEmbedProvider.h"
#include "infrastructure/Logger.h"
#include "services/http/HttpClient.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace cs {

OpenAIEmbedProvider::OpenAIEmbedProvider() : api_base_("https://api.openai.com/v1") {}

bool OpenAIEmbedProvider::Authenticate(const std::string& api_key) {
    api_key_ = api_key;
    CS_LOG_INFO("OpenAIEmbedProvider", "OpenAI Embed provider authenticated");
    return true;
}

EmbedResponse OpenAIEmbedProvider::Embed(const EmbedRequest& request) {
    try {
        HttpClient& http = HttpClient::Instance();
        http.SetHeader("Authorization", "Bearer " + api_key_);
        http.SetHeader("Content-Type", "application/json");
        http.SetHeader("User-Agent", "CherryStudioEmbed/1.0");

        json j;
        j["model"] = request.model_id.empty() ? "text-embedding-3-small" : request.model_id;
        j["input"] = request.texts;
        
        // Add encoding format (some models support base64)
        j["encoding_format"] = "float";

        // Add dimensions if supported by model (for specific models)
        if (request.model_id.find("text-embedding-3") != std::string::npos) {
            // text-embedding-3 models support dimensions parameter
            // We could add it from custom_params if needed
        }

        auto resp = http.PostJson(api_base_ + "/embeddings", j.dump());
        if (resp.status_code != 200) {
            CS_LOG_ERROR("OpenAIEmbedProvider", "HTTP error: " + std::to_string(resp.status_code) + ", body: " + resp.body);
            return EmbedResponse{};
        }

        json rj = json::parse(resp.body);
        
        EmbedResponse result;
        if (rj.contains("data") && rj["data"].is_array()) {
            for (const auto& item : rj["data"]) {
                if (item.contains("embedding") && item["embedding"].is_array()) {
                    std::vector<float> embedding;
                    for (const auto& val : item["embedding"]) {
                        embedding.push_back(val.get<float>());
                    }
                    result.embeddings.push_back(embedding);
                }
            }
        }
        
        if (rj.contains("model")) {
            result.model_used = rj["model"].get<std::string>();
        }
        
        if (!result.embeddings.empty() && !result.embeddings[0].empty()) {
            result.embedding_dimension = static_cast<int>(result.embeddings[0].size());
        }
        
        if (rj.contains("usage") && rj["usage"].contains("total_tokens")) {
            result.total_tokens = rj["usage"]["total_tokens"].get<int>();
        }
        
        return result;
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("OpenAIEmbedProvider", std::string("Exception: ") + ex.what());
        return EmbedResponse{};
    }
}

std::vector<std::string> OpenAIEmbedProvider::ListModels() {
    return {"text-embedding-3-small", "text-embedding-3-large", "text-embedding-ada-002"};
}

int OpenAIEmbedProvider::GetEmbeddingDimension(const std::string& model_id) {
    if (model_id == "text-embedding-3-small") {
        return 1536;  // Can be reduced via dimensions parameter, but default is 1536
    } else if (model_id == "text-embedding-3-large") {
        return 3072;  // Can be reduced via dimensions parameter, but default is 3072
    } else if (model_id == "text-embedding-ada-002") {
        return 1536;
    }
    return 0; // Unknown model
}

} // namespace cs