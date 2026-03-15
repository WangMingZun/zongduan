#pragma once
/**
 * @file CapabilityEnhancer.h
 * @brief 能力增强器主类 - 统一入口
 *
 * 设计原则：
 * 1. 统一检测模型能力
 * 2. 自动选择需要的增强
 * 3. 协调各增强模块工作
 *
 * 核心逻辑：
 * - 没能力 → 给辅助
 * - 有能力 → 可增益
 *
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include <string>
#include <vector>
#include <memory>
#include <future>
#include <nlohmann/json.hpp>

#include "ModelCapabilities.h"
#include "CapabilityConfig.h"
#include "ReasoningEnhancer.h"
#include "ToolAssistant.h"
#include "SearchProxy.h"
#include "VisionProxy.h"

namespace cs {

/**
 * @brief 增强类型标志
 */
enum class EnhancementType {
    None        = 0,
    Reasoning   = 1 << 0,   ///< 推理增强
    Tools       = 1 << 1,   ///< 工具辅助
    Search      = 1 << 2,   ///< 搜索代理
    Vision      = 1 << 3    ///< 视觉代理
};

inline EnhancementType operator|(EnhancementType a, EnhancementType b) {
    return static_cast<EnhancementType>(
        static_cast<int>(a) | static_cast<int>(b)
    );
}

inline bool HasFlag(EnhancementType flags, EnhancementType flag) {
    return (static_cast<int>(flags) & static_cast<int>(flag)) != 0;
}

/**
 * @brief 增强请求
 */
struct EnhanceRequest {
    /// 原始用户消息
    std::string user_message;

    /// 图像列表（如果有）
    std::vector<VisionProxy::ImageInfo> images;

    /// 模型能力
    ModelCapabilities model_caps;

    /// 强制启用的增强（覆盖自动检测）
    EnhancementType force_enable = EnhancementType::None;

    /// 强制禁用的增强
    EnhancementType force_disable = EnhancementType::None;

    /// 额外上下文
    std::string context;

    /// 对话历史（用于推理增强）
    std::vector<std::pair<std::string, std::string>> conversation_history;
};

/**
 * @brief 增强结果
 */
struct EnhanceResult {
    /// 增强后的消息
    std::string enhanced_message;

    /// 应用的增强类型
    EnhancementType applied_enhancements;

    /// 推理规划（如果启用了推理增强）
    std::optional<ReasoningEnhancer::Plan> reasoning_plan;

    /// 选中的工具（如果启用了工具辅助）
    std::vector<Tool> selected_tools;

    /// 搜索结果（如果启用了搜索代理）
    std::optional<SearchResults> search_results;

    /// 图像信息（如果启用了视觉代理）
    std::vector<std::string> image_descriptions;

    /// 增强耗时（毫秒）
    int enhancement_time_ms;

    /// 元数据
    nlohmann::json metadata;

    /**
     * @brief 获取增强摘要
     */
    std::string GetSummary() const;
};

/**
 * @brief 能力增强器主类
 *
 * 统一入口，协调所有增强模块
 */
class CapabilityEnhancer {
public:
    /**
     * @brief 获取单例实例
     */
    static CapabilityEnhancer& Instance();

    // ==================== 配置管理 ====================

    /**
     * @brief 加载配置
     */
    void LoadConfig(const CapabilityConfig& config);

    /**
     * @brief 获取当前配置
     */
    CapabilityConfig& GetConfig();
    const CapabilityConfig& GetConfig() const;

    /**
     * @brief 保存配置到文件
     */
    void SaveConfig(const std::string& path);

    /**
     * @brief 从文件加载配置
     */
    void LoadConfigFromFile(const std::string& path);

    // ==================== 核心功能 ====================

    /**
     * @brief 检测需要的增强
     *
     * 根据模型能力和请求内容，自动检测需要哪些增强
     *
     * @param request 增强请求
     * @return 需要的增强类型
     */
    EnhancementType DetectNeededEnhancements(const EnhanceRequest& request);

    /**
     * @brief 执行增强
     *
     * 核心方法：协调各模块完成增强
     *
     * @param request 增强请求
     * @return 增强结果
     */
    EnhanceResult Enhance(const EnhanceRequest& request);

    /**
     * @brief 异步增强
     */
    std::future<EnhanceResult> EnhanceAsync(const EnhanceRequest& request);

    /**
     * @brief 流式增强（实时返回进度）
     */
    void EnhanceStream(const EnhanceRequest& request,
                      std::function<void(const EnhanceResult& partial)> callback);

    // ==================== 快速增强方法 ====================

    /**
     * @brief 快速增强 - 仅文本
     */
    std::string QuickEnhanceText(const std::string& text,
                                const ModelCapabilities& caps);

    /**
     * @brief 快速增强 - 带图像
     */
    std::string QuickEnhanceWithImages(const std::string& text,
                                      const std::vector<std::string>& image_paths,
                                      const ModelCapabilities& caps);

    /**
     * @brief 为LLM请求增强
     *
     * 直接返回增强后的LLMRequest
     */
    LLMRequest EnhanceLLMRequest(const LLMRequest& original_request);

    // ==================== 模块访问 ====================

    /**
     * @brief 获取推理增强器
     */
    ReasoningEnhancer& GetReasoningEnhancer();

    /**
     * @brief 获取工具辅助器
     */
    ToolAssistant& GetToolAssistant();

    /**
     * @brief 获取搜索代理
     */
    SearchProxy& GetSearchProxy();

    /**
     * @brief 获取视觉代理
     */
    VisionProxy& GetVisionProxy();

    // ==================== 统计与日志 ====================

    /**
     * @brief 获取增强统计
     */
    struct Statistics {
        int total_enhancements = 0;
        int reasoning_enhancements = 0;
        int tool_enhancements = 0;
        int search_enhancements = 0;
        int vision_enhancements = 0;
        double average_enhancement_time_ms = 0.0;
    };
    Statistics GetStatistics() const;

    /**
     * @brief 重置统计
     */
    void ResetStatistics();

    /**
     * @brief 获取最近增强日志
     */
    std::vector<EnhanceResult> GetRecentLogs(int count = 10) const;

    /**
     * @brief 启用/禁用追踪
     */
    void SetTracingEnabled(bool enabled);

private:
    CapabilityEnhancer();
    ~CapabilityEnhancer();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

/**
 * @brief 能力增强辅助函数
 */
class EnhancerHelper {
public:
    /**
     * @brief 解析增强类型字符串
     */
    static EnhancementType ParseEnhancementType(const std::string& str);

    /**
     * @brief 将增强类型转为字符串
     */
    static std::string EnhancementTypeToString(EnhancementType type);

    /**
     * @brief 合并多个增强结果
     */
    static EnhanceResult MergeResults(const std::vector<EnhanceResult>& results);

    /**
     * @brief 检查是否需要任何增强
     */
    static bool NeedsAnyEnhancement(const ModelCapabilities& caps);

    /**
     * @brief 构建增强报告
     */
    static std::string BuildReport(const EnhanceResult& result);
};

} // namespace cs
