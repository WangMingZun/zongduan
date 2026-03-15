#pragma once
/**
 * @file CapabilityConfig.h
 * @brief 能力增强配置 - 统一开关控制
 * 
 * 设计原则：
 * 1. 用户可自主控制每个增强模块的开关
 * 2. 支持策略配置 (Auto/Always/Manual)
 * 3. 持久化存储，支持导出导入
 * 
 * 对照Spec: 用户要求 - "要有开关"
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include <string>
#include <nlohmann/json.hpp>

namespace cs {

/**
 * @brief 增强策略枚举
 */
enum class EnhancementStrategy {
    Auto,       ///< 自动检测模型能力，缺啥补啥
    Always,     ///< 总是启用增强（无视模型原生能力）
    Manual      ///< 手动触发，由用户决定
};

/**
 * @brief 推理增强模式
 */
enum class ReasoningMode {
    Disabled,   ///< 禁用推理增强
    PlanOnly,   ///< 仅规划分解（轻量级）
    Full        ///< 完整增强（规划+反思+验证）
};

/**
 * @brief 推理增强配置
 * 
 * 对应用户要求: "建议做用规划分析辅助，要有开关"
 */
struct ReasoningConfig {
    /// 是否启用
    bool enabled = false;
    
    /// 增强模式
    ReasoningMode mode = ReasoningMode::PlanOnly;
    
    /// 自动反思 (生成答案后自动检查质量)
    bool auto_reflect = true;
    
    /// 反思轮数上限 (防止无限循环)
    int max_reflect_iterations = 2;
    
    /// 规划分解最大步骤数
    int max_plan_steps = 10;
    
    /// 是否显示思考过程 (UI层控制)
    bool show_thinking_process = true;
    
    /// 思考块默认折叠
    bool collapse_thinking_by_default = true;
    
    /**
     * @brief 从JSON反序列化
     */
    static ReasoningConfig FromJson(const nlohmann::json& j);
    
    /**
     * @brief 序列化为JSON
     */
    nlohmann::json ToJson() const;
};

/**
 * @brief 工具调用辅助配置
 * 
 * 对应用户要求: "做到没的给辅助"
 */
struct ToolAssistantConfig {
    /// 是否启用
    bool enabled = true;
    
    /// 策略
    EnhancementStrategy strategy = EnhancementStrategy::Auto;
    
    /// 模拟工具调用提示词 (用于无function calling的模型)
    std::string tool_simulation_prompt = 
        "You have access to the following tools. "
        "When you need to use a tool, respond with a JSON object in this format:\n"
        "{\"tool\": \"tool_name\", \"parameters\": {...}}";
    
    /// 工具选择提示词
    std::string tool_selection_prompt =
        "Based on the user's request, select the most appropriate tool."
        "Available tools: {{tools}}";
    
    /// 最大工具调用轮次 (防止无限循环)
    int max_tool_iterations = 10;
    
    /// 是否自动执行工具结果
    bool auto_execute_tools = true;
    
    /// 是否要求用户确认 (危险操作时)
    bool confirm_dangerous_tools = true;
    
    /**
     * @brief 从JSON反序列化
     */
    static ToolAssistantConfig FromJson(const nlohmann::json& j);
    
    /**
     * @brief 序列化为JSON
     */
    nlohmann::json ToJson() const;
};

/**
 * @brief 联网搜索代理配置
 * 
 * 对应用户要求: "有些没有联网搜索"
 */
struct SearchProxyConfig {
    /// 是否启用
    bool enabled = true;
    
    /// 策略
    EnhancementStrategy strategy = EnhancementStrategy::Auto;
    
    /// 搜索引擎 (tavily/exa/bing/google/baidu)
    std::string search_provider = "tavily";
    
    /// 搜索结果数量
    int result_count = 5;
    
    /// 是否压缩搜索结果 (截断/RAG/无压缩)
    std::string compression_mode = "rag";
    
    /// 搜索结果注入提示词模板
    std::string injection_template = 
        "The following search results may be helpful:\n"
        "{{search_results}}\n"
        "Please use this information to answer the question.";
    
    /// 自动搜索触发词 (检测到这些词自动触发)
    std::vector<std::string> auto_search_keywords = {
        "latest", "news", "current", "today", "2025", "2026"
    };
    
    /**
     * @brief 从JSON反序列化
     */
    static SearchProxyConfig FromJson(const nlohmann::json& j);
    
    /**
     * @brief 序列化为JSON
     */
    nlohmann::json ToJson() const;
};

/**
 * @brief 图像理解代理配置
 * 
 * 对应用户要求: "有些没有图像识别能力"
 */
struct VisionProxyConfig {
    /// 是否启用
    bool enabled = true;
    
    /// 策略
    EnhancementStrategy strategy = EnhancementStrategy::Auto;
    
    /// 优先使用模型原生能力
    bool prefer_native_vision = true;
    
    /// OCR引擎选择 (windows/tesseract/paddle)
    std::string ocr_engine = "windows";
    
    /// 图像描述提示词 (用于无vision的模型)
    std::string image_description_prompt =
        "The user has shared an image. "
        "Image content (extracted via OCR): {{ocr_text}}";
    
    /// 是否提取图像中的文字
    bool extract_text = true;
    
    /// 是否生成图像描述
    bool generate_description = false;
    
    /// 图像质量 (用于压缩/优化)
    int image_quality = 85;
    
    /// 最大图像尺寸 (超过则压缩)
    int max_image_dimension = 2048;
    
    /**
     * @brief 从JSON反序列化
     */
    static VisionProxyConfig FromJson(const nlohmann::json& j);
    
    /**
     * @brief 序列化为JSON
     */
    nlohmann::json ToJson() const;
};

/**
 * @brief 统一能力增强配置
 * 
 * 整合所有增强模块的配置，单例管理
 */
struct CapabilityConfig {
    /// 总体自动增强开关
    bool auto_enhance = true;
    
    /// 推理增强配置
    ReasoningConfig reasoning;
    
    /// 工具调用辅助配置
    ToolAssistantConfig tool_assistant;
    
    /// 联网搜索代理配置
    SearchProxyConfig search_proxy;
    
    /// 图像理解代理配置
    VisionProxyConfig vision_proxy;
    
    /// 日志记录级别 (debug/info/warn/error)
    std::string log_level = "info";
    
    /// 是否记录增强过程 (用于调试)
    bool trace_enhancement = false;
    
    // ==================== 方法 ====================
    
    /**
     * @brief 从JSON反序列化
     */
    static CapabilityConfig FromJson(const nlohmann::json& j);
    
    /**
     * @brief 序列化为JSON
     */
    nlohmann::json ToJson() const;
    
    /**
     * @brief 从文件加载配置
     */
    static CapabilityConfig LoadFromFile(const std::string& path);
    
    /**
     * @brief 保存配置到文件
     */
    void SaveToFile(const std::string& path) const;
    
    /**
     * @brief 重置为默认配置
     */
    void ResetToDefaults();
    
    /**
     * @brief 验证配置有效性
     */
    bool Validate() const;
};

/**
 * @brief 配置管理器 (单例)
 */
class CapabilityConfigManager {
public:
    static CapabilityConfigManager& Instance();
    
    /// 获取当前配置
    CapabilityConfig& GetConfig();
    const CapabilityConfig& GetConfig() const;
    
    /// 加载配置
    void LoadConfig(const std::string& path);
    
    /// 保存配置
    void SaveConfig(const std::string& path);
    
    /// 重置配置
    void ResetConfig();
    
private:
    CapabilityConfigManager();
    ~CapabilityConfigManager();
    
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
