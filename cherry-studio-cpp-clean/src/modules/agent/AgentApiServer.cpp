#include "AgentApiServer.h"
#include "infrastructure/Logger.h"

namespace cs {

class AgentApiServer::Impl {
public:
    bool running = false;
    uint16_t port = 23333;
    bool corsEnabled = false;
};

AgentApiServer::AgentApiServer() : pimpl_(std::make_unique<Impl>()) {}

AgentApiServer::~AgentApiServer() {
    if (pimpl_->running) {
        Stop();
    }
}

AgentApiServer& AgentApiServer::Instance() {
    static AgentApiServer instance;
    return instance;
}

bool AgentApiServer::Start(uint16_t port) {
    pimpl_->port = port;
    pimpl_->running = true;
    
    CS_LOG_INFO("AgentApiServer", "Starting API server on port %d", port);
    // In a real implementation, this would start the HTTP server
    
    return true;
}

void AgentApiServer::Stop() {
    pimpl_->running = false;
    CS_LOG_INFO("AgentApiServer", "Stopping API server");
    // In a real implementation, this would stop the HTTP server
}

bool AgentApiServer::IsRunning() const {
    return pimpl_->running;
}

void AgentApiServer::SetCorsEnabled(bool enabled) {
    pimpl_->corsEnabled = enabled;
    CS_LOG_INFO("AgentApiServer", "CORS %s", enabled ? "enabled" : "disabled");
}

} // namespace cs