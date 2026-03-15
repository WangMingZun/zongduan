#pragma once
/**
 * @file PythonSkillRuntime.h
 * @brief Python 技能运行时实现
 * 
 * 支持两种调用方式：
 * 1. subprocess: 启动独立 Python 进程执行脚本（安全隔离）
 * 2. pybind11: 嵌入 Python 解释器（高性能，需要链接 Python 库）
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-12
 */

#include "infrastructure/skills/runtimes/ISkillRuntime.h"
#include <string>
#include <memory>

namespace cs {

/**
 * @brief Python 运行时配置
 */
struct PythonRuntimeConfig : public RuntimeConfig {
    std::string python_path{"python"};           // Python 解释器路径
    std::string virtual_env_path;                // 虚拟环境路径（可选）
    bool use_embedded{false};                    // 使用嵌入式模式（pybind11）
    bool isolate_process{true};                  // 进程隔离模式
    std::vector<std::string> extra_paths;        // 额外 Python 路径
    
    PythonRuntimeConfig() {
        type = RuntimeType::PYTHON;
    }
};

/**
 * @brief Python 技能运行时
 * 
 * 使用示例：
 * ```cpp
 * auto runtime = std::make_shared<PythonSkillRuntime>();
 * PythonRuntimeConfig config;
 * config.python_path = "C:\\Python39\\python.exe";
 * runtime->Initialize(config);
 * 
 * SkillInput input;
 * input.SetParam("name", "world");
 * auto result = runtime->Execute("print('Hello ' + input['name'])", input, context);
 * ```
 */
class PythonSkillRuntime : public ISkillRuntime {
public:
    PythonSkillRuntime();
    ~PythonSkillRuntime() override;
    
    // ISkillRuntime 接口实现
    RuntimeType GetRuntimeType() const override { return RuntimeType::PYTHON; }
    
    Result<void> Initialize(const RuntimeConfig& config) override;
    
    Result<SkillResult> Execute(
        const std::string& skill_code,
        const SkillInput& input,
        const SkillContext& context) override;
    
    std::future<Result<SkillResult>> ExecuteAsync(
        const std::string& skill_code,
        const SkillInput& input,
        const SkillContext& context) override;
    
    Result<void> Shutdown() override;
    
    bool IsAvailable() const override { return initialized_; }
    
    std::string GetVersion() const override { return version_; }
    
    void SetResourceLimit(const ResourceLimit& limit) override { resource_limit_ = limit; }
    
    void SetSandboxPolicy(const SandboxPolicy& policy) override { sandbox_policy_ = policy; }
    
private:
    /**
     * @brief 使用 subprocess 执行 Python 代码
     */
    Result<SkillResult> ExecuteSubprocess(
        const std::string& skill_code,
        const SkillInput& input,
        const SkillContext& context);
    
    /**
     * @brief 使用嵌入式 Python 执行代码（预留）
     */
    Result<SkillResult> ExecuteEmbedded(
        const std::string& skill_code,
        const SkillInput& input,
        const SkillContext& context);
    
    /**
     * @brief 检测 Python 环境
     */
    bool DetectPythonEnvironment();
    
    /**
     * @brief 准备执行环境
     */
    std::string PrepareExecutionScript(const std::string& skill_code);
    
    /**
     * @brief 解析 Python 输出
     */
    SkillResult ParsePythonOutput(const std::string& output, int exit_code);
    
private:
    PythonRuntimeConfig config_;
    ResourceLimit resource_limit_;
    SandboxPolicy sandbox_policy_;
    bool initialized_{false};
    std::string version_;
    std::string python_executable_;
    
    // 内部类实现细节（PImpl 模式）
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
