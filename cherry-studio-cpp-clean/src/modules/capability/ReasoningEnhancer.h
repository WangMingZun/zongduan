#pragma once
/**
 * @file ReasoningEnhancer.h
 * @brief 推理增强器 - 规划分解 + 自我反思 + 逐步推理
 * 
 * 设计原则：
 * 1. 弥补无推理能力模型的短板
 * 2. 增强有推理能力模型的效果
 * 3. 三层模式：禁用/仅规划/完整增强
 * 
 * 对照用户要求: "用规划分析辅助，要有开关"
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include <string>
#include <vector>
#include <memory>
#include <functional>
#include <future>

#include "CapabilityConfig.h"
#include "ModelCapabilities.h"

namespace cs {

/**
 * @brief 规划步骤
 */
struct PlanStep {
    /// 步骤ID
    int step_id;
    
    /// 步骤标题
    std::string title;
    
    /// 步骤描述
    std::string description;
    
    /// 依赖的前置步骤
    std::vector<int> dependencies;
    
    /// 预计执行时间 (秒)
    int estimated_time_seconds;
    
    /// 是否需要工具
    bool requires_tools;
    
    /// 所需工具列表
    std::vector<std::string> required_tools;
    
    /// 步骤状态
    enum class Status {
        Pending,    ///< 待执行
        InProgress, ///< 执行中
        Completed,  ///< 已完成
        Failed      ///< 失败
    };
    Status status = Status::Pending;
    
    /// 执行结果
    std::string result;
};

/**
 * @brief 规划任务
 */
struct Plan {
    /// 任务ID
    std::string task_id;
    
    /// 原始任务描述
    std::string original_task;
    
    /// 分解后的步骤列表
    std::vector<PlanStep> steps;
    
    /// 整体思路
    std::string overall_approach;
    
    /// 预期输出
    std::string expected_output;
    
    /// 成功标准
    std::string success_criteria;
    
    /// 创建时间
    std::chrono::system_clock::time_point created_at;
};

/**
 * @brief 反思结果
 */
struct ReflectionResult {
    /// 是否通过反思
    bool passed;
    
    /// 问题列表
    std::vector<std::string> issues;
    
    /// 改进建议
    std::vector<std::string> suggestions;
    
    /// 修正后的答案
    std::string corrected_answer;
    
    /// 置信度评分 (0-1)
    double confidence_score;
    
    /// 是否需要重新规划
    bool needs_replanning;
};

/**
 * @brief 推理增强器
 * 
 * 核心功能：
 * 1. DecomposeTask - 将复杂任务分解为可执行步骤
 * 2. Reflect - 对答案进行自我反思和质量检查
 * 3. ThinkStepByStep - 逐步推理 (Chain-of-Thought)
 */
class ReasoningEnhancer {
public:
    using ProgressCallback = std::function<void(const std::string& stage, float progress)>;
    using StepCallback = std::function<void(const PlanStep& step, int current, int total)>;
    
    /**
     * @brief 获取单例实例
     */
    static ReasoningEnhancer& Instance();
    
    // ==================== 配置管理 ====================
    
    /**
     * @brief 设置配置
     */
    void SetConfig(const ReasoningConfig& config);
    
    /**
     * @brief 获取当前配置
     */
    const ReasoningConfig& GetConfig() const;
    
    /**
     * @brief 检查是否启用
     */
    bool IsEnabled() const;
    
    /**
     * @brief 设置模式
     */
    void SetMode(ReasoningMode mode);
    
    // ==================== 核心功能 ====================
    
    /**
     * @brief 规划分解 - 将复杂任务拆解为步骤
     * 
     * @param task 原始任务描述
     * @param context 额外上下文信息
     * @return Plan 规划结果
     */
    Plan DecomposeTask(const std::string& task, 
                       const std::string& context = "");
    
    /**
     * @brief 异步规划分解
     */
    std::future<Plan> DecomposeTaskAsync(const std::string& task,
                                         const std::string& context = "");
    
    /**
     * @brief 自我反思 - 检查答案质量
     * 
     * @param question 原始问题
     * @param answer 当前答案
     * @param criteria 评判标准
     * @return ReflectionResult 反思结果
     */
    ReflectionResult Reflect(const std::string& question,
                            const std::string& answer,
                            const std::string& criteria = "");
    
    /**
     * @brief 异步反思
     */
    std::future<ReflectionResult> ReflectAsync(const std::string& question,
                                               const std::string& answer,
                                               const std::string& criteria = "");
    
    /**
     * @brief 逐步推理 - Chain-of-Thought
     * 
     * @param problem 问题
     * @param show_working 是否展示推理过程
     * @return std::string 推理过程和最终答案
     */
    std::string ThinkStepByStep(const std::string& problem,
                               bool show_working = true);
    
    /**
     * @brief 异步逐步推理
     */
    std::future<std::string> ThinkStepByStepAsync(const std::string& problem,
                                                  bool show_working = true);
    
    /**
     * @brief 执行规划 - 按步骤执行任务
     * 
     * @param plan 规划
     * @param step_callback 每步执行回调
     * @param progress_callback 进度回调
     * @return 是否全部成功
     */
    bool ExecutePlan(const Plan& plan,
                    StepCallback step_callback = nullptr,
                    ProgressCallback progress_callback = nullptr);
    
    /**
     * @brief 验证答案 - 检查是否满足成功标准
     */
    bool VerifyAnswer(const std::string& answer,
                     const std::string& success_criteria);
    
    // ==================== 高级功能 ====================
    
    /**
     * @brief 迭代增强 - 反思→修正→再反思，直到通过
     * 
     * @param question 问题
     * @param initial_answer 初始答案
     * @param max_iterations 最大迭代次数
     * @return 最终答案
     */
    std::string IterateEnhance(const std::string& question,
                              const std::string& initial_answer,
                              int max_iterations = 2);
    
    /**
     * @brief 多方案对比 - 生成多个解法并比较
     */
    struct Solution {
        std::string approach;
        std::string solution;
        double score;
        std::vector<std::string> pros;
        std::vector<std::string> cons;
    };
    std::vector<Solution> GenerateAndCompareSolutions(const std::string& problem,
                                                     int num_solutions = 3);
    
    /**
     * @brief 错误分析 - 分析失败原因
     */
    struct ErrorAnalysis {
        std::string error_type;
        std::string root_cause;
        std::string fix_suggestion;
        bool is_recoverable;
    };
    ErrorAnalysis AnalyzeError(const std::string& task,
                              const std::string& error_message);
    
private:
    ReasoningEnhancer();
    ~ReasoningEnhancer();
    
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

/**
 * @brief 推理增强结果包装器
 * 
 * 用于LLM调用流程中自动注入推理增强
 */
struct EnhancedRequest {
    /// 原始请求
    std::string original_prompt;
    
    /// 增强后的提示词
    std::string enhanced_prompt;
    
    /// 使用的规划 (如果有)
    std::optional<Plan> plan;
    
    /// 增强类型
    enum class Type {
        None,           ///< 无增强
        PlanInjection,  ///< 注入规划
        CoT,            ///< 链式思考
        Reflective      ///< 反思模式
    };
    Type enhancement_type;
    
    /// 元数据
    nlohmann::json metadata;
};

/**
 * @brief 推理增强辅助函数
 */
class ReasoningHelper {
public:
    /**
     * @brief 为请求添加推理增强
     */
    static EnhancedRequest EnhanceRequest(const std::string& prompt,
                                         const ModelCapabilities& caps,
                                         const ReasoningConfig& config);
    
    /**
     * @brief 解析模型响应中的思考内容
     */
    static std::string ExtractThinking(const std::string& response);
    
    /**
     * @brief 构建规划注入提示词
     */
    static std::string BuildPlanInjectionPrompt(const Plan& plan);
    
    /**
     * @brief 构建CoT提示词
     */
    static std::string BuildCoTPrompt(const std::string& problem);
    
    /**
     * @brief 构建反思提示词
     */
    static std::string BuildReflectionPrompt(const std::string& question,
                                            const std::string& answer);
};

} // namespace cs
