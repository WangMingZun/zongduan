#pragma once
/**
 * @file ReasoningEnhancer.h
 * @brief 推理增强引擎 - 弥补模型能力差异，实现"没的给辅助有的可增益"
 * 
 * 设计原则：
 * 1. 两层开关设计：原始能力与增强版
 * 2. 自动检测模型能力差异
 * 3. 能力缺失时提供辅助，有能力时进行增益
 * 4. 支持规划分析再规划分析能力
 * 
 * 对照用户要求: "有些大模型工具没调用能力、有些没有联网搜索、有些没有图像识别能力、有些没有深度思考（建议做用规划分析辅助，要有开关），要做到没的给辅助有的可增益无论什么样的模型到这里都能灵活调用工具、使用这里的一切功能，识别画面各类形式内容载体，用分析规划再规划分析能力，无能力则有而且不能差！有能力的话则可以增益。"
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include <string>
#include <vector>
#include <memory>
#include <mutex>
#include <map>
#include <atomic>
#include <functional>
#include <nlohmann/json.hpp>

namespace cs {

/**
 * @brief 推理能力类型
 * 
 * 定义模型可能缺失的各种能力
 */
enum class ReasoningCapability {
    FUNCTION_CALLING,      ///< 函数调用能力
    WEB_SEARCH,            ///< 联网搜索能力
    VISION_RECOGNITION,    ///< 视觉识别能力
    DEEP_THINKING,         ///< 深度思考能力
    PLANNING_ANALYSIS,     ///< 规划分析能力
    MULTIMODAL_PROCESSING, ///< 多模态处理能力
    REAL_TIME_PROCESSING,  ///< 实时处理能力
    MEMORY_RETRIEVAL,      ///< 记忆检索能力
    CONTEXT_UNDERSTANDING, ///< 上下文理解能力
    CREATIVE_GENERATION    ///< 创意生成能力
};

/**
 * @brief 增强策略
 * 
 * 针对不同能力缺失的增强策略
 */
enum class EnhancementStrategy {
    AUTO_ASSIST,           ///< 自动辅助（能力缺失时提供）
    AUTO_ENHANCE,          ///< 自动增强（能力存在时提升）
    MANUAL_CONTROL,        ///< 手动控制
    HYBRID_APPROACH        ///< 混合策略
};

/**
 * @brief 模型能力配置
 * 
 * 记录模型的实际能力状态
 */
struct ModelCapabilityConfig {
    std::string model_id;                         ///< 模型ID
    std::map<ReasoningCapability, bool> capabilities; ///< 能力状态映射
    std::map<ReasoningCapability, EnhancementStrategy> strategies; ///< 增强策略
    nlohmann::json metadata;                      ///< 元数据
    
    bool HasCapability(ReasoningCapability capability) const;
    EnhancementStrategy GetStrategy(ReasoningCapability capability) const;
    void SetStrategy(ReasoningCapability capability, EnhancementStrategy strategy);
    
    nlohmann::json ToJson() const;
    static ModelCapabilityConfig FromJson(const nlohmann::json& j);
};

/**
 * @brief 增强结果
 * 
 * 增强操作的结果
 */
struct EnhancementResult {
    enum class Status {
        SUCCESS,            ///< 增强成功
        PARTIAL_SUCCESS,    ///< 部分成功
        FAILED,             ///< 增强失败
        SKIPPED             ///< 跳过增强（已有能力）
    };
    
    ReasoningCapability capability;    ///< 增强的能力
    Status status;                     ///< 状态
    std::string message;               ///< ���息
    nlohmann::json enhanced_output;    ///< 增强后的输出
    nlohmann::json metadata;           ///< 元数据
    
    nlohmann::json ToJson() const;
};

/**
 * @brief 规划分析结果
 * 
 * 规划分析的结果
 */
struct PlanningAnalysisResult {
    std::string plan_id;               ///< 计划ID
    std::vector<std::string> steps;    ///< 计划步骤
    nlohmann::json analysis;           ///< 分析结果
    int confidence;                    ///< 置信度 (0-100)
    std::vector<std::string> risks;    ///< 风险点
    std::vector<std::string> recommendations; ///< 建议
    
    nlohmann::json ToJson() const;
};

/**
 * @brief 推理增强器接口
 */
class IReasoningEnhancer {
public:
    virtual ~IReasoningEnhancer() = default;
    
    /**
     * @brief 获取增强器名称
     */
    virtual std::string GetName() const = 0;
    
    /**
     * @brief 获取增强器描述
     */
    virtual std::string GetDescription() const = 0;
    
    /**
     * @brief 检查是否支持特定能力增强
     */
    virtual bool SupportsCapability(ReasoningCapability capability) const = 0;
    
    /**
     * @brief 执行增强
     */
    virtual EnhancementResult Enhance(const nlohmann::json& input, 
                                     ReasoningCapability capability,
                                     const ModelCapabilityConfig& model_config) = 0;
    
    /**
     * @brief 获取增强器配置
     */
    virtual nlohmann::json GetConfig() const = 0;
    
    /**
     * @brief 设置增强器配置
     */
    virtual void SetConfig(const nlohmann::json& config) = 0;
};

/**
 * @brief 推理增强引擎
 * 
 * 管理多个增强器，实现"没的给辅助有的可增益"
 */
class ReasoningEnhancerEngine {
public:
    ReasoningEnhancerEngine();
    ~ReasoningEnhancerEngine();
    
    /**
     * @brief 初始化引擎
     */
    bool Initialize();
    
    /**
     * @brief 注册模型能力配置
     */
    bool RegisterModel(const ModelCapabilityConfig& model_config);
    
    /**
     * @brief 更新模型能力配置
     */
    bool UpdateModelCapabilities(const std::string& model_id,
                                const std::map<ReasoningCapability, bool>& new_capabilities);
    
    /**
     * @brief 获取模型配置
     */
    ModelCapabilityConfig GetModelConfig(const std::string& model_id) const;
    
    /**
     * @brief 检测模型能力差距
     */
    std::vector<ReasoningCapability> DetectCapabilityGaps(const std::string& model_id) const;
    
    /**
     * @brief 执行推理增强
     * @param model_id 模型ID
     * @param input 输入数据
     * @param requested_capabilities 请求的能力列表（为空时自动检测）
     * @return 增强结果列表
     */
    std::vector<EnhancementResult> EnhanceReasoning(const std::string& model_id,
                                                   const nlohmann::json& input,
                                                   const std::vector<ReasoningCapability>& requested_capabilities = {});
    
    /**
     * @brief 执行规划分析
     * @param model_id 模型ID
     * @param task_description 任务描述
     * @param context 上下文信息
     * @return 规划分析结果
     */
    PlanningAnalysisResult PerformPlanningAnalysis(const std::string& model_id,
                                                  const std::string& task_description,
                                                  const nlohmann::json& context);
    
    /**
     * @brief 执行再规划分析（迭代优化）
     */
    PlanningAnalysisResult PerformReplanningAnalysis(const std::string& model_id,
                                                    const PlanningAnalysisResult& initial_plan,
                                                    const nlohmann::json& feedback);
    
    /**
     * @brief 切换增强开关
     * @param model_id 模型ID
     * @param capability 能力类型
     * @param enabled 是否启用增强
     */
    bool ToggleEnhancement(const std::string& model_id,
                          ReasoningCapability capability,
                          bool enabled);
    
    /**
     * @brief 设置增强策略
     */
    bool SetEnhancementStrategy(const std::string& model_id,
                               ReasoningCapability capability,
                               EnhancementStrategy strategy);
    
    /**
     * @brief 注册自定义增强器
     */
    bool RegisterEnhancer(std::unique_ptr<IReasoningEnhancer> enhancer);
    
    /**
     * @brief 获取所有支持的增强器
     */
    std::vector<std::string> GetAvailableEnhancers() const;
    
    /**
     * @brief 获取引擎状态
     */
    nlohmann::json GetEngineStatus() const;
    
    /**
     * @brief 导出增强报告
     */
    nlohmann::json ExportEnhancementReport(const std::string& model_id) const;
    
private:
    void InitializeBuiltinEnhancers();
    IReasoningEnhancer* FindEnhancerForCapability(ReasoningCapability capability) const;
    
    std::map<ReasoningCapability, EnhancementStrategy> DetermineStrategies(
        const ModelCapabilityConfig& model_config,
        const std::vector<ReasoningCapability>& requested_capabilities) const;
    
    std::vector<std::unique_ptr<IReasoningEnhancer>> enhancers_;
    std::map<std::string, ModelCapabilityConfig> model_configs_;
    std::map<ReasoningCapability, IReasoningEnhancer*> capability_enhancer_map_;
    
    mutable std::mutex mutex_;
};

/**
 * @brief 函数调用增强器
 * 
 * 为缺乏函数调用能力的模型提供辅助
 */
class FunctionCallingEnhancer : public IReasoningEnhancer {
public:
    FunctionCallingEnhancer();
    ~FunctionCallingEnhancer() override = default;
    
    std::string GetName() const override { return "函数调用增强器"; }
    std::string GetDescription() const override { return "为缺乏函数调用能力的模型提供函数调用辅助和增强"; }
    
    bool SupportsCapability(ReasoningCapability capability) const override {
        return capability == ReasoningCapability::FUNCTION_CALLING;
    }
    
    EnhancementResult Enhance(const nlohmann::json& input, 
                            ReasoningCapability capability,
                            const ModelCapabilityConfig& model_config) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct FunctionCallingConfig {
        bool auto_detect_functions = true;
        bool provide_templates = true;
        bool validate_parameters = true;
        std::vector<std::string> supported_languages = {"cpp", "python", "javascript"};
    };
    
    FunctionCallingConfig config_;
    
    nlohmann::json ExtractFunctionRequirements(const nlohmann::json& input) const;
    nlohmann::json GenerateFunctionTemplate(const nlohmann::json& requirements) const;
    bool ValidateFunctionCall(const nlohmann::json& function_call) const;
};

/**
 * @brief 联网搜索增强器
 * 
 * 为缺乏联网搜索能力的模型提供搜索辅助
 */
class WebSearchEnhancer : public IReasoningEnhancer {
public:
    WebSearchEnhancer();
    ~WebSearchEnhancer() override = default;
    
    std::string GetName() const override { return "联网搜索增强器"; }
    std::string GetDescription() const override { return "为缺乏联网搜索能力的模型提供搜索查询辅助和结果增强"; }
    
    bool SupportsCapability(ReasoningCapability capability) const override {
        return capability == ReasoningCapability::WEB_SEARCH;
    }
    
    EnhancementResult Enhance(const nlohmann::json& input, 
                            ReasoningCapability capability,
                            const ModelCapabilityConfig& model_config) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct WebSearchConfig {
        bool auto_generate_queries = true;
        bool filter_results = true;
        bool summarize_results = true;
        int max_results = 10;
        std::vector<std::string> search_engines = {"google", "bing", "duckduckgo"};
    };
    
    WebSearchConfig config_;
    
    std::vector<std::string> GenerateSearchQueries(const nlohmann::json& input) const;
    nlohmann::json FilterSearchResults(const nlohmann::json& results) const;
    std::string SummarizeSearchResults(const nlohmann::json& results) const;
};

/**
 * @brief 视觉识别增强器
 * 
 * 为缺乏视觉识别能力的模型提供图像分析辅助
 */
class VisionRecognitionEnhancer : public IReasoningEnhancer {
public:
    VisionRecognitionEnhancer();
    ~VisionRecognitionEnhancer() override = default;
    
    std::string GetName() const override { return "视觉识别增强器"; }
    std::string GetDescription() const override { return "为缺乏视觉识别能力的模型提供图像、视频内容分析辅助"; }
    
    bool SupportsCapability(ReasoningCapability capability) const override {
        return capability == ReasoningCapability::VISION_RECOGNITION;
    }
    
    EnhancementResult Enhance(const nlohmann::json& input, 
                            ReasoningCapability capability,
                            const ModelCapabilityConfig& model_config) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct VisionConfig {
        bool detect_objects = true;
        bool extract_text = true;
        bool analyze_colors = true;
        bool recognize_faces = false;
        std::vector<std::string> supported_formats = {"jpg", "png", "gif", "mp4", "avi"};
    };
    
    VisionConfig config_;
    
    nlohmann::json AnalyzeImage(const nlohmann::json& image_data) const;
    nlohmann::json ExtractVisualFeatures(const nlohmann::json& image_data) const;
    std::string GenerateVisualDescription(const nlohmann::json& analysis) const;
};

/**
 * @brief 深度思考增强器
 * 
 * 为缺乏深度思考能力的模型提供思考辅助
 */
class DeepThinkingEnhancer : public IReasoningEnhancer {
public:
    DeepThinkingEnhancer();
    ~DeepThinkingEnhancer() override = default;
    
    std::string GetName() const override { return "深度思考增强器"; }
    std::string GetDescription() const override { return "为缺乏深度思考能力的模型提供多角度分析、推理链生成辅助"; }
    
    bool SupportsCapability(ReasoningCapability capability) const override {
        return capability == ReasoningCapability::DEEP_THINKING;
    }
    
    EnhancementResult Enhance(const nlohmann::json& input, 
                            ReasoningCapability capability,
                            const ModelCapabilityConfig& model_config) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct ThinkingConfig {
        bool generate_reasoning_chains = true;
        bool consider_multiple_perspectives = true;
        bool evaluate_arguments = true;
        int max_depth = 5;
        std::vector<std::string> thinking_frameworks = {"pros_cons", "swot", "five_whys"};
    };
    
    ThinkingConfig config_;
    
    nlohmann::json GenerateReasoningChain(const nlohmann::json& input) const;
    nlohmann::json AnalyzeFromMultiplePerspectives(const nlohmann::json& input) const;
    nlohmann::json EvaluateLogicalArguments(const nlohmann::json& arguments) const;
};

/**
 * @brief 规划分析增强器
 * 
 * 提供规划分析再规划分析能力
 */
class PlanningAnalysisEnhancer : public IReasoningEnhancer {
public:
    PlanningAnalysisEnhancer();
    ~PlanningAnalysisEnhancer() override = default;
    
    std::string GetName() const override { return "规划分析增强器"; }
    std::string GetDescription() const override { return "提供规划分析、再规划分析能力，支持迭代优化"; }
    
    bool SupportsCapability(ReasoningCapability capability) const override {
        return capability == ReasoningCapability::PLANNING_ANALYSIS;
    }
    
    EnhancementResult Enhance(const nlohmann::json& input, 
                            ReasoningCapability capability,
                            const ModelCapabilityConfig& model_config) override;
    
    nlohmann::json GetConfig() const override;
    void SetConfig(const nlohmann::json& config) override;
    
private:
    struct PlanningConfig {
        bool generate_detailed_plans = true;
        bool identify_risks = true;
        bool optimize_resources = true;
        bool support_iteration = true;
        std::vector<std::string> planning_methods = {"waterfall", "agile", "critical_path"};
    };
    
    PlanningConfig config_;
    
    PlanningAnalysisResult CreatePlan(const nlohmann::json& requirements) const;
    PlanningAnalysisResult RefinePlan(const PlanningAnalysisResult& initial_plan,
                                     const nlohmann::json& feedback) const;
    nlohmann::json AnalyzePlanRisks(const PlanningAnalysisResult& plan) const;
};

} // namespace cs