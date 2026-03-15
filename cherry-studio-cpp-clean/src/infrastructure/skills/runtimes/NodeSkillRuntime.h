#pragma once
/**
 * @file NodeSkillRuntime.h
 * @brief Node.js 技能运行时实现
 * 
 * 使用 child_process 执行 JavaScript/TypeScript 代码
 * 支持进程隔离、资源限制、沙箱安全机制
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-12
 */

#include "infrastructure/skills/runtimes/ISkillRuntime.h"
#include <string>
#include <memory>

namespace cs {

/**
 * @brief Node.js 运行时配置
 */
struct NodeRuntimeConfig : public RuntimeConfig {
    std::string node_path{"node"};             // Node.js 解释器路径
    bool use_typescript{false};                // 使用 TypeScript
    std::string ts_config_path;                // TypeScript 配置文件路径
    bool isolate_process{true};                // 进程隔离模式
    std::vector<std::string> npm_packages;     // 预加载 NPM 包
    
    NodeRuntimeConfig() {
        type = RuntimeType::NODEJS;
    }
};

/**
 * @brief Node.js 技能运行时
 * 
 * 使用示例：
 * ```cpp
 * auto runtime = std::make_shared<NodeSkillRuntime>();
 * NodeRuntimeConfig config;
 * config.node_path = "C:\\Program Files\\nodejs\\node.exe";
 * runtime->Initialize(config);
 * 
 * SkillInput input;
 * input.SetParam("name", "world");
 * auto result = runtime->Execute("module.exports = (input) => ({ message: 'Hello ' + input.name })", input, context);
 * ```
 */
class NodeSkillRuntime : public ISkillRuntime {
public:
    NodeSkillRuntime();
    ~NodeSkillRuntime() override;
    
    // ISkillRuntime 接口实现
    RuntimeType GetRuntimeType() const override { return RuntimeType::NODEJS; }
    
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
     * @brief 使用 child_process 执行 Node.js 代码
     */
    Result<SkillResult> ExecuteChildProcess(
        const std::string& skill_code,
        const SkillInput& input,
        const SkillContext& context);
    
    /**
     * @brief 检测 Node.js 环境
     */
    bool DetectNodeEnvironment();
    
    /**
     * @brief 准备执行脚本
     */
    std::string PrepareExecutionScript(const std::string& skill_code);
    
    /**
     * @brief 解析 Node.js 输出
     */
    SkillResult ParseNodeOutput(const std::string& output, int exit_code);
    
private:
    NodeRuntimeConfig config_;
    ResourceLimit resource_limit_;
    SandboxPolicy sandbox_policy_;
    bool initialized_{false};
    std::string version_;
    std::string node_executable_;
    
    // 内部类实现细节（PImpl 模式）
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
