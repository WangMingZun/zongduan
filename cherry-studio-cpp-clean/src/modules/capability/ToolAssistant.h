#pragma once
/**
 * @file ToolAssistant.h
 * @brief 工具调用辅助 - 弥补模型无function calling能力
 *
 * 设计原则：
 * 1. 自动检测模型是否需要辅助
 * 2. 模拟function calling格式
 * 3. 自动执行工具并返回结果
 *
 * 对照用户要求: "做到没的给辅助" - 工具调用
 *
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include <string>
#include <vector>
#include <functional>
#include <future>
#include <nlohmann/json.hpp>

#include "CapabilityConfig.h"
#include "ModelCapabilities.h"

namespace cs {

/**
 * @brief 工具定义
 */
struct Tool {
    /// 工具名称
    std::string name;

    /// 工具描述
    std::string description;

    /// 工具参数JSON Schema
    nlohmann::json parameters_schema;

    /// 工具分类
    std::string category;

    /// 是否危险操作（需要确认）
    bool is_dangerous = false;

    /// 是否只读（无副作用）
    bool is_readonly = true;
};

/**
 * @brief 工具调用请求
 */
struct ToolCall {
    /// 调用ID
    std::string id;

    /// 工具名称
    std::string tool_name;

    /// 参数
    nlohmann::json arguments;

    /// 调用时间
    std::chrono::system_clock::time_point timestamp;
};

/**
 * @brief 工具调用结果
 */
struct ToolResult {
    /// 对应调用ID
    std::string call_id;

    /// 是否成功
    bool success;

    /// 结果内容
    std::string content;

    /// 错误信息（失败时）
    std::string error;

    /// 执行耗时（毫秒）
    int duration_ms;
};

/**
 * @brief 模拟工具调用响应
 *
 * 用于无function calling能力的模型
 */
struct SimulatedToolCall {
    /// 原始响应文本
    std::string raw_response;

    /// 解析出的工具调用
    std::vector<ToolCall> tool_calls;

    /// 解析是否成功
    bool parse_success;

    /// 解析错误信息
    std::string parse_error;
};

/**
 * @brief 工具调用辅助器
 */
class ToolAssistant {
public:
    using ToolExecutor = std::function<ToolResult(const ToolCall&)>;
    using ToolSelector = std::function<std::vector<Tool>(const std::string&)>;

    /**
     * @brief 获取单例实例
     */
    static ToolAssistant& Instance();

    // ==================== 配置管理 ====================

    /**
     * @brief 设置配置
     */
    void SetConfig(const ToolAssistantConfig& config);

    /**
     * @brief 获取当前配置
     */
    const ToolAssistantConfig& GetConfig() const;

    /**
     * @brief 检查是否启用
     */
    bool IsEnabled() const;

    /**
     * @brief 设置策略
     */
    void SetStrategy(EnhancementStrategy strategy);

    /**
     * @brief 检查模型是否需要辅助
     */
    bool NeedsAssistance(const ModelCapabilities& caps) const;

    // ==================== 工具管理 ====================

    /**
     * @brief 注册工具
     */
    void RegisterTool(const Tool& tool);

    /**
     * @brief 批量注册工具
     */
    void RegisterTools(const std::vector<Tool>& tools);

    /**
     * @brief 注销工具
     */
    void UnregisterTool(const std::string& tool_name);

    /**
     * @brief 获取所有可用工具
     */
    std::vector<Tool> GetAvailableTools() const;

    /**
     * @brief 获取工具详情
     */
    std::optional<Tool> GetTool(const std::string& tool_name) const;

    /**
     * @brief 设置工具执行器
     */
    void SetToolExecutor(ToolExecutor executor);

    // ==================== 工具选择 ====================

    /**
     * @brief 智能选择相关工具
     *
     * 根据用户查询选择最相关的工具
     *
     * @param user_query 用户查询
     * @param max_tools 最大选择数量
     * @return 选中的工具列表
     */
    std::vector<Tool> SelectTools(const std::string& user_query,
                                  int max_tools = 5);

    /**
     * @brief 异步选择工具
     */
    std::future<std::vector<Tool>> SelectToolsAsync(const std::string& user_query,
                                                    int max_tools = 5);

    // ==================== 模拟工具调用 ====================

    /**
     * @brief 构建工具调用提示词
     *
     * 为无function calling能力的模型构建提示词
     *
     * @param user_query 用户查询
     * @param available_tools 可用工具
     * @return 增强后的提示词
     */
    std::string BuildToolPrompt(const std::string& user_query,
                               const std::vector<Tool>& available_tools);

    /**
     * @brief 解析模拟工具调用
     *
     * 从模型响应中解析工具调用意图
     *
     * @param model_response 模型响应
     * @return 解析结果
     */
    SimulatedToolCall ParseToolCall(const std::string& model_response);

    /**
     * @brief 执行工具调用
     */
    ToolResult ExecuteTool(const ToolCall& call);

    /**
     * @brief 批量执行工具调用
     */
    std::vector<ToolResult> ExecuteTools(const std::vector<ToolCall>& calls);

    // ==================== 完整流程 ====================

    /**
     * @brief 增强查询 - 完整工具辅助流程
     *
     * 1. 选择相关工具
     * 2. 构建工具提示词
     * 3. 返回增强后的查询
     *
     * @param user_query 原始查询
     * @return 增强后的查询（包含工具说明）
     */
    std::string EnhanceQuery(const std::string& user_query);

    /**
     * @brief 处理响应 - 检测并执行工具调用
     *
     * 1. 解析响应中的工具调用
     * 2. 执行工具
     * 3. 返回结果
     *
     * @param model_response 模型响应
     * @return 工具执行结果（如果没有工具调用则返回空）
     */
    std::vector<ToolResult> ProcessResponse(const std::string& model_response);

    /**
     * @brief 完整工具调用循环
     *
     * 模拟原版B10工具调用循环：
     * LLM → tool → result → LLM，最大轮次限制
     *
     * @param user_query 用户查询
     * @param llm_callback 调用LLM的回调
     * @param max_iterations 最大迭代次数
     * @return 最终答案
     */
    std::string RunToolLoop(const std::string& user_query,
                           std::function<std::string(const std::string&)> llm_callback,
                           int max_iterations = 10);

    // ==================== 提示词模板 ====================

    /**
     * @brief 获取默认工具选择提示词
     */
    static std::string GetDefaultToolSelectionPrompt();

    /**
     * @brief 获取默认工具调用提示词
     */
    static std::string GetDefaultToolCallPrompt();

    /**
     * @brief 获取工具结果注入提示词
     */
    static std::string GetToolResultPrompt(const ToolResult& result);

private:
    ToolAssistant();
    ~ToolAssistant();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

/**
 * @brief 工具调用辅助函数
 */
class ToolHelper {
public:
    /**
     * @brief 将工具列表格式化为文本
     */
    static std::string FormatToolsAsText(const std::vector<Tool>& tools);

    /**
     * @brief 将工具列表格式化为JSON
     */
    static nlohmann::json FormatToolsAsJson(const std::vector<Tool>& tools);

    /**
     * @brief 验证参数是否符合schema
     */
    static bool ValidateArguments(const nlohmann::json& arguments,
                                 const nlohmann::json& schema);

    /**
     * @brief 构建OpenAI格式的function定义
     */
    static nlohmann::json ToOpenAIFunction(const Tool& tool);

    /**
     * @brief 从OpenAI格式解析工具调用
     */
    static ToolCall FromOpenAIToolCall(const nlohmann::json& json);
};

} // namespace cs
