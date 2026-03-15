#pragma once

#include <string>
#include <memory>

namespace cs {

class AgentApiServer {
public:
    static AgentApiServer& Instance();

    bool Start(uint16_t port = 23333);
    void Stop();
    bool IsRunning() const;
    void SetCorsEnabled(bool enabled);

private:
    AgentApiServer();
    ~AgentApiServer();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs