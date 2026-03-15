#include "DeepLinkHandler.h"
#include "infrastructure/Logger.h"

namespace cs {

class DeepLinkHandler::Impl {
public:
    std::function<void(const std::string& action, const std::map<std::string, std::string>& params)> callback;
};

DeepLinkHandler::DeepLinkHandler() : pimpl_(std::make_unique<Impl>()) {}

DeepLinkHandler::~DeepLinkHandler() {}

DeepLinkHandler& DeepLinkHandler::Instance() {
    static DeepLinkHandler instance;
    return instance;
}

bool DeepLinkHandler::RegisterProtocol(const std::string& protocol) {
    CS_LOG_INFO("DeepLinkHandler", "Registering protocol: %s", protocol.c_str());
    // In a real implementation, this would register the URI scheme with Windows
    return true; // Placeholder
}

bool DeepLinkHandler::HandleUri(const std::wstring& uri) {
    CS_LOG_INFO("DeepLinkHandler", "Handling URI: %ls", uri.c_str());
    // In a real implementation, this would parse the URI and call the appropriate handler
    if (pimpl_->callback) {
        // Parse the URI and extract action and parameters
        std::string action = "default";
        std::map<std::string, std::string> params;
        
        // Simple parsing example - in reality this would be more robust
        pimpl_->callback(action, params);
    }
    return true;
}

void DeepLinkHandler::SetCallback(std::function<void(const std::string& action, const std::map<std::string, std::string>& params)> callback) {
    pimpl_->callback = std::move(callback);
}

} // namespace cs