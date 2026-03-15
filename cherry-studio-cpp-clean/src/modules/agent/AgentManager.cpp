#include "AgentManager.h"
#include "infrastructure/Logger.h"
#include "services/llm/LLMService.h"

#include <map>
#include <algorithm>
#include <future>

namespace cs {

class AgentManager::Impl {
public:
    std::map<int64_t, std::string> agentNames;
    std::map<int64_t, std::string> agentSystemPrompts;
    std::map<int64_t, std::string> agentModelIds;
    std::map<int64_t, std::vector<int64_t>> agentSessions;  // agentId -> list of sessionIds
    int64_t nextAgentId = 1;
    int64_t nextSessionId = 1;
};

AgentManager::AgentManager() : pimpl_(std::make_unique<Impl>()) {}

AgentManager::~AgentManager() {}

AgentManager& AgentManager::Instance() {
    static AgentManager instance;
    return instance;
}

int64_t AgentManager::CreateAgent(const std::string& name, const std::string& systemPrompt, const std::string& modelId) {
    int64_t agentId = pimpl_->nextAgentId++;
    pimpl_->agentNames[agentId] = name;
    pimpl_->agentSystemPrompts[agentId] = systemPrompt;
    pimpl_->agentModelIds[agentId] = modelId;
    
    CS_LOG_INFO("AgentManager", "Created agent %lld: %s", agentId, name.c_str());
    return agentId;
}

bool AgentManager::UpdateAgent(int64_t agentId, const std::string& name, const std::string& systemPrompt, const std::string& modelId) {
    if (pimpl_->agentNames.find(agentId) == pimpl_->agentNames.end()) {
        return false;
    }
    
    if (!name.empty()) pimpl_->agentNames[agentId] = name;
    if (!systemPrompt.empty()) pimpl_->agentSystemPrompts[agentId] = systemPrompt;
    if (!modelId.empty()) pimpl_->agentModelIds[agentId] = modelId;
    
    CS_LOG_INFO("AgentManager", "Updated agent %lld", agentId);
    return true;
}

bool AgentManager::DeleteAgent(int64_t agentId) {
    if (pimpl_->agentNames.find(agentId) == pimpl_->agentNames.end()) {
        return false;
    }
    
    // Delete all sessions associated with this agent
    for (int64_t sessionId : pimpl_->agentSessions[agentId]) {
        // In a real implementation, we would delete the session data
    }
    
    pimpl_->agentNames.erase(agentId);
    pimpl_->agentSystemPrompts.erase(agentId);
    pimpl_->agentModelIds.erase(agentId);
    pimpl_->agentSessions.erase(agentId);
    
    CS_LOG_INFO("AgentManager", "Deleted agent %lld", agentId);
    return true;
}

std::vector<int64_t> AgentManager::GetAllAgents() const {
    std::vector<int64_t> agents;
    for (const auto& pair : pimpl_->agentNames) {
        agents.push_back(pair.first);
    }
    return agents;
}

int64_t AgentManager::CreateSession(int64_t agentId, const std::string& title) {
    if (pimpl_->agentNames.find(agentId) == pimpl_->agentNames.end()) {
        return -1; // Agent doesn't exist
    }
    
    int64_t sessionId = pimpl_->nextSessionId++;
    pimpl_->agentSessions[agentId].push_back(sessionId);
    
    CS_LOG_INFO("AgentManager", "Created session %lld for agent %lld", sessionId, agentId);
    return sessionId;
}

bool AgentManager::DeleteSession(int64_t sessionId) {
    // Find which agent this session belongs to
    for (auto& pair : pimpl_->agentSessions) {
        auto& sessions = pair.second;
        auto it = std::find(sessions.begin(), sessions.end(), sessionId);
        if (it != sessions.end()) {
            sessions.erase(it);
            CS_LOG_INFO("AgentManager", "Deleted session %lld", sessionId);
            return true;
        }
    }
    return false;
}

std::vector<int64_t> AgentManager::GetAgentSessions(int64_t agentId) const {
    auto it = pimpl_->agentSessions.find(agentId);
    if (it != pimpl_->agentSessions.end()) {
        return it->second;
    }
    return {};
}

std::future<std::string> AgentManager::ChatWithAgent(int64_t agentId, int64_t sessionId, const std::string& message) {
    return std::async(std::launch::async, [this, agentId, sessionId, message]() -> std::string {
        CS_LOG_INFO("AgentManager", "Chatting with agent %lld, session %lld: %s", 
                   agentId, sessionId, message.c_str());
        
        // 获取 Agent 信息
        auto nameIt = pimpl_->agentNames.find(agentId);
        auto promptIt = pimpl_->agentSystemPrompts.find(agentId);
        auto modelIt = pimpl_->agentModelIds.find(agentId);
        
        if (nameIt == pimpl_->agentNames.end() || 
            promptIt == pimpl_->agentSystemPrompts.end() || 
            modelIt == pimpl_->agentModelIds.end()) {
            CS_LOG_ERROR("AgentManager", "Agent not found: " + std::to_string(agentId));
            return "Error: Agent not found";
        }
        
        // 构建 LLM 请求
        cs::LLMRequest request;
        request.model_id = modelIt->second;
        request.provider_id = ""; // 使用默认 provider
        
        // 添加系统提示词
        request.messages.push_back({"system", promptIt->second, std::nullopt, std::nullopt, std::nullopt});
        
        // 添加用户消息
        request.messages.push_back({"user", message, std::nullopt, std::nullopt, std::nullopt});
        
        request.temperature = 0.7;
        request.max_tokens = 4096;
        request.stream = false;
        
        // 调用 LLMService
        try {
            cs::LLMResponse response = cs::LLMService::Instance().Call(request);
            if (!response.content.empty()) {
                CS_LOG_INFO("AgentManager", "Got response from agent %lld", agentId);
                return response.content;
            } else {
                CS_LOG_ERROR("AgentManager", "Empty response from agent %lld", agentId);
                return "Error: Empty response";
            }
        } catch (const std::exception& ex) {
            CS_LOG_ERROR("AgentManager", std::string("LLM call failed: ") + ex.what());
            return "Error: LLM call failed - " + std::string(ex.what());
        }
    });
}

std::future<std::string> AgentManager::ChatWithSession(int64_t sessionId, const std::string& message) {
    return std::async(std::launch::async, [this, sessionId, message]() -> std::string {
        CS_LOG_INFO("AgentManager", "Chatting with session %lld: %s", sessionId, message.c_str());
        
        // 找到 sessionId 对应的 agentId
        int64_t agentId = -1;
        for (const auto& [aid, sessions] : pimpl_->agentSessions) {
            if (std::find(sessions.begin(), sessions.end(), sessionId) != sessions.end()) {
                agentId = aid;
                break;
            }
        }
        
        if (agentId == -1) {
            CS_LOG_ERROR("AgentManager", "Session not found: " + std::to_string(sessionId));
            return "Error: Session not found";
        }
        
        // 调用 ChatWithAgent
        return ChatWithAgent(agentId, sessionId, message).get();
    });
}

} // namespace cs