#pragma once

#include <string>
#include <memory>

namespace cs {

class McpManager {
public:
    static McpManager& Instance();

    // Server management
    bool AddServer(const std::string& name, const std::string& type, const std::string& command, 
                   const std::vector<std::string>& args = {}, const std::map<std::string, std::string>& env = {});
    bool RemoveServer(const std::string& serverId);
    bool StartServer(const std::string& serverId);
    bool StopServer(const std::string& serverId);
    std::vector<std::string> GetServers() const;

    // Tool management and calling
    std::vector<std::string> GetAvailableTools(const std::string& serverId) const;
    std::future<std::string> CallTool(const std::string& serverId, const std::string& toolName, 
                                     const std::string& parameters);

private:
    McpManager();
    ~McpManager();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs