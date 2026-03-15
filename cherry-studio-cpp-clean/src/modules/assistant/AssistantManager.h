#pragma once

#include <string>
#include <memory>
#include <vector>

namespace cs {

struct Assistant {
    int64_t id;
    std::string name;
    std::string icon_url;
    std::string system_prompt;
    std::string model_id;
    std::string category;
    bool is_builtin;
};

class AssistantManager {
public:
    static AssistantManager& Instance();

    int64_t CreateAssistant(const Assistant& assistant);
    bool DeleteAssistant(int64_t assistant_id);
    std::vector<Assistant> GetAssistants();
    Assistant GetAssistant(int64_t assistant_id);
    bool UpdateAssistant(const Assistant& assistant);
    
    bool ImportAssistants(const std::string& json_file);
    bool ExportAssistants(const std::string& output_file);
    
    ~AssistantManager();

private:
    AssistantManager();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
