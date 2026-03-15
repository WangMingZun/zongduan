#pragma once

#include <string>
#include <memory>
#include <vector>
#include <future> // for std::future return types
#include <map>    // some implementation files use maps

namespace cs {

class AgentManager {
public:
    static AgentManager& Instance();

    // Agent management
    int64_t CreateAgent(const std::string& name, const std::string& systemPrompt, const std::string& modelId);
    bool UpdateAgent(int64_t agentId, const std::string& name, const std::string& systemPrompt, const std::string& modelId);
    bool DeleteAgent(int64_t agentId);
    std::vector<int64_t> GetAllAgents() const;

    // Session management
    int64_t CreateSession(int64_t agentId, const std::string& title = "");
    bool DeleteSession(int64_t sessionId);
    std::vector<int64_t> GetAgentSessions(int64_t agentId) const;

    // Chat with agent
    std::future<std::string> ChatWithAgent(int64_t agentId, int64_t sessionId, const std::string& message);
    std::future<std::string> ChatWithSession(int64_t sessionId, const std::string& message);

private:
    AgentManager();
    ~AgentManager();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs