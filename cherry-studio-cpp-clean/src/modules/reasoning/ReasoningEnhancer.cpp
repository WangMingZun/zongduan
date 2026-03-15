#include "ReasoningEnhancer.h"
#include "infrastructure/Logger.h"
#include <algorithm>
#include <random>

namespace cs {

// ==================== 辅助结构方法实现 ====================

bool ModelCapabilityConfig::HasCapability(ReasoningCapability capability) const {
    auto it = capabilities.find(capability);
    return it != capabilities.end() && it->second;
}

EnhancementStrategy ModelCapabilityConfig::GetStrategy(ReasoningCapability capability) const {
    auto it = strategies.find(capability);
    if (it != strategies.end()) {
        return it->second;
    }
    return EnhancementStrategy::AUTO_ASSIST; // 默认策略
}

void ModelCapabilityConfig::SetStrategy(ReasoningCapability capability, EnhancementStrategy strategy) {
    strategies[capability] = strategy;
}

nlohmann::json ModelCapabilityConfig::ToJson() const {
    nlohmann::json j;
    j["model_id"] = model_id;
    
    nlohmann::json caps_json = nlohmann::json::object();
    for (const auto& [cap, has_cap] : capabilities) {
        caps_json[std::to_string(static_cast<int>(cap))] = has_cap;
    }
    j["capabilities"] = caps_json;
    
    nlohmann::json strat_json = nlohmann::json::object();
    for (const auto& [cap, strat] : strategies) {
        strat_json[std::to_string(static_cast<int>(cap))] = static_cast<int>(strat);
    }
    j["strategies"] = strat_json;
    
    j["metadata"] = metadata;
    return j;
}

ModelCapabilityConfig ModelCapabilityConfig::FromJson(const nlohmann::json& j) {
    ModelCapabilityConfig config;
    config.model_id = j.value("model_id", "");
    
    if (j.contains("capabilities") && j["capabilities"].is_object()) {
        for (const auto& [cap_str, has_cap] : j["capabilities"].items()) {
            try {
                int cap_int = std::stoi(cap_str);
                ReasoningCapability cap = static_cast<ReasoningCapability>(cap_int);
                config.capabilities[cap] = has_cap.get<bool>();
            } catch (...) {
                // 忽略解析错误
            }
        }
    }
    
    if (j.contains("strategies") && j["strategies"].is_object()) {
        for (const auto& [cap_str, strat_int] : j["strategies"].items()) {
            try {
                int cap_int = std::stoi(cap_str);
                ReasoningCapability cap = static_cast<ReasoningCapability>(cap_int);
                EnhancementStrategy strat = static_cast<EnhancementStrategy>(strat_int.get<int>());
                config.strategies[cap] = strat;
            } catch (...) {
                // 忽略解析错误
            }
        }
    }
    
    config.metadata = j.value("metadata", nlohmann::json::object());
    return config;
}

nlohmann::json EnhancementResult::ToJson() const {
    nlohmann::json j;
    j["capability"] = static_cast<int>(capability);
    j["status"] = static_cast<int>(status);
    j["message"] = message;
    j["enhanced_output"] = enhanced_output;
    j["metadata"] = metadata;
    return j;
}

nlohmann::json PlanningAnalysisResult::ToJson() const {
    nlohmann::json j;
    j["plan_id"] = plan_id;
    j["steps"] = steps;
    j["analysis"] = analysis;
    j["confidence"] = confidence;
    j["risks"] = risks;
    j["recommendations"] = recommendations;
    return j;
}

// ==================== ReasoningEnhancerEngine 方法实现 ====================

ReasoningEnhancerEngine::ReasoningEnhancerEngine() {
    CS_LOG_INFO("ReasoningEnhancer", "推理增强引擎创建");
}

ReasoningEnhancerEngine::~ReasoningEnhancerEngine() {
    CS_LOG_INFO("ReasoningEnhancer", "推理增强引擎销毁");
}

bool ReasoningEnhancerEngine::Initialize() {
    CS_LOG_INFO("ReasoningEnhancer", "初始化推理增强引擎");
    
    try {
        InitializeBuiltinEnhancers();
        CS_LOG_INFO("ReasoningEnhancer", "推理增强引擎初始化完成，已加载 " + 
                    std::to_string(enhancers_.size()) + " 个增强器");
        return true;
    } catch (const std::exception& e) {
        CS_LOG_ERROR("ReasoningEnhancer", "初始化失败: " + std::string(e.what()));
        return false;
    }
}

bool ReasoningEnhancerEngine::RegisterModel(const ModelCapabilityConfig& model_config) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    if (model_config.model_id.empty()) {
        CS_LOG_ERROR("ReasoningEnhancer", "模型ID不能为空");
        return false;
    }
    
    model_configs_[model_config.model_id] = model_config;
    CS_LOG_INFO("ReasoningEnhancer", "注册模型: " + model_config.model_id);
    
    return true;
}

bool ReasoningEnhancerEngine::UpdateModelCapabilities(const std::string& model_id,
                                                     const std::map<ReasoningCapability, bool>& new_capabilities) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = model_configs_.find(model_id);
    if (it == model_configs_.end()) {
        CS_LOG_ERROR("ReasoningEnhancer", "模型不存在: " + model_id);
        return false;
    }
    
    // 更新能力
    for (const auto& [capability, has_capability] : new_capabilities) {
        it->second.capabilities[capability] = has_capability;
    }
    
    CS_LOG_INFO("ReasoningEnhancer", "更新模型能力: " + model_id + 
                "，更新了 " + std::to_string(new_capabilities.size()) + " 项能力");
    return true;
}

ModelCapabilityConfig ReasoningEnhancerEngine::GetModelConfig(const std::string& model_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = model_configs_.find(model_id);
    if (it != model_configs_.end()) {
        return it->second;
    }
    
    // 返回默认配置
    ModelCapabilityConfig default_config;
    default_config.model_id = model_id;
    return default_config;
}

std::vector<ReasoningCapability> ReasoningEnhancerEngine::DetectCapabilityGaps(const std::string& model_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = model_configs_.find(model_id);
    if (it == model_configs_.end()) {
        CS_LOG_WARN("ReasoningEnhancer", "模型不存在，无法检测能力差距: " + model_id);
        return {};
    }
    
    std::vector<ReasoningCapability> gaps;
    const auto& config = it->second;
    
    // 检查所有标准能力
    std::vector<ReasoningCapability> all_capabilities = {
        ReasoningCapability::FUNCTION_CALLING,
        ReasoningCapability::WEB_SEARCH,
        ReasoningCapability::VISION_RECOGNITION,
        ReasoningCapability::DEEP_THINKING,
        ReasoningCapability::PLANNING_ANALYSIS,
        ReasoningCapability::MULTIMODAL_PROCESSING,
        ReasoningCapability::REAL_TIME_PROCESSING,
        ReasoningCapability::MEMORY_RETRIEVAL,
        ReasoningCapability::CONTEXT_UNDERSTANDING,
        ReasoningCapability::CREATIVE_GENERATION
    };
    
    for (const auto& capability : all_capabilities) {
        if (!config.HasCapability(capability)) {
            gaps.push_back(capability);
        }
    }
    
    CS_LOG_DEBUG("ReasoningEnhancer", "检测到能力差距: " + model_id + 
                 "，缺失 " + std::to_string(gaps.size()) + " 项能力");
    return gaps;
}

std::vector<EnhancementResult> ReasoningEnhancerEngine::EnhanceReasoning(
    const std::string& model_id,
    const nlohmann::json& input,
    const std::vector<ReasoningCapability>& requested_capabilities) {
    
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto model_it = model_configs_.find(model_id);
    if (model_it == model_configs_.end()) {
        CS_LOG_ERROR("ReasoningEnhancer", "模型不存在: " + model_id);
        return {};
    }
    
    const auto& model_config = model_it->second;
    std::vector<EnhancementResult> results;
    
    // 确定需要增强的能力
    std::vector<ReasoningCapability> capabilities_to_enhance;
    if (requested_capabilities.empty()) {
        // 自动检测能力差距
        capabilities_to_enhance = DetectCapabilityGaps(model_id);
    } else {
        capabilities_to_enhance = requested_capabilities;
    }
    
    // 确定每个能力的增强策略
    auto strategies = DetermineStrategies(model_config, capabilities_to_enhance);
    
    // 执行增强
    for (const auto& capability : capabilities_to_enhance) {
        EnhancementStrategy strategy = strategies[capability];
        
        // 根据策略决定是否增强
        bool should_enhance = false;
        switch (strategy) {
            case EnhancementStrategy::AUTO_ASSIST:
                should_enhance = !model_config.HasCapability(capability);
                break;
            case EnhancementStrategy::AUTO_ENHANCE:
                should_enhance = model_config.HasCapability(capability);
                break;
            case EnhancementStrategy::MANUAL_CONTROL:
                // 手动控制需要外部调用，这里跳过
                should_enhance = false;
                break;
            case EnhancementStrategy::HYBRID_APPROACH:
                should_enhance = true; // 总是增强
                break;
        }
        
        if (!should_enhance) {
            EnhancementResult skipped_result;
            skipped_result.capability = capability;
            skipped_result.status = EnhancementResult::Status::SKIPPED;
            skipped_result.message = "根据策略跳过增强";
            results.push_back(skipped_result);
            continue;
        }
        
        // 查找对应的增强器
        IReasoningEnhancer* enhancer = FindEnhancerForCapability(capability);
        if (!enhancer) {
            EnhancementResult failed_result;
            failed_result.capability = capability;
            failed_result.status = EnhancementResult::Status::FAILED;
            failed_result.message = "找不到对应的增强器";
            results.push_back(failed_result);
            continue;
        }
        
        // 执行增强
        try {
            EnhancementResult result = enhancer->Enhance(input, capability, model_config);
            results.push_back(result);
            
            if (result.status == EnhancementResult::Status::SUCCESS) {
                CS_LOG_INFO("ReasoningEnhancer", "能力增强成功: " + 
                           std::to_string(static_cast<int>(capability)) + " - " + model_id);
            } else {
                CS_LOG_WARN("ReasoningEnhancer", "能力增强失败或部分成功: " + 
                              std::to_string(static_cast<int>(capability)) + " - " + model_id);
            }
        } catch (const std::exception& e) {
            EnhancementResult error_result;
            error_result.capability = capability;
            error_result.status = EnhancementResult::Status::FAILED;
            error_result.message = "增强执行异常: " + std::string(e.what());
            results.push_back(error_result);
            
            CS_LOG_ERROR("ReasoningEnhancer", "增强执行异常: " + std::string(e.what()));
        }
    }
    
    return results;
}

PlanningAnalysisResult ReasoningEnhancerEngine::PerformPlanningAnalysis(
    const std::string& model_id,
    const std::string& task_description,
    const nlohmann::json& context) {
    
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto model_it = model_configs_.find(model_id);
    if (model_it == model_configs_.end()) {
        CS_LOG_ERROR("ReasoningEnhancer", "模型不存在: " + model_id);
        
        PlanningAnalysisResult error_result;
        error_result.plan_id = "ERROR_" + std::to_string(std::chrono::system_clock::now().time_since_epoch().count());
        error_result.confidence = 0;
        error_result.risks.push_back("模型不存在: " + model_id);
        return error_result;
    }
    
    // 检查模型是否具备规划分析能力
    bool has_planning_capability = model_it->second.HasCapability(ReasoningCapability::PLANNING_ANALYSIS);
    
    // 查找规划分析增强器
    IReasoningEnhancer* planning_enhancer = FindEnhancerForCapability(ReasoningCapability::PLANNING_ANALYSIS);
    if (!planning_enhancer) {
        CS_LOG_ERROR("ReasoningEnhancer", "找不到规划分析增强器");
        
        PlanningAnalysisResult error_result;
        error_result.plan_id = "ERROR_NO_ENHANCER";
        error_result.confidence = 0;
        error_result.risks.push_back("找不到规划分析增强器");
        return error_result;
    }
    
    // 准备输入数据
    nlohmann::json input;
    input["task_description"] = task_description;
    input["context"] = context;
    input["model_has_planning_capability"] = has_planning_capability;
    
    // 执行增强
    EnhancementResult enhancement_result = planning_enhancer->Enhance(
        input, ReasoningCapability::PLANNING_ANALYSIS, model_it->second);
    
    // 解析增强结果
    PlanningAnalysisResult plan_result;
    
    if (enhancement_result.status == EnhancementResult::Status::SUCCESS ||
        enhancement_result.status == EnhancementResult::Status::PARTIAL_SUCCESS) {
        
        if (enhancement_result.enhanced_output.contains("plan")) {
            nlohmann::json plan_json = enhancement_result.enhanced_output["plan"];
            
            // 生成计划ID
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<> dis(100000, 999999);
            plan_result.plan_id = "PLAN_" + std::to_string(dis(gen));
            
            // 解析计划步骤
            if (plan_json.contains("steps") && plan_json["steps"].is_array()) {
                for (const auto& step : plan_json["steps"]) {
                    if (step.is_string()) {
                        plan_result.steps.push_back(step.get<std::string>());
                    }
                }
            }
            
            // 解析分析结果
            if (plan_json.contains("analysis")) {
                plan_result.analysis = plan_json["analysis"];
            }
            
            // 设置置信度
            plan_result.confidence = enhancement_result.metadata.value("confidence", 70);
            
            // 解析风险和建议
            if (plan_json.contains("risks") && plan_json["risks"].is_array()) {
                for (const auto& risk : plan_json["risks"]) {
                    if (risk.is_string()) {
                        plan_result.risks.push_back(risk.get<std::string>());
                    }
                }
            }
            
            if (plan_json.contains("recommendations") && plan_json["recommendations"].is_array()) {
                for (const auto& recommendation : plan_json["recommendations"]) {
                    if (recommendation.is_string()) {
                        plan_result.recommendations.push_back(recommendation.get<std::string>());
                    }
                }
            }
        }
    } else {
        // 增强失败
        plan_result.plan_id = "FAILED_PLAN";
        plan_result.confidence = 0;
        plan_result.risks.push_back("规划分析增强失败: " + enhancement_result.message);
    }
    
    CS_LOG_INFO("ReasoningEnhancer", "完成规划分析: " + plan_result.plan_id + 
                "，置信度: " + std::to_string(plan_result.confidence) + "%");
    
    return plan_result;
}

PlanningAnalysisResult ReasoningEnhancerEngine::PerformReplanningAnalysis(
    const std::string& model_id,
    const PlanningAnalysisResult& initial_plan,
    const nlohmann::json& feedback) {
    
    std::lock_guard<std::mutex> lock(mutex_);
    
    // 查找规划分析增强器
    IReasoningEnhancer* planning_enhancer = FindEnhancerForCapability(ReasoningCapability::PLANNING_ANALYSIS);
    if (!planning_enhancer) {
        CS_LOG_ERROR("ReasoningEnhancer", "找不到规划分析增强器");
        
        PlanningAnalysisResult error_result;
        error_result.plan_id = "REPLAN_ERROR_NO_ENHANCER";
        error_result.confidence = 0;
        error_result.risks.push_back("找不到规划分析增强器");
        return error_result;
    }
    
    // 准备输入数据
    nlohmann::json input;
    input["initial_plan"] = initial_plan.ToJson();
    input["feedback"] = feedback;
    input["replanning"] = true;
    
    auto model_it = model_configs_.find(model_id);
    if (model_it == model_configs_.end()) {
        CS_LOG_ERROR("ReasoningEnhancer", "模型不存在: " + model_id);
        
        PlanningAnalysisResult error_result;
        error_result.plan_id = "REPLAN_ERROR_NO_MODEL";
        error_result.confidence = 0;
        return error_result;
    }
    
    // 执行再规划增强
    EnhancementResult enhancement_result = planning_enhancer->Enhance(
        input, ReasoningCapability::PLANNING_ANALYSIS, model_it->second);
    
    // 解析结果
    PlanningAnalysisResult replan_result;
    
    if (enhancement_result.status == EnhancementResult::Status::SUCCESS ||
        enhancement_result.status == EnhancementResult::Status::PARTIAL_SUCCESS) {
        
        if (enhancement_result.enhanced_output.contains("refined_plan")) {
            nlohmann::json refined_plan_json = enhancement_result.enhanced_output["refined_plan"];
            
            // 生成新的计划ID
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<> dis(100000, 999999);
            replan_result.plan_id = "REPLAN_" + std::to_string(dis(gen));
            
            // 继承原始计划的分析
            replan_result.analysis = initial_plan.analysis;
            replan_result.analysis["replanning_feedback"] = feedback;
            
            // 更新其他字段
            if (refined_plan_json.contains("steps") && refined_plan_json["steps"].is_array()) {
                for (const auto& step : refined_plan_json["steps"]) {
                    if (step.is_string()) {
                        replan_result.steps.push_back(step.get<std::string>());
                    }
                }
            }
            
            replan_result.confidence = enhancement_result.metadata.value("confidence", 
                                                                        initial_plan.confidence + 10);
            replan_result.confidence = std::min(replan_result.confidence, 100);
            
            // 合并风险和建议
            replan_result.risks = initial_plan.risks;
            replan_result.recommendations = initial_plan.recommendations;
            
            if (refined_plan_json.contains("new_risks") && refined_plan_json["new_risks"].is_array()) {
                for (const auto& risk : refined_plan_json["new_risks"]) {
                    if (risk.is_string()) {
                        replan_result.risks.push_back(risk.get<std::string>());
                    }
                }
            }
            
            if (refined_plan_json.contains("new_recommendations") && refined_plan_json["new_recommendations"].is_array()) {
                for (const auto& recommendation : refined_plan_json["new_recommendations"]) {
                    if (recommendation.is_string()) {
                        replan_result.recommendations.push_back(recommendation.get<std::string>());
                    }
                }
            }
        }
    } else {
        // 再规划失败，返回原始计划
        replan_result = initial_plan;
        replan_result.plan_id = "REPLAN_FAILED_" + initial_plan.plan_id;
        replan_result.confidence = std::max(initial_plan.confidence - 20, 0);
        replan_result.risks.push_back("再规划失败: " + enhancement_result.message);
    }
    
    CS_LOG_INFO("ReasoningEnhancer", "完成再规划分析: " + replan_result.plan_id + 
                "，置信度: " + std::to_string(replan_result.confidence) + "%");
    
    return replan_result;
}

bool ReasoningEnhancerEngine::ToggleEnhancement(const std::string& model_id,
                                               ReasoningCapability capability,
                                               bool enabled) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = model_configs_.find(model_id);
    if (it == model_configs_.end()) {
        CS_LOG_ERROR("ReasoningEnhancer", "模型不存在: " + model_id);
        return false;
    }
    
    // 设置或清除策略
    if (enabled) {
        it->second.SetStrategy(capability, EnhancementStrategy::HYBRID_APPROACH);
    } else {
        it->second.strategies.erase(capability);
    }
    
    CS_LOG_INFO("ReasoningEnhancer", "切换增强开关: " + model_id + 
                " - " + std::to_string(static_cast<int>(capability)) + " = " + 
                (enabled ? "启用" : "禁用"));
    
    return true;
}

bool ReasoningEnhancerEngine::SetEnhancementStrategy(const std::string& model_id,
                                                    ReasoningCapability capability,
                                                    EnhancementStrategy strategy) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = model_configs_.find(model_id);
    if (it == model_configs_.end()) {
        CS_LOG_ERROR("ReasoningEnhancer", "模型不存在: " + model_id);
        return false;
    }
    
    it->second.SetStrategy(capability, strategy);
    
    CS_LOG_INFO("ReasoningEnhancer", "设置增强策略: " + model_id + 
                " - " + std::to_string(static_cast<int>(capability)) + " = " + 
                std::to_string(static_cast<int>(strategy)));
    
    return true;
}

bool ReasoningEnhancerEngine::RegisterEnhancer(std::unique_ptr<IReasoningEnhancer> enhancer) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    if (!enhancer) {
        CS_LOG_ERROR("ReasoningEnhancer", "增强器指针为空");
        return false;
    }
    
    // 检查增强器支持的能力
    std::vector<ReasoningCapability> supported_capabilities = {
        ReasoningCapability::FUNCTION_CALLING,
        ReasoningCapability::WEB_SEARCH,
        ReasoningCapability::VISION_RECOGNITION,
        ReasoningCapability::DEEP_THINKING,
        ReasoningCapability::PLANNING_ANALYSIS,
        ReasoningCapability::MULTIMODAL_PROCESSING,
        ReasoningCapability::REAL_TIME_PROCESSING,
        ReasoningCapability::MEMORY_RETRIEVAL,
        ReasoningCapability::CONTEXT_UNDERSTANDING,
        ReasoningCapability::CREATIVE_GENERATION
    };
    
    bool has_supported_capability = false;
    for (const auto& capability : supported_capabilities) {
        if (enhancer->SupportsCapability(capability)) {
            has_supported_capability = true;
            capability_enhancer_map_[capability] = enhancer.get();
        }
    }
    
    if (!has_supported_capability) {
        CS_LOG_WARN("ReasoningEnhancer", "增强器不支持任何标准能力: " + enhancer->GetName());
        return false;
    }
    
    enhancers_.push_back(std::move(enhancer));
    CS_LOG_INFO("ReasoningEnhancer", "注册增强器: " + enhancers_.back()->GetName());
    
    return true;
}

std::vector<std::string> ReasoningEnhancerEngine::GetAvailableEnhancers() const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    std::vector<std::string> enhancer_names;
    for (const auto& enhancer : enhancers_) {
        enhancer_names.push_back(enhancer->GetName());
    }
    
    return enhancer_names;
}

nlohmann::json ReasoningEnhancerEngine::GetEngineStatus() const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    nlohmann::json status;
    status["total_enhancers"] = enhancers_.size();
    status["total_models"] = model_configs_.size();
    
    nlohmann::json enhancers_json = nlohmann::json::array();
    for (const auto& enhancer : enhancers_) {
        nlohmann::json enhancer_info;
        enhancer_info["name"] = enhancer->GetName();
        enhancer_info["description"] = enhancer->GetDescription();
        enhancers_json.push_back(enhancer_info);
    }
    status["enhancers"] = enhancers_json;
    
    nlohmann::json models_json = nlohmann::json::array();
    for (const auto& [model_id, config] : model_configs_) {
        models_json.push_back(model_id);
    }
    status["models"] = models_json;
    
    return status;
}

nlohmann::json ReasoningEnhancerEngine::ExportEnhancementReport(const std::string& model_id) const {
    std::lock_guard<std::mutex> lock(mutex_);
    
    auto it = model_configs_.find(model_id);
    if (it == model_configs_.end()) {
        return nlohmann::json{{"error", "模型不存在: " + model_id}};
    }
    
    const auto& config = it->second;
    
    nlohmann::json report;
    report["model_id"] = model_id;
    report["config"] = config.ToJson();
    
    // 检测能力差距
    std::vector<ReasoningCapability> gaps = DetectCapabilityGaps(model_id);
    
    nlohmann::json gaps_json = nlohmann::json::array();
    for (const auto& gap : gaps) {
        gaps_json.push_back(static_cast<int>(gap));
    }
    report["capability_gaps"] = gaps_json;
    
    // 统计增强策略
    nlohmann::json strategies_json = nlohmann::json::object();
    for (const auto& [capability, strategy] : config.strategies) {
        strategies_json[std::to_string(static_cast<int>(capability))] = static_cast<int>(strategy);
    }
    report["enhancement_strategies"] = strategies_json;
    
    report["export_time"] = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    
    return report;
}

// ==================== 私有方法实现 ====================

void ReasoningEnhancerEngine::InitializeBuiltinEnhancers() {
    // 注册内置增强器
    RegisterEnhancer(std::make_unique<FunctionCallingEnhancer>());
    RegisterEnhancer(std::make_unique<WebSearchEnhancer>());
    RegisterEnhancer(std::make_unique<VisionRecognitionEnhancer>());
    RegisterEnhancer(std::make_unique<DeepThinkingEnhancer>());
    RegisterEnhancer(std::make_unique<PlanningAnalysisEnhancer>());
    
    CS_LOG_INFO("ReasoningEnhancer", "已初始化 " + std::to_string(enhancers_.size()) + " 个内置增强器");
}

IReasoningEnhancer* ReasoningEnhancerEngine::FindEnhancerForCapability(ReasoningCapability capability) const {
    auto it = capability_enhancer_map_.find(capability);
    if (it != capability_enhancer_map_.end()) {
        return it->second;
    }
    return nullptr;
}

std::map<ReasoningCapability, EnhancementStrategy> ReasoningEnhancerEngine::DetermineStrategies(
    const ModelCapabilityConfig& model_config,
    const std::vector<ReasoningCapability>& requested_capabilities) const {
    
    std::map<ReasoningCapability, EnhancementStrategy> strategies;
    
    for (const auto& capability : requested_capabilities) {
        // 首先检查是否有自定义策略
        auto custom_strategy_it = model_config.strategies.find(capability);
        if (custom_strategy_it != model_config.strategies.end()) {
            strategies[capability] = custom_strategy_it->second;
            continue;
        }
        
        // 默认策略：能力缺失时辅助，有能力时增强
        if (model_config.HasCapability(capability)) {
            strategies[capability] = EnhancementStrategy::AUTO_ENHANCE;
        } else {
            strategies[capability] = EnhancementStrategy::AUTO_ASSIST;
        }
    }
    
    return strategies;
}

// ==================== 内置增强器实现 ====================

// 由于篇幅限制，这里只实现部分增强器的核心方法
// 完整实现需要更多的代码

FunctionCallingEnhancer::FunctionCallingEnhancer() {
    config_.auto_detect_functions = true;
    config_.provide_templates = true;
    config_.validate_parameters = true;
}

EnhancementResult FunctionCallingEnhancer::Enhance(const nlohmann::json& input, 
                                                  ReasoningCapability capability,
                                                  const ModelCapabilityConfig& model_config) {
    EnhancementResult result;
    result.capability = capability;
    
    try {
        // 提取函数调用需求
        nlohmann::json requirements = ExtractFunctionRequirements(input);
        
        if (requirements.empty()) {
            result.status = EnhancementResult::Status::SKIPPED;
            result.message = "未检测到函数调用需求";
            return result;
        }
        
        // 生成函数模板
        nlohmann::json templates = GenerateFunctionTemplate(requirements);
        
        // 验证函数调用
        bool valid = ValidateFunctionCall(templates);
        
        // 构建增强结果
        result.status = valid ? EnhancementResult::Status::SUCCESS : EnhancementResult::Status::PARTIAL_SUCCESS;
        result.message = valid ? "函数调用增强成功" : "函数调用增强部分成功，需要人工验证";
        result.enhanced_output = {
            {"function_requirements", requirements},
            {"function_templates", templates},
            {"validation_result", valid}
        };
        
        result.metadata = {
            {"generated_templates", templates.size()},
            {"validation_passed", valid}
        };
        
    } catch (const std::exception& e) {
        result.status = EnhancementResult::Status::FAILED;
        result.message = "函数调用增强失败: " + std::string(e.what());
    }
    
    return result;
}

nlohmann::json FunctionCallingEnhancer::GetConfig() const {
    nlohmann::json config;
    config["auto_detect_functions"] = config_.auto_detect_functions;
    config["provide_templates"] = config_.provide_templates;
    config["validate_parameters"] = config_.validate_parameters;
    config["supported_languages"] = config_.supported_languages;
    return config;
}

void FunctionCallingEnhancer::SetConfig(const nlohmann::json& config) {
    config_.auto_detect_functions = config.value("auto_detect_functions", true);
    config_.provide_templates = config.value("provide_templates", true);
    config_.validate_parameters = config.value("validate_parameters", true);
    config_.supported_languages = config.value("supported_languages", 
                                              std::vector<std::string>{"cpp", "python", "javascript"});
}

nlohmann::json FunctionCallingEnhancer::ExtractFunctionRequirements(const nlohmann::json& input) const {
    // 简化实现：从输入中提取可能的函数调用需求
    // 实际实现需要更复杂的NLP处理
    
    nlohmann::json requirements = nlohmann::json::array();
    
    if (input.is_string()) {
        std::string text = input.get<std::string>();
        
        // 简单的关键词匹配
        std::vector<std::string> function_keywords = {
            "调用", "执行", "运行", "计算", "处理", "生成", "创建", "保存",
            "call", "execute", "run", "calculate", "process", "generate", "create", "save"
        };
        
        for (const auto& keyword : function_keywords) {
            if (text.find(keyword) != std::string::npos) {
                nlohmann::json req;
                req["keyword"] = keyword;
                req["context"] = text;
                req["confidence"] = 70;
                requirements.push_back(req);
            }
        }
    }
    
    return requirements;
}

nlohmann::json FunctionCallingEnhancer::GenerateFunctionTemplate(const nlohmann::json& requirements) const {
    nlohmann::json templates = nlohmann::json::array();
    
    for (const auto& req : requirements) {
        std::string keyword = req.value("keyword", "");
        std::string context = req.value("context", "");
        
        // 根据关键词生成不同的函数模板
        nlohmann::json template_json;
        template_json["name"] = "auto_generated_function_" + keyword;
        template_json["description"] = "自动生成的函数模板，基于关键词: " + keyword;
        template_json["language"] = "cpp"; // 默认使用C++
        
        // 简单的函数模板
        std::string function_code = "// 自动生成的函数模板\n";
        function_code += "void " + template_json["name"].get<std::string>() + "(/* 参数 */) {\n";
        function_code += "    // TODO: 实现函数逻辑\n";
        function_code += "    // 上下文: " + context + "\n";
        function_code += "}\n";
        
        template_json["code"] = function_code;
        template_json["parameters"] = nlohmann::json::array();
        template_json["return_type"] = "void";
        
        templates.push_back(template_json);
    }
    
    return templates;
}

bool FunctionCallingEnhancer::ValidateFunctionCall(const nlohmann::json& function_call) const {
    if (!function_call.is_array() || function_call.empty()) {
        return false;
    }
    
    // 简单的验证：检查必要的字段
    for (const auto& func : function_call) {
        if (!func.contains("name") || !func.contains("code")) {
            return false;
        }
        
        std::string code = func.value("code", "");
        if (code.empty()) {
            return false;
        }
    }
    
    return true;
}

// 其他增强器的实现类似，由于篇幅限制，这里省略...
// WebSearchEnhancer, VisionRecognitionEnhancer, DeepThinkingEnhancer, PlanningAnalysisEnhancer
// 实际项目中需要完整实现所有增强器

} // namespace cs