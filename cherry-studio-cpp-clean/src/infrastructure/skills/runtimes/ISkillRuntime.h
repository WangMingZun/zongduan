#pragma once
/**
 * @file ISkillRuntime.h
 * @brief 技能运行时接口 - 定义不同语言/环境运行时的标准接口
 * 
 * 支持的运行时类型：
 * - Python: 执行 Python 脚本，支持 pybind11 和 subprocess 两种方式
 * - Node.js: 执行 JavaScript/TypeScript 代码
 * - C++: 动态加载编译好的 DLL/SO
 * - Binary: 执行独立的可执行文件
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-12
 */

#include "infrastructure/skills/ISkill.h"
#include <filesystem>

namespace cs {

/**
 * @brief 运行时类型枚举
 */
enum class RuntimeType {
    PYTHON,      // Python 运行时
    NODEJS,      // Node.js 运行时
    CPP_NATIVE,  // C++ 原生运行时（动态库）
    BINARY,      // 独立可执行文件
    WEBASSEMBLY  // WebAssembly 运行时（预留）
};

/**
 * @brief 运行时配置
 */
struct RuntimeConfig {
    RuntimeType type;                   // 运行时类型
    std::string runtime_path;           // 运行时解释器路径（如 python.exe, node.exe）
    std::string working_directory;      // 工作目录
    std::chrono::milliseconds timeout{5000};  // 默认超时 5 秒
    bool sandbox_enabled{true};         // 启用沙箱
    std::unordered_map<std::string, std::string> environment_variables;  // 环境变量
    
    RuntimeConfig() = default;
    RuntimeConfig(RuntimeType t, const std::string& path)
        : type(t), runtime_path(path) {}
};

/**
 * @brief 进程资源限制
 */
struct ResourceLimit {
    int max_cpu_percent{80};            // 最大 CPU 使用率（%）
    size_t max_memory_mb{512};          // 最大内存使用（MB）
    size_t max_disk_io_mb{100};         // 最大磁盘 IO（MB）
    int max_network_connections{10};    // 最大网络连接数
    std::chrono::seconds max_execution_time{30};  // 最大执行时间（秒）
    
    nlohmann::json ToJson() const {
        nlohmann::json j;
        j["max_cpu_percent"] = max_cpu_percent;
        j["max_memory_mb"] = max_memory_mb;
        j["max_disk_io_mb"] = max_disk_io_mb;
        j["max_network_connections"] = max_network_connections;
        j["max_execution_time_sec"] = max_execution_time.count();
        return j;
    }
    
    static ResourceLimit FromJson(const nlohmann::json& j) {
        ResourceLimit limit;
        limit.max_cpu_percent = j.value("max_cpu_percent", 80);
        limit.max_memory_mb = j.value("max_memory_mb", 512);
        limit.max_disk_io_mb = j.value("max_disk_io_mb", 100);
        limit.max_network_connections = j.value("max_network_connections", 10);
        limit.max_execution_time = std::chrono::seconds(j.value("max_execution_time_sec", 30));
        return limit;
    }
};

/**
 * @brief 沙箱安全策略
 */
struct SandboxPolicy {
    bool allow_file_system{false};              // 允许文件系统访问
    std::vector<std::string> allowed_paths;     // 允许访问的路径白名单
    std::vector<std::string> denied_paths;      // 禁止访问的路径黑名单
    bool allow_network{false};                  // 允许网络访问
    bool allow_environment{false};              // 允许访问环境变量
    bool allow_execute{false};                  // 允许执行外部程序
    bool read_only_mode{true};                  // 只读模式
    
    nlohmann::json ToJson() const {
        nlohmann::json j;
        j["allow_file_system"] = allow_file_system;
        j["allowed_paths"] = allowed_paths;
        j["denied_paths"] = denied_paths;
        j["allow_network"] = allow_network;
        j["allow_environment"] = allow_environment;
        j["allow_execute"] = allow_execute;
        j["read_only_mode"] = read_only_mode;
        return j;
    }
    
    static SandboxPolicy FromJson(const nlohmann::json& j) {
        SandboxPolicy policy;
        policy.allow_file_system = j.value("allow_file_system", false);
        if (j.contains("allowed_paths")) {
            policy.allowed_paths = j["allowed_paths"].get<std::vector<std::string>>();
        }
        if (j.contains("denied_paths")) {
            policy.denied_paths = j["denied_paths"].get<std::vector<std::string>>();
        }
        policy.allow_network = j.value("allow_network", false);
        policy.allow_environment = j.value("allow_environment", false);
        policy.allow_execute = j.value("allow_execute", false);
        policy.read_only_mode = j.value("read_only_mode", true);
        return policy;
    }
};

/**
 * @brief 技能运行时抽象基类
 * 
 * 所有具体运行时（Python/Node/C++）必须实现此接口
 */
class ISkillRuntime {
public:
    virtual ~ISkillRuntime() = default;
    
    /**
     * @brief 获取运行时类型
     */
    virtual RuntimeType GetRuntimeType() const = 0;
    
    /**
     * @brief 初始化运行时环境
     * @param config 运行时配置
     * @return 初始化结果
     */
    virtual Result<void> Initialize(const RuntimeConfig& config) = 0;
    
    /**
     * @brief 执行技能代码
     * 
     * @param skill_code 技能源代码或路径
     * @param input 输入参数
     * @param context 执行上下文
     * @return 执行结果
     */
    virtual Result<SkillResult> Execute(
        const std::string& skill_code,
        const SkillInput& input,
        const SkillContext& context) = 0;
    
    /**
     * @brief 异步执行技能代码
     * 
     * @param skill_code 技能源代码或路径
     * @param input 输入参数
     * @param context 执行上下文
     * @return future 对象，包含执行结果
     */
    virtual std::future<Result<SkillResult>> ExecuteAsync(
        const std::string& skill_code,
        const SkillInput& input,
        const SkillContext& context) = 0;
    
    /**
     * @brief 关闭运行时环境
     * @return 关闭结果
     */
    virtual Result<void> Shutdown() = 0;
    
    /**
     * @brief 检查运行时是否可用
     */
    virtual bool IsAvailable() const = 0;
    
    /**
     * @brief 获取运行时版本信息
     */
    virtual std::string GetVersion() const = 0;
    
    /**
     * @brief 设置资源限制
     */
    virtual void SetResourceLimit(const ResourceLimit& limit) = 0;
    
    /**
     * @brief 设置沙箱策略
     */
    virtual void SetSandboxPolicy(const SandboxPolicy& policy) = 0;
    
    /**
     * @brief 预加载技能（可选）
     * 
     * 用于优化性能，提前加载常用技能
     */
    virtual Result<void> PreloadSkill(const std::string& skill_id) {
        (void)skill_id;  // 避免未使用参数警告
        return Result<void>::Success();  // 默认实现为空
    }
};

// 智能指针类型别名
using SkillRuntimePtr = std::shared_ptr<ISkillRuntime>;

/**
 * @brief 运行时工厂接口
 * 
 * 用于创建不同类型的运行时实例
 */
class ISkillRuntimeFactory {
public:
    virtual ~ISkillRuntimeFactory() = default;
    
    /**
     * @brief 创建运行时实例
     * @param type 运行时类型
     * @return 运行时智能指针
     */
    virtual SkillRuntimePtr CreateRuntime(RuntimeType type) = 0;
    
    /**
     * @brief 注册运行时工厂
     */
    static void RegisterFactory(RuntimeType type, 
                                std::shared_ptr<ISkillRuntimeFactory> factory);
    
    /**
     * @brief 从注册的工厂创建运行时
     */
    static SkillRuntimePtr Create(RuntimeType type);
};

} // namespace cs
