#pragma once

#include <string>
#include <vector>
#include <memory>

namespace cs {

struct ModelInfo {
    std::string id;
    std::string provider_id;
    std::string display_name;
    bool supports_vision = false;
    bool supports_functions = false;
    int max_context = 4096;
    std::string description;
};

class ModelManager {
public:
    static ModelManager& Instance();

    std::vector<ModelInfo> GetModels();
    ModelInfo GetModel(const std::string& model_id);
    std::vector<ModelInfo> GetModelsByProvider(const std::string& provider_id);
    bool TestModel(const std::string& model_id);
    
    void LoadModelsFromResources();
    void RefreshModelsFromProvider(const std::string& provider_id);

    ~ModelManager();

private:
    ModelManager();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs