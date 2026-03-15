#pragma once
/**
 * @file SkillBase.h
 * @brief 技能基类 - 提供 ISkill 接口的默认实现
 * 
 * 提供了技能通用的功能实现，子类只需关注核心业务逻辑
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-12
 */

#include "infrastructure/skills/ISkill.h"
#include <atomic>
#include <chrono>

namespace cs {

/**
 * @brief 技能基类实现
 * 
 * 提供了：
 * - 生命周期管理（初始化/关闭状态跟踪）
 * - 执行时间统计
 * - 日志记录
 * - 错误处理
 * - 性能监控
 */
class SkillBase : public ISkill {
protected:
    // 基本信息
    std::string id_;                      // 技能 ID
    std::string name_;                    // 技能名称
    std::string description_;             // 技能描述
    std::string version_;                 // 版本号
    
    // 状态管理
    std::atomic<bool> initialized_{false};   // 是否已初始化
    std::atomic<bool> available_{true};      // 是否可用
    
    // 配置信息
    SkillConfig config_;                  // 技能配置
    
    // 性能统计
    std::atomic<int64_t> total_executions_{0};        // 总执行次数
    std::atomic<int64_t> successful_executions_{0};   // 成功执行次数
    std::atomic<int64_t> failed_executions_{0};       // 失败执行次数
    std::atomic<int64_t> total_execution_time_ms_{0}; // 总执行时间
    
public:
    /**
     * @brief 构造函数
     * @param id 技能 ID
     * @param name 技能名称
     * @param description 技能描述
     * @param version 版本号
     */
    SkillBase(const std::string& id,
              const std::string& name,
              const std::string& description = "",
              const std::string& version = "1.0.0")
        : id_(id)
        , name_(name)
        , description_(description)
        , version_(version) {}
    
    virtual ~SkillBase() {
        if (initialized_) {
            Shutdown();
        }
    }
    
    // ==================== ISkill 接口实现 ====================
    
    std::string GetId() const override {
        return id_;
    }
    
    std::string GetName() const override {
        return name_;
    }
    
    std::string GetDescription() const override {
        return description_;
    }
    
    std::string GetVersion() const override {
        return version_;
    }
    
    Result<void> Initialize(const SkillConfig& config) override {
        try {
            CS_LOG_INFO("Skill", "Initializing " + id_ + " v" + version_);
            
            // 保存配置
            config_ = config;
            
            // 调用子类的初始化逻辑
            auto result = OnInitialize(config);
            
            if (result.IsSuccess()) {
                initialized_ = true;
                CS_LOG_INFO("Skill", id_ + " initialized successfully");
            } else {
                CS_LOG_ERROR("Skill", id_ + " initialization failed: " + 
                            result.GetErrorMessage());
                available_ = false;
            }
            
            return result;
            
        } catch (const std::exception& ex) {
            CS_LOG_ERROR("Skill", id_ + " initialization exception: " + 
                        std::string(ex.what()));
            available_ = false;
            return Result<void>::Error(std::string(ex.what()));
        }
    }
    
    Result<SkillResult> Execute(const SkillInput& input,
                                const SkillContext& context) override {
        // 检查状态
        if (!initialized_) {
            CS_LOG_WARN("Skill", id_ + " not initialized");
            return Result<SkillResult>::Error("Skill not initialized: " + id_);
        }
        
        if (!available_) {
            CS_LOG_WARN("Skill", id_ + " is not available");
            return Result<SkillResult>::Error("Skill not available: " + id_);
        }
        
        // 检查超时
        auto start_time = std::chrono::steady_clock::now();
        
        try {
            // 验证输入
            auto validate_result = ValidateInput(input, context);
            if (!validate_result.IsSuccess()) {
                RecordExecution(false, 0);
                return Result<SkillResult>::Error(validate_result.GetErrorMessage());
            }
            
            // 执行具体的业务逻辑
            auto result = OnExecute(input, context);
            
            // 计算执行时间
            auto end_time = std::chrono::steady_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
                end_time - start_time).count();
            
            // 记录执行统计
            RecordExecution(result.IsSuccess(), duration);
            
            // 设置执行时间到结果中
            if (result.IsSuccess()) {
                auto skill_result = result.GetValue();
                // 这里需要 const_cast，因为 SkillResult 不是 const 正确的
                // 更好的设计是在 SkillResult 中添加 mutable 方法
                const_cast<SkillResult&>(skill_result).SetExecutionTimeMs(duration);
                return Result<SkillResult>::Success(skill_result);
            }
            
            return result;
            
        } catch (const std::exception& ex) {
            CS_LOG_ERROR("Skill", id_ + " execution exception: " + 
                        std::string(ex.what()));
            
            auto end_time = std::chrono::steady_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
                end_time - start_time).count();
            
            RecordExecution(false, duration);
            return Result<SkillResult>::Error(std::string(ex.what()));
        }
    }
    
    std::future<Result<SkillResult>> ExecuteAsync(
        const SkillInput& input,
        const SkillContext& context) override {
        
        return std::async(std::launch::async, [this, &input, &context]() {
            return Execute(input, context);
        });
    }
    
    Result<void> Shutdown() override {
        try {
            CS_LOG_INFO("Skill", "Shutting down " + id_);
            
            // 调用子类的关闭逻辑
            auto result = OnShutdown();
            
            if (result.IsSuccess()) {
                initialized_ = false;
                CS_LOG_INFO("Skill", id_ + " shutdown successfully");
            }
            
            return result;
            
        } catch (const std::exception& ex) {
            CS_LOG_ERROR("Skill", id_ + " shutdown exception: " + 
                        std::string(ex.what()));
            return Result<void>::Error(std::string(ex.what()));
        }
    }
    
    bool IsAvailable() const override {
        return available_.load();
    }
    
    nlohmann::json GetMetadata() const override {
        nlohmann::json meta = ISkill::GetMetadata();
        
        // 添加额外元数据
        meta["initialized"] = initialized_.load();
        meta["available"] = available_.load();
        meta["statistics"] = GetStatisticsJson();
        
        return meta;
    }
    
    // ==================== 统计信息接口 ====================
    
    /**
     * @brief 获取执行统计信息
     */
    struct Statistics {
        int64_t total_executions = 0;
        int64_t successful_executions = 0;
        int64_t failed_executions = 0;
        int64_t total_execution_time_ms = 0;
        
        double GetSuccessRate() const {
            if (total_executions == 0) return 0.0;
            return static_cast<double>(successful_executions) / total_executions;
        }
        
        int64_t GetAverageExecutionTimeMs() const {
            if (total_executions == 0) return 0;
            return total_execution_time_ms / total_executions;
        }
    };
    
    Statistics GetStatistics() const {
        return Statistics{
            .total_executions = total_executions_.load(),
            .successful_executions = successful_executions_.load(),
            .failed_executions = failed_executions_.load(),
            .total_execution_time_ms = total_execution_time_ms_.load()
        };
    }
    
    nlohmann::json GetStatisticsJson() const {
        auto stats = GetStatistics();
        nlohmann::json j;
        j["total_executions"] = stats.total_executions;
        j["successful_executions"] = stats.successful_executions;
        j["failed_executions"] = stats.failed_executions;
        j["success_rate"] = stats.GetSuccessRate();
        j["average_execution_time_ms"] = stats.GetAverageExecutionTimeMs();
        j["total_execution_time_ms"] = stats.total_execution_time_ms;
        return j;
    }
    
protected:
    // ==================== 子类扩展点 ====================
    
    /**
     * @brief 初始化时的回调函数
     * 
     * 子类可以重写此方法进行自定义初始化
     * 默认实现什么也不做
     */
    virtual Result<void> OnInitialize(const SkillConfig& config) {
        (void)config;  // 避免未使用参数警告
        return Result<void>::Success();
    }
    
    /**
     * @brief 执行具体业务逻辑
     * 
     * 子类必须实现此方法
     */
    virtual Result<SkillResult> OnExecute(const SkillInput& input,
                                          const SkillContext& context) = 0;
    
    /**
     * @brief 关闭时的回调函数
     * 
     * 子类可以重写此方法进行自定义清理
     * 默认实现什么也不做
     */
    virtual Result<void> OnShutdown() {
        return Result<void>::Success();
    }
    
    /**
     * @brief 验证输入参数
     * 
     * 子类可以重写此方法进行自定义验证
     * 默认实现总是成功
     */
    virtual Result<void> ValidateInput(const SkillInput& input,
                                       const SkillContext& context) {
        (void)input;    // 避免未使用参数警告
        (void)context;  // 避免未使用参数警告
        return Result<void>::Success();
    }
    
    /**
     * @brief 记录执行统计
     */
    void RecordExecution(bool success, int64_t duration_ms) {
        total_executions_++;
        total_execution_time_ms_ += duration_ms;
        
        if (success) {
            successful_executions_++;
        } else {
            failed_executions_++;
        }
        
        // 日志记录（仅当失败时）
        if (!success) {
            CS_LOG_WARN("Skill", 
                id_ + " execution failed after " + 
                std::to_string(duration_ms) + "ms");
        }
    }
    
    /**
     * @brief 设置技能可用性
     * 
     * 可以在运行时动态调整
     */
    void SetAvailable(bool available) {
        available_ = available;
        if (!available) {
            CS_LOG_WARN("Skill", id_ + " marked as unavailable");
        }
    }
    
    /**
     * @brief 获取配置信息
     */
    const SkillConfig& GetConfig() const {
        return config_;
    }
    
    /**
     * @brief 检查是否已初始化
     */
    bool IsInitialized() const {
        return initialized_.load();
    }
};

} // namespace cs
