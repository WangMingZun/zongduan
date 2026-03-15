#include "ModelManager.h"
#include "infrastructure/Logger.h"
#include "services/llm/LLMService.h"
#include "nlohmann/json.hpp"
#include <fstream>

using json = nlohmann::json;

namespace cs {

class ModelManager::Impl {
public:
    std::vector<ModelInfo> models;

    void LoadModelsFromResources() {
        // 尝试从资源文件加载模型信息
        try {
            std::ifstream file("resources/models.json");
            if (file.is_open()) {
                json j;
                file >> j;
                file.close();

                if (j.contains("providers") && j["providers"].is_array()) {
                    for (const auto& provider : j["providers"]) {
                        std::string provider_id = provider.value("id", "");
                        if (provider.contains("models") && provider["models"].is_array()) {
                            for (const auto& model : provider["models"]) {
                                ModelInfo info;
                                info.id = model.value("id", "");
                                info.provider_id = provider_id;
                                info.display_name = model.value("display", "");
                                info.supports_vision = model.value("vision", false);
                                info.supports_functions = model.value("function_call", false);
                                info.max_context = model.value("max_ctx", 4096);
                                info.description = model.value("description", "");
                                models.push_back(info);
                            }
                        }
                    }
                }
            }
        } catch (const std::exception& ex) {
            CS_LOG_ERROR("ModelManager", std::string("Failed to load models from resources: ") + ex.what());
        }
    }

    std::vector<ModelInfo> GetModelsByProvider(const std::string& provider_id) {
        std::vector<ModelInfo> result;
        for (const auto& model : models) {
            if (model.provider_id == provider_id) {
                result.push_back(model);
            }
        }
        return result;
    }
};

ModelManager::ModelManager() : pimpl_(std::make_unique<Impl>()) {}

ModelManager::~ModelManager() {}

ModelManager& ModelManager::Instance() {
    static ModelManager instance;
    return instance;
}

std::vector<ModelInfo> ModelManager::GetModels() {
    return pimpl_->models;
}

ModelInfo ModelManager::GetModel(const std::string& model_id) {
    for (const auto& model : pimpl_->models) {
        if (model.id == model_id) {
            return model;
        }
    }
    return ModelInfo{};
}

std::vector<ModelInfo> ModelManager::GetModelsByProvider(const std::string& provider_id) {
    return pimpl_->GetModelsByProvider(provider_id);
}

bool ModelManager::TestModel(const std::string& model_id) {
    // 使用LLM服务测试模型
    LLMRequest request;
    request.model_id = model_id;
    request.messages.push_back({"system", "You are a helpful assistant. Respond with only 'OK'.", std::nullopt});
    request.messages.push_back({"user", "Test", std::nullopt});
    request.max_tokens = 10;
    request.temperature = 0.0;

    LLMResponse response = LLMService::Instance().Call(request);
    return !response.content.empty();
}

void ModelManager::LoadModelsFromResources() {
    pimpl_->LoadModelsFromResources();
}

void ModelManager::RefreshModelsFromProvider(const std::string& provider_id) {
    // 从提供商获取模型列表并更新
    auto models = LLMService::Instance().ListModels(provider_id);
    CS_LOG_INFO("ModelManager", "Refreshed " + std::to_string(models.size()) + " models from provider: " + provider_id);
}

} // namespace cs