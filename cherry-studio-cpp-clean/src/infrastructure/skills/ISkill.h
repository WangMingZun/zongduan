#pragma once
/**
 * @file ISkill.h
 * @brief 技能接口定义 - 所有技能的基类接口
 * 
 * 设计原则：
 * 1. 纯虚接口，不包含任何实现
 * 2. 支持同步和异步两种调用方式
 * 3. 统一的输入输出格式
 * 4. 完善的错误处理机制
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-12
 */

#include <string>
#include <future>
#include <memory>
#include <optional>
#include <variant>
#include <any>
#include <nlohmann/json.hpp>

#include "infrastructure/Result.h"
#include "infrastructure/Logger.h"

namespace cs {

/**
 * @brief 技能执行上下文
 * 
 * 包含技能执行所需的所有环境信息
 */
struct SkillContext {
    std::string user_id;              // 用户 ID
    std::string session_id;           // 会话 ID
    std::string skill_id;             // 技能 ID
    std::any user_data;               // 用户自定义数据
    std::chrono::milliseconds timeout{5000};  // 默认超时 5 秒
    
    SkillContext() = default;
    SkillContext(const std::string& uid, const std::string& sid)
        : user_id(uid), session_id(sid) {}
};

/**
 * @brief 技能配置参数
 * 
 * 用于初始化技能的各种配置
 */
struct SkillConfig {
    std::string name;                 // 技能名称
    std::string description;          // 技能描述
    std::string version;              // 版本号
    std::string entry_point;          // 入口函数/文件路径
    std::string runtime;              // 运行时类型 (python/node/cpp/binary)
    
    // 质量要求（巧手模式专用）
    double min_accuracy{0.95};        // 最小精度要求
    int max_latency_ms{1000};         // 最大延迟（毫秒）
    bool require_confidence{true};    // 是否要求置信度评分
    
    // 资源限制
    int max_memory_mb{512};           // 最大内存使用（MB）
    int max_cpu_percent{80};          // 最大 CPU 使用率（%）
    
    // 权限声明
    bool allow_network{false};        // 是否允许网络访问
    bool allow_file_system{false};    // 是否允许文件系统访问
    bool allow_execute{false};        // 是否允许执行外部程序
    
    SkillConfig() = default;
};

/**
 * @brief 技能输入参数
 * 
 * 支持多种类型的输入数据
 */
class SkillInput {
public:
    using DataType = std::variant<
        std::string,              // 文本输入
        std::vector<uint8_t>,     // 二进制数据（图片、音频等）
        nlohmann::json,           // 结构化数据
        std::vector<std::string>, // 多段文本
        std::any                  // 任意类型
    >;
    
private:
    std::unordered_map<std::string, DataType> params_;  // 命名参数
    std::vector<DataType> positional_params_;           // 位置参数
    
public:
    SkillInput() = default;
    
    // 设置命名参数
    template<typename T>
    void SetParam(const std::string& name, const T& value) {
        DataType dt(value);
        params_[name] = std::move(dt);
    }
    
    // 获取命名参数
    template<typename T>
    std::optional<T> GetParam(const std::string& name) const {
        auto it = params_.find(name);
        if (it != params_.end()) {
            if (auto val = std::get_if<T>(&it->second)) {
                return std::optional<T>(*val);
            }
        }
        return std::nullopt;
    }
    
    // 添加位置参数
    template<typename T>
    void AddPositionalParam(const T& value) {
        DataType dt(value);
        positional_params_.push_back(std::move(dt));
    }
    
    // 获取位置参数
    template<typename T>
    std::optional<T> GetPositionalParam(size_t index) const {
        if (index >= positional_params_.size()) {
            return std::nullopt;
        }
        if (auto val = std::get_if<T>(&positional_params_[index])) {
            return *val;
        }
        return std::nullopt;
    }
    
    // 检查参数是否存在
    bool HasParam(const std::string& name) const {
        return params_.find(name) != params_.end();
    }
    
    // 清空所有参数
    void Clear() {
        params_.clear();
        positional_params_.clear();
    }
    
    // 转换为 JSON（用于序列化）
    nlohmann::json ToJson() const {
        nlohmann::json j;
        for (const auto& [key, value] : params_) {
            try {
                // 尝试转换为 JSON
                if (auto str_val = std::get_if<std::string>(&value)) {
                    j[key] = *str_val;
                } else if (auto json_val = std::get_if<nlohmann::json>(&value)) {
                    j[key] = *json_val;
                } else {
                    j[key] = "binary_data";  // 非文本数据标记
                }
            } catch (...) {
                j[key] = "unknown_type";
            }
        }
        return j;
    }
};

/**
 * @brief 技能执行结果
 * 
 * 包含技能执行的所有输出信息
 */
class SkillResult {
private:
    bool success_;                      // 是否成功
    std::any data_;                     // 返回数据
    std::string error_message_;         // 错误消息
    double confidence_{0.0};            // 置信度 (0-1)
    int64_t execution_time_ms_{0};      // 执行时间（毫秒）
    std::string provider_;              // 实际提供者（用于多适配器场景）
    std::unordered_map<std::string, std::any> metadata_;  // 元数据
    
public:
    // 成功结果
    template<typename T>
    static SkillResult Success(const T& data, 
                                double confidence = 1.0,
                                const std::string& provider = "") {
        SkillResult result;
        result.success_ = true;
        result.data_ = data;
        result.confidence_ = confidence;
        result.provider_ = provider;
        return result;
    }
    
    // 错误结果
    static SkillResult Error(const std::string& message) {
        SkillResult result;
        result.success_ = false;
        result.error_message_ = message;
        return result;
    }
    
    // Getter/Setter
    bool IsSuccess() const { return success_; }
    bool IsError() const { return !success_; }
    
    template<typename T>
    std::optional<T> GetData() const {
        if (!success_) return std::nullopt;
        try {
            return std::any_cast<T>(data_);
        } catch (const std::bad_any_cast&) {
            return std::nullopt;
        }
    }
    
    const std::string& GetErrorMessage() const { return error_message_; }
    double GetConfidence() const { return confidence_; }
    int64_t GetExecutionTimeMs() const { return execution_time_ms_; }
    const std::string& GetProvider() const { return provider_; }
    
    void SetExecutionTimeMs(int64_t ms) { execution_time_ms_ = ms; }
    
    template<typename T>
    void SetMetadata(const std::string& key, const T& value) {
        metadata_[key] = value;
    }
    
    template<typename T>
    std::optional<T> GetMetadata(const std::string& key) const {
        auto it = metadata_.find(key);
        if (it != metadata_.end()) {
            try {
                return std::any_cast<T>(it->second);
            } catch (const std::bad_any_cast&) {
                return std::nullopt;
            }
        }
        return std::nullopt;
    }
    
    // 转换为 Result 模式
    template<typename T>
    Result<T> ToResult() const {
        if (success_) {
            try {
                return Result<T>::Success(std::any_cast<T>(data_));
            } catch (const std::bad_any_cast& e) {
                return Result<T>::Error("类型转换失败：" + std::string(e.what()));
            }
        } else {
            return Result<T>::Error(error_message_);
        }
    }
    
private:
    SkillResult() = default;  // 私有构造函数，强制使用静态方法
};

/**
 * @brief 技能接口 - 所有技能必须实现的抽象基类
 * 
 * 使用方法：
 * 1. 继承 ISkill
 * 2. 实现 Execute 方法
 * 3. 可选实现 Initialize、Shutdown 等生命周期方法
 * 
 * 示例：
 * ```cpp
 * class ImageAnalysisSkill : public ISkill {
 * public:
 *     std::string GetId() const override { return "image_analysis"; }
 *     
 *     Result<SkillResult> Execute(const SkillInput& input,
 *                                 const SkillContext& context) override {
 *         // 实现具体的图像分析逻辑
 *         auto image = input.GetParam<std::vector<uint8_t>>("image");
 *         if (!image) {
 *             return SkillResult::Error("缺少图像数据");
 *         }
 *         
 *         // 调用 GPT-4-Vision 或其他视觉模型
 *         auto result = CallVisionModel(*image);
 *         
 *         return SkillResult::Success(result, 0.98, "GPT-4-Vision");
 *     }
 * };
 * ```
 */
class ISkill {
public:
    virtual ~ISkill() = default;
    
    /**
     * @brief 获取技能唯一标识符
     * @return 技能 ID（全局唯一）
     */
    virtual std::string GetId() const = 0;
    
    /**
     * @brief 获取技能名称（人类可读）
     * @return 技能名称
     */
    virtual std::string GetName() const = 0;
    
    /**
     * @brief 获取技能描述
     * @return 详细描述
     */
    virtual std::string GetDescription() const = 0;
    
    /**
     * @brief 获取技能版本号
     * @return 版本字符串（如 "1.0.0"）
     */
    virtual std::string GetVersion() const = 0;
    
    /**
     * @brief 初始化技能
     * 
     * 在技能首次使用前调用，用于加载模型、建立连接等
     * @param config 技能配置
     * @return 初始化是否成功
     */
    virtual Result<void> Initialize(const SkillConfig& config) {
        (void)config;  // 避免未使用参数警告
        CS_LOG_INFO("Skill", GetId() + " initialized");
        return Result<void>::Success();
    }
    
    /**
     * @brief 执行技能（同步）
     * 
     * 核心方法，实现具体的业务逻辑
     * @param input 输入参数
     * @param context 执行上下文
     * @return 执行结果
     */
    virtual Result<SkillResult> Execute(const SkillInput& input,
                                        const SkillContext& context) = 0;
    
    /**
     * @brief 执行技能（异步）
     * 
     * 默认实现使用 std::async 包装同步方法
     * 子类可以重写以提供更高效的异步实现
     * @param input 输入参数
     * @param context 执行上下文
     * @return future 对象，包含执行结果
     */
    virtual std::future<Result<SkillResult>> ExecuteAsync(
        const SkillInput& input,
        const SkillContext& context) {
        
        return std::async(std::launch::async, [this, &input, &context]() {
            return Execute(input, context);
        });
    }
    
    /**
     * @brief 关闭技能
     * 
     * 在技能销毁前调用，用于释放资源、保存状态等
     * @return 关闭是否成功
     */
    virtual Result<void> Shutdown() {
        CS_LOG_INFO("Skill", GetId() + " shutdown");
        return Result<void>::Success();
    }
    
    /**
     * @brief 获取技能元数据
     * @return JSON 格式的元数据
     */
    virtual nlohmann::json GetMetadata() const {
        nlohmann::json meta;
        meta["id"] = GetId();
        meta["name"] = GetName();
        meta["description"] = GetDescription();
        meta["version"] = GetVersion();
        return meta;
    }
    
    /**
     * @brief 检查技能是否可用
     * @return true=可用，false=不可用
     */
    virtual bool IsAvailable() const {
        return true;  // 默认总是可用
    }
    
    /**
     * @brief 获取技能支持的输入类型
     * @return 输入类型列表
     */
    virtual std::vector<std::string> GetSupportedInputTypes() const {
        return {"text", "json"};  // 默认支持文本和 JSON
    }
    
    /**
     * @brief 获取技能支持的输出类型
     * @return 输出类型列表
     */
    virtual std::vector<std::string> GetSupportedOutputTypes() const {
        return {"text", "json"};  // 默认支持文本和 JSON
    }
};

// 智能指针类型别名
using SkillPtr = std::shared_ptr<ISkill>;
using SkillConstPtr = std::shared_ptr<const ISkill>;

} // namespace cs
