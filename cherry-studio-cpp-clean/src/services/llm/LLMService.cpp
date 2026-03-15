#include "LLMService.h"
#include "infrastructure/Logger.h"
#include <sstream>

namespace cs {

class LLMService::Impl {
public:
    std::map<std::string, std::unique_ptr<ILLMProvider>> providers_;
    std::string default_provider_id_;
};

LLMService::LLMService() : pimpl_(std::make_unique<Impl>()) {}

LLMService::~LLMService() {}

LLMService& LLMService::Instance() {
    static LLMService instance;
    return instance;
}

bool LLMService::RegisterProvider(const std::string& provider_id, std::unique_ptr<ILLMProvider> provider) {
    pimpl_->providers_[provider_id] = std::move(provider);
    CS_LOG_INFO("LLMService", "Provider registered: " + provider_id);
    return true;
}

bool LLMService::SetDefaultProvider(const std::string& provider_id) {
    if (pimpl_->providers_.find(provider_id) != pimpl_->providers_.end()) {
        pimpl_->default_provider_id_ = provider_id;
        return true;
    }
    return false;
}

LLMResponse LLMService::Call(const std::string& model_id, const LLMRequest& request) {
    std::string provider_id;
    std::string actual_model = model_id;
    auto pos = model_id.find(':');
    if (pos != std::string::npos) {
        provider_id = model_id.substr(0, pos);
        actual_model = model_id.substr(pos + 1);
    } else {
        provider_id = pimpl_->default_provider_id_;
    }

    if (provider_id.empty()) {
        CS_LOG_ERROR("LLMService", "No provider specified and no default provider set");
        return LLMResponse{};
    }

    auto it = pimpl_->providers_.find(provider_id);
    if (it == pimpl_->providers_.end()) {
        CS_LOG_ERROR("LLMService", "Provider not found: " + provider_id);
        return LLMResponse{};
    }

    LLMRequest req = request;
    req.model_id = actual_model;
    req.provider_id = provider_id;
    try {
        return it->second->Call(req);
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("LLMService", std::string("Provider call failed: ") + ex.what());
        return LLMResponse{};
    }
}

LLMResponse LLMService::Call(const LLMRequest& request) {
    if (pimpl_->default_provider_id_.empty()) {
        CS_LOG_ERROR("LLMService", "Default provider not set");
        return LLMResponse{};
    }

    auto it = pimpl_->providers_.find(pimpl_->default_provider_id_);
    if (it == pimpl_->providers_.end()) {
        CS_LOG_ERROR("LLMService", "Default provider not found: " + pimpl_->default_provider_id_);
        return LLMResponse{};
    }

    LLMRequest req = request;
    req.provider_id = pimpl_->default_provider_id_;
    try {
        return it->second->Call(req);
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("LLMService", std::string("Default provider call failed: ") + ex.what());
        return LLMResponse{};
    }
}

void LLMService::CallStream(const std::string& model_id, const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) {
    std::string provider_id;
    std::string actual_model = model_id;
    auto pos = model_id.find(':');
    if (pos != std::string::npos) {
        provider_id = model_id.substr(0, pos);
        actual_model = model_id.substr(pos + 1);
    } else {
        provider_id = pimpl_->default_provider_id_;
    }

    if (provider_id.empty()) {
        CS_LOG_ERROR("LLMService", "No provider specified and no default provider set");
        return;
    }

    auto it = pimpl_->providers_.find(provider_id);
    if (it == pimpl_->providers_.end()) {
        CS_LOG_ERROR("LLMService", "Provider not found: " + provider_id);
        return;
    }

    LLMRequest req = request;
    req.model_id = actual_model;
    req.provider_id = provider_id;
    try {
        it->second->CallStream(req, on_chunk);
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("LLMService", std::string("Provider stream call failed: ") + ex.what());
    }
}

void LLMService::CallStream(const LLMRequest& request, std::function<void(const LLMStreamChunk&)> on_chunk) {
    if (pimpl_->default_provider_id_.empty()) {
        CS_LOG_ERROR("LLMService", "Default provider not set");
        return;
    }

    auto it = pimpl_->providers_.find(pimpl_->default_provider_id_);
    if (it == pimpl_->providers_.end()) {
        CS_LOG_ERROR("LLMService", "Default provider not found: " + pimpl_->default_provider_id_);
        return;
    }

    LLMRequest req = request;
    req.provider_id = pimpl_->default_provider_id_;
    try {
        it->second->CallStream(req, on_chunk);
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("LLMService", std::string("Default provider stream call failed: ") + ex.what());
    }
}

std::vector<std::string> LLMService::ListModels(const std::string& provider_id) {
    auto it = pimpl_->providers_.find(provider_id);
    if (it == pimpl_->providers_.end()) {
        CS_LOG_WARN("LLMService", "ListModels: provider not found: " + provider_id);
        return {};
    }
    try {
        return it->second->ListModels();
    } catch (const std::exception& ex) {
        CS_LOG_ERROR("LLMService", std::string("ListModels failed: ") + ex.what());
        return {};
    }
}

bool LLMService::TestConnection(const std::string& provider_id) {
    auto it = pimpl_->providers_.find(provider_id);
    if (it == pimpl_->providers_.end()) {
        CS_LOG_WARN("LLMService", "TestConnection: provider not found: " + provider_id);
        return false;
    }
    try {
        auto models = it->second->ListModels();
        return !models.empty();
    } catch (...) {
        return false;
    }
}

} // namespace cs
