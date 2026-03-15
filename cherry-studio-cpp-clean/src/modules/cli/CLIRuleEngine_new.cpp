#include "CLIRuleEngine.h"
#include "infrastructure/Logger.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <random>

namespace cs {

// ==================== 辅助结构方法实现 ====================

nlohmann::json UserRequirement::ToJson() const {
    nlohmann::json j;
    j["id"] = id;
    j["content"] = content;
    j["source_context"] = source_context;
    j["created_at"] = std::chrono::duration_cast<std::chrono::seconds>(created_at.time_since_epoch()).count();
    j["updated_at"] = std::chrono::duration_cast<std::chrono::seconds>(updated_at.time_since_epoch()).count();
    j["is_active"] = is_active;
    j["priority"] = priority;
    return j;
}

UserRequirement UserRequirement::FromJson(const nlohmann::json& j) {
    UserRequirement req;
    req.id = j.value("id", "");
    req.content = j.value("content", "");
    req.source_context = j.value("source_context", "");
    
    int64_t created_seconds = j.value("created_at", 0);
    req.created_at = std::chrono::system_clock::time_point(std::chrono::seconds(created_seconds));
    
    int64_t updated_seconds = j.value("updated_at", 0);
    req.updated_at = std::chrono::system_clock::time_point(std::chrono::seconds(updated_seconds));
    
    req.is_active = j.value("is_active", true);
    req.priority = j.value("priority", 5);
    return req;
}

nlohmann::json UserInstruction::ToJson() const {
    nlohmann::json j;
    j["id"] = id;
    j["content"] = content;
    j["requirement_id"] = requirement_id;
    j["constraints"] = constraints;
    j["created_at"] = std::chrono::duration_cast<std::chrono::seconds>(created_at.time_since_epoch()).count();
    j["is_mandatory"] = is_mandatory;
    return j;
}

UserInstruction UserInstruction::FromJson(const nlohmann::json& j) {
    UserInstruction instr;
    instr.id = j.value("id", "");
    instr.content = j.value("content", "");
    instr.requirement_id = j.value("requirement_id", "");
    instr.constraints = j.value("constraints", std::vector<std::string>());
    
    int64_t created_seconds = j.value("created_at", 0);
    instr.created_at = std::chrono::system_clock::time_point(std::chrono::seconds(created_seconds));
    
    instr.is_mandatory = j.value("is_mandatory", true);
    return instr;
}

nlohmann::json ValidationResult::ToJson() const {
    nlohmann::json j;
    j["step_id"] = step_id;
    j["status"] = static_cast<int>(status);
    j["message"] = message;
    j["timestamp"] = std::chrono::duration_cast<std::chrono::seconds>(timestamp.time_since_epoch()).count();
    j["details"] = details;
    return j;
}

ValidationResult ValidationResult::FromJson(const nlohmann::json& j) {
    ValidationResult result;
    result.step_id = j.value("step_id", "");
    result.status = static_cast<ValidationResult::Status>(j.value("status", 0));
    result.message = j.value("message", "");
    
    int64_t timestamp_seconds = j.value("timestamp", 0);
    result.timestamp = std::chrono::system_clock::time_point(std::chrono::seconds(timestamp_seconds));
    
    result.details = j.value("details", std::vector<std::string>());
    return result;
}

nlohmann::json TaskRecord::ToJson() const {
    nlohmann::json j;
    j["task_id"] = task_id;
    j["description"] = description;
    
    nlohmann::json req_array = nlohmann::json::array();
    for (const auto& req : requirements) {
        req_array.push_back(req.ToJson());
    }
    j["requirements"] = req_array;
    
    nlohmann::json instr_array = nlohmann::json::array();
    for (const auto& instr : instructions) {
        instr_array.push_back(instr.ToJson());
    }
    j["instructions"] = instr_array;
    
    nlohmann::json val_array = nlohmann::json::array();
    for (const auto& val : validations) {
        val_array.push_back(val.ToJson());
    }
    j["validations"] = val_array;
    
    j["start_time"] = std::chrono::duration_cast<std::chrono::seconds>(start_time.time_since_epoch()).count();
    j["end_time"] = std::chrono::duration_cast<std::chrono::seconds>(end_time.time_since_epoch()).count();
    j["is_completed"] = is_completed;
    return j;
}

TaskRecord TaskRecord::FromJson(const nlohmann::json& j) {
    TaskRecord record;
    record.task_id = j.value("task_id", "");
    record.description = j.value("description", "");
    
    if (j.contains("requirements") && j["requirements"].is_array()) {
        for (const auto& req_json : j["requirements"]) {
            record.requirements.push_back(UserRequirement::FromJson(req_json));
        }
    }
    
    if (j.contains("instructions") && j["instructions"].is_array()) {
        for (const auto& instr_json : j["instructions"]) {
            record.instructions.push_back(UserInstruction::FromJson(instr_json));
        }
    }
    
    if (j.contains("validations") && j["validations"].is_array()) {
        for (const auto& val_json : j["validations"]) {
            record.validations.push_back(ValidationResult::FromJson(val_json));
        }
    }
    
    int64_t start_seconds = j.value("start_time", 0);
    record.start_time = std::chrono::system_clock::time_point(std::chrono::seconds(start_seconds));
    
    int64_t end_seconds = j.value("end_time", 0);
    record.end_time = std::chrono::system_clock::time_point(std::chrono::seconds(end_seconds));
    
    record.is_completed = j.value("is_completed", false);
    return record;
}

// ==================== CLIRuleEngine 方法实现 ====================

CLIRuleEngine::CLIRuleEngine() 
    : config_path_("config/cli_rules.json")
    , log_path_("logs/cli_engine.log") {
    CS_LOG_INFO("CLIRuleEngine", "CLI规则引擎创建");
}

CLIRuleEngine::~CLIRuleEngine() {
    Stop();
    CS_LOG_INFO("CLIRuleEngine", "CLI规则引擎销毁");
}

bool CLIRuleEngine::Initialize() {
    CS_LOG_INFO("CLIRuleEngine", "初始化CLI规则引擎");
    
    try {
        InitializeRules();
        LoadRulesFromConfig();
        
        // 创建必要的目录
        std::filesystem::create_directories("config");
        std::filesystem::create_directories("logs");
        
        CS_LOG_INFO("CLIRuleEngine", "CLI规则引擎初始化完成，已加载" + 
                    std::to_string(rules_.size()) + " 条规则");
        return true;
    } catch (const std::exception& e) {
        CS_LOG_ERROR("CLIRuleEngine", "初始化失败: " + std::string(e.what()));
        return false;
    }
}

bool CLIRuleEngine::Start() {
    if (is_running_) {
        CS_LOG_WARN("CLIRuleEngine", "规则引擎已经在运行");
        return true;
    }
    
    is_running_ = true;
    StartHeartbeatMonitoring();
    
    CS_LOG_INFO("CLIRuleEngine", "CLI规则引擎已���动");
    return true;
}

void CLIRuleEngine::Stop() {
    if (!is_running_) {
        return;
    }
    
    is_running_ = false;
    StopHeartbeatMonitoring();
    
    CS_LOG_INFO("CLIRuleEngine", "CLI规则引擎已停止");
}

// 其他方法暂时省略，先测试基本编译
}