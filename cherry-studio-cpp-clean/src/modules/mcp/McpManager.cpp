#include "McpManager.h"
#include "infrastructure/Logger.h"
#include "services/http/HttpClient.h"
#include <nlohmann/json.hpp>

namespace cs {

class McpManager::Impl {
public:
    struct ServerInfo {
        std::string name;
        std::string type;
        std::string command;
        std::vector<std::string> args;
        std::map<std::string, std::string> env;
        bool running = false;
    };
    
    std::map<std::string, ServerInfo> servers;
    int nextServerId = 1;
};

McpManager::McpManager() : pimpl_(std::make_unique<Impl>()) {}

McpManager::~McpManager() {}

McpManager& McpManager::Instance() {
    static McpManager instance;
    return instance;
}

bool McpManager::AddServer(const std::string& name, const std::string& type, const std::string& command, 
                          const std::vector<std::string>& args, const std::map<std::string, std::string>& env) {
    std::string serverId = "mcp_" + std::to_string(pimpl_->nextServerId++);
    
    pimpl_->servers[serverId] = {name, type, command, args, env, false};
    
    CS_LOG_INFO("McpManager", "Added server %s: %s", serverId.c_str(), name.c_str());
    return true;
}

bool McpManager::RemoveServer(const std::string& serverId) {
    auto it = pimpl_->servers.find(serverId);
    if (it == pimpl_->servers.end()) {
        return false;
    }
    
    if (it->second.running) {
        StopServer(serverId);  // Stop if running
    }
    
    pimpl_->servers.erase(it);
    CS_LOG_INFO("McpManager", "Removed server %s", serverId.c_str());
    return true;
}

bool McpManager::StartServer(const std::string& serverId) {
    auto it = pimpl_->servers.find(serverId);
    if (it == pimpl_->servers.end()) {
        return false;
    }
    
    // In a real implementation, this would start the MCP server process
    it->second.running = true;
    
    CS_LOG_INFO("McpManager", "Started server %s", serverId.c_str());
    return true;
}

bool McpManager::StopServer(const std::string& serverId) {
    auto it = pimpl_->servers.find(serverId);
    if (it == pimpl_->servers.end()) {
        return false;
    }
    
    // In a real implementation, this would stop the MCP server process
    it->second.running = false;
    
    CS_LOG_INFO("McpManager", "Stopped server %s", serverId.c_str());
    return true;
}

std::vector<std::string> McpManager::GetServers() const {
    std::vector<std::string> serverIds;
    for (const auto& pair : pimpl_->servers) {
        serverIds.push_back(pair.first);
    }
    return serverIds;
}

std::vector<std::string> McpManager::GetAvailableTools(const std::string& serverId) const {
    auto it = pimpl_->servers.find(serverId);
    if (it == pimpl_->servers.end() || !it->second.running) {
        CS_LOG_WARN("McpManager", "Server not found or not running: " + serverId);
        return {};
    }
    
    // TODO: 实际实现需要与 MCP Server 通信获取工具列表
    // 当前返回占位符数据
    CS_LOG_INFO("McpManager", "Getting available tools for server " + serverId);
    return {"tool1", "tool2", "tool3"};
}

std::future<std::string> McpManager::CallTool(const std::string& serverId, const std::string& toolName, 
                                             const std::string& parameters) {
    return std::async(std::launch::async, [this, serverId, toolName, parameters]() -> std::string {
        auto it = pimpl_->servers.find(serverId);
        if (it == pimpl_->servers.end()) {
            CS_LOG_ERROR("McpManager", "Server not found: " + serverId);
            return "{\"error\": \"Server not found\"}";
        }
        
        if (!it->second.running) {
            CS_LOG_ERROR("McpManager", "Server not running: " + serverId);
            return "{\"error\": \"Server not running\"}";
        }
        
        CS_LOG_INFO("McpManager", "Calling tool " + toolName + " on server " + serverId + " with params: " + parameters);
        
        // TODO: 实际实现需要通过 HTTP/gRPC 与 MCP Server 通信
        // 当前使用 HttpClient 模拟调用流程
        try {
            // 这里应该构建实际的 MCP 协议请求
            // 参考 https://modelcontextprotocol.io/docs/concepts/architecture
            
            // 临时实现：直接返回示例结果
            using json = nlohmann::json;
            json result;
            result["tool"] = toolName;
            result["server"] = serverId;
            result["parameters"] = json::parse(parameters);
            result["success"] = true;
            result["data"] = "MCP tool result placeholder";
            
            CS_LOG_INFO("McpManager", "Tool call completed successfully");
            return result.dump();
            
        } catch (const std::exception& ex) {
            CS_LOG_ERROR("McpManager", std::string("Tool call failed: ") + ex.what());
            json error;
            error["error"] = std::string("Tool call failed: ") + ex.what();
            return error.dump();
        }
    });
}

} // namespace cs