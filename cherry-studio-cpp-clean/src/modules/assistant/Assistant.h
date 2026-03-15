#pragma once

#include <string>
#include <memory>
#include <vector>

namespace cs {

class Assistant {
public:
    int64_t id = 0;
    std::string name;
    std::string description;
    std::string system_prompt;
    std::string model_id;
    std::string icon_path;
    std::string category_id;
    std::string parameters_json;  // JSON string for model parameters
    std::string mcp_server_ids_json;  // JSON array of MCP server IDs
    std::string tool_permissions_json;  // JSON for tool permissions
    bool is_builtin = false;
    int sort_order = 0;
    int64_t created_at = 0;
};

class AssistantManager {
public:
    static AssistantManager& Instance();

    int64_t CreateAssistant(const Assistant& assistant);
    bool UpdateAssistant(int64_t id, const Assistant& assistant);
    bool DeleteAssistant(int64_t id);
    Assistant GetAssistant(int64_t id) const;
    std::vector<Assistant> GetAllAssistants() const;
    std::vector<Assistant> GetAssistantsByCategory(const std::string& category) const;

    // Additional methods that might be needed
    int64_t DuplicateAssistant(int64_t id);
    void ImportAssistants(const std::string& jsonPath);
    void ExportAssistants(const std::string& jsonPath, const std::vector<int64_t>& ids);
    void OptimizePrompt(int64_t assistantId);

private:
    AssistantManager();
    ~AssistantManager();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs