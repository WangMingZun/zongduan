#include "CapabilityConfig.h"
#include "infrastructure/Logger.h"
#include <fstream>

namespace cs {

// ==================== ReasoningConfig ====================

nlohmann::json ReasoningConfig::ToJson() const {
    nlohmann::json j;
    j["enabled"] = enabled;
    j["mode"] = static_cast<int>(mode);
    j["auto_reflect"] = auto_reflect;
    j["max_reflect_iterations"] = max_reflect_iterations;
    j["max_plan_steps"] = max_plan_steps;
    j["show_thinking_process"] = show_thinking_process;
    j["collapse_thinking_by_default"] = collapse_thinking_by_default;
    return j;
}

ReasoningConfig ReasoningConfig::FromJson(const nlohmann::json& j) {
    ReasoningConfig config;
    config.enabled = j.value("enabled", false);
    config.mode = static_cast<ReasoningMode>(j.value("mode", 1));
    config.auto_reflect = j.value("auto_reflect", true);
    config.max_reflect_iterations = j.value("max_reflect_iterations", 2);
    config.max_plan_steps = j.value("max_plan_steps", 10);
    config.show_thinking_process = j.value("show_thinking_process", true);
    config.collapse_thinking_by_default = j.value("collapse_thinking_by_default", true);
    return config;
}

// ==================== ToolAssistantConfig ====================

nlohmann::json ToolAssistantConfig::ToJson() const {
    nlohmann::json j;
    j["enabled"] = enabled;
    j["strategy"] = static_cast<int>(strategy);
    j["tool_simulation_prompt"] = tool_simulation_prompt;
    j["tool_selection_prompt"] = tool_selection_prompt;
    j["max_tool_iterations"] = max_tool_iterations;
    j["auto_execute_tools"] = auto_execute_tools;
    j["confirm_dangerous_tools"] = confirm_dangerous_tools;
    return j;
}

ToolAssistantConfig ToolAssistantConfig::FromJson(const nlohmann::json& j) {
    ToolAssistantConfig config;
    config.enabled = j.value("enabled", true);
    config.strategy = static_cast<EnhancementStrategy>(j.value("strategy", 0));
    config.tool_simulation_prompt = j.value("tool_simulation_prompt", 
        "You have access to the following tools. "
        "When you need to use a tool, respond with a JSON object in this format:\n"
        "{\"tool\": \"tool_name\", \"parameters\": {...}}");
    config.tool_selection_prompt = j.value("tool_selection_prompt",
        "Based on the user's request, select the most appropriate tool."
        "Available tools: {{tools}}");
    config.max_tool_iterations = j.value("max_tool_iterations", 10);
    config.auto_execute_tools = j.value("auto_execute_tools", true);
    config.confirm_dangerous_tools = j.value("confirm_dangerous_tools", true);
    return config;
}

// ==================== SearchProxyConfig ====================

nlohmann::json SearchProxyConfig::ToJson() const {
    nlohmann::json j;
    j["enabled"] = enabled;
    j["strategy"] = static_cast<int>(strategy);
    j["search_provider"] = search_provider;
    j["result_count"] = result_count;
    j["compression_mode"] = compression_mode;
    j["injection_template"] = injection_template;
    j["auto_search_keywords"] = auto_search_keywords;
    return j;
}

SearchProxyConfig SearchProxyConfig::FromJson(const nlohmann::json& j) {
    SearchProxyConfig config;
    config.enabled = j.value("enabled", true);
    config.strategy = static_cast<EnhancementStrategy>(j.value("strategy", 0));
    config.search_provider = j.value("search_provider", "tavily");
    config.result_count = j.value("result_count", 5);
    config.compression_mode = j.value("compression_mode", "rag");
    config.injection_template = j.value("injection_template",
        "The following search results may be helpful:\n"
        "{{search_results}}\n"
        "Please use this information to answer the question.");
    config.auto_search_keywords = j.value("auto_search_keywords", 
        std::vector<std::string>{"latest", "news", "current", "today", "2025", "2026"});
    return config;
}

// ==================== VisionProxyConfig ====================

nlohmann::json VisionProxyConfig::ToJson() const {
    nlohmann::json j;
    j["enabled"] = enabled;
    j["strategy"] = static_cast<int>(strategy);
    j["prefer_native_vision"] = prefer_native_vision;
    j["ocr_engine"] = ocr_engine;
    j["image_description_prompt"] = image_description_prompt;
    j["extract_text"] = extract_text;
    j["generate_description"] = generate_description;
    j["image_quality"] = image_quality;
    j["max_image_dimension"] = max_image_dimension;
    return j;
}

VisionProxyConfig VisionProxyConfig::FromJson(const nlohmann::json& j) {
    VisionProxyConfig config;
    config.enabled = j.value("enabled", true);
    config.strategy = static_cast<EnhancementStrategy>(j.value("strategy", 0));
    config.prefer_native_vision = j.value("prefer_native_vision", true);
    config.ocr_engine = j.value("ocr_engine", "windows");
    config.image_description_prompt = j.value("image_description_prompt",
        "The user has shared an image. "
        "Image content (extracted via OCR): {{ocr_text}}");
    config.extract_text = j.value("extract_text", true);
    config.generate_description = j.value("generate_description", false);
    config.image_quality = j.value("image_quality", 85);
    config.max_image_dimension = j.value("max_image_dimension", 2048);
    return config;
}

// ==================== CapabilityConfig ====================

CapabilityConfig CapabilityConfig::FromJson(const nlohmann::json& j) {
    CapabilityConfig config;
    config.auto_enhance = j.value("auto_enhance", true);
    config.reasoning = ReasoningConfig::FromJson(j.value("reasoning", nlohmann::json::object()));
    config.tool_assistant = ToolAssistantConfig::FromJson(j.value("tool_assistant", nlohmann::json::object()));
    config.search_proxy = SearchProxyConfig::FromJson(j.value("search_proxy", nlohmann::json::object()));
    config.vision_proxy = VisionProxyConfig::FromJson(j.value("vision_proxy", nlohmann::json::object()));
    config.log_level = j.value("log_level", "info");
    config.trace_enhancement = j.value("trace_enhancement", false);
    return config;
}

nlohmann::json CapabilityConfig::ToJson() const {
    nlohmann::json j;
    j["auto_enhance"] = auto_enhance;
    j["reasoning"] = reasoning.ToJson();
    j["tool_assistant"] = tool_assistant.ToJson();
    j["search_proxy"] = search_proxy.ToJson();
    j["vision_proxy"] = vision_proxy.ToJson();
    j["log_level"] = log_level;
    j["trace_enhancement"] = trace_enhancement;
    return j;
}

void CapabilityConfig::ResetToDefaults() {
    *this = CapabilityConfig();
}

bool CapabilityConfig::Validate() const {
    if (max_reflect_iterations < 0 || max_reflect_iterations > 10) return false;
    if (max_plan_steps < 0 || max_plan_steps > 100) return false;
    if (tool_assistant.max_tool_iterations < 0 || tool_assistant.max_tool_iterations > 100) return false;
    if (search_proxy.result_count < 0 || search_proxy.result_count > 100) return false;
    if (vision_proxy.image_quality < 1 || vision_proxy.image_quality > 100) return false;
    if (vision_proxy.max_image_dimension < 100 || vision_proxy.max_image_dimension > 10000) return false;
    return true;
}

// ==================== 配置持久化 ====================

CapabilityConfig CapabilityConfig::LoadFromFile(const std::string& path) {
    try {
        std::ifstream file(path);
        if (!file.is_open()) {
            CS_LOG_ERROR("CapabilityConfig", "Failed to open config file: " + path);
            return CapabilityConfig();
        }
        nlohmann::json j;
        file >> j;
        return FromJson(j);
    } catch (const std::exception& e) {
        CS_LOG_ERROR("CapabilityConfig", std::string("Failed to load config: ") + e.what());
        return CapabilityConfig();
    }
}

void CapabilityConfig::SaveToFile(const std::string& path) const {
    try {
        nlohmann::json j = ToJson();
        std::ofstream file(path);
        if (!file.is_open()) {
            CS_LOG_ERROR("CapabilityConfig", "Failed to open config file for writing: " + path);
            return;
        }
        file << j.dump(2);
    } catch (const std::exception& e) {
        CS_LOG_ERROR("CapabilityConfig", std::string("Failed to save config: ") + e.what());
    }
}

// ==================== CapabilityConfigManager ====================

class CapabilityConfigManager::Impl {
public:
    CapabilityConfig config;
};

CapabilityConfigManager::CapabilityConfigManager() : pimpl_(std::make_unique<Impl>()) {
    pimpl_->config = CapabilityConfig();
}

CapabilityConfigManager::~CapabilityConfigManager() = default;

CapabilityConfigManager& CapabilityConfigManager::Instance() {
    static CapabilityConfigManager instance;
    return instance;
}

CapabilityConfig& CapabilityConfigManager::GetConfig() {
    return pimpl_->config;
}

const CapabilityConfig& CapabilityConfigManager::GetConfig() const {
    return pimpl_->config;
}

void CapabilityConfigManager::LoadConfig(const std::string& path) {
    pimpl_->config = CapabilityConfig::LoadFromFile(path);
}

void CapabilityConfigManager::SaveConfig(const std::string& path) {
    pimpl_->config.SaveToFile(path);
}

void CapabilityConfigManager::ResetConfig() {
    pimpl_->config.ResetToDefaults();
}

} // namespace cs
