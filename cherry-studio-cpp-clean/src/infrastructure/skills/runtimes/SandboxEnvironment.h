#pragma once
/**
 * @file SandboxEnvironment.h
 * @brief 技能运行沙箱环境 - 提供安全隔离的执行环境
 * 
 * 功能特性：
 * 1. 文件系统访问控制（白名单/黑名单）
 * 2. 网络访问限制
 * 3. 环境变量隔离
 * 4. 进程资源限制
 * 5. 审计日志记录
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-12
 */

#include "infrastructure/skills/runtimes/ISkillRuntime.h"
#include <filesystem>
#include <set>

namespace cs {

/**
 * @brief 文件系统访问策略
 */
class FileSystemPolicy {
public:
    void AddAllowedPath(const std::string& path, bool recursive = true);
    void AddDeniedPath(const std::string& path, bool recursive = true);
    
    bool CanAccess(const std::filesystem::path& path) const;
    bool CanRead(const std::filesystem::path& path) const;
    bool CanWrite(const std::filesystem::path& path) const;
    bool CanExecute(const std::filesystem::path& path) const;
    
private:
    struct PathEntry {
        std::filesystem::path path;
        bool recursive;
        bool allowed;
    };
    
    std::vector<PathEntry> path_rules_;
};

/**
 * @brief 网络访问策略
 */
class NetworkPolicy {
public:
    void AddAllowedHost(const std::string& host, int port = -1);
    void AddDeniedHost(const std::string& host, int port = -1);
    
    bool CanConnect(const std::string& host, int port) const;
    bool CanListen(int port) const;
    
private:
    struct HostRule {
        std::string host;
        int port;
        bool allowed;
    };
    
    std::vector<HostRule> host_rules_;
};

/**
 * @brief 环境变量策略
 */
class EnvironmentPolicy {
public:
    void SetAllowedVariables(const std::set<std::string>& names);
    void SetBlockedVariables(const std::set<std::string>& names);
    
    std::map<std::string, std::string> GetFilteredEnvironment() const;
    
private:
    std::set<std::string> allowed_vars_;
    std::set<std::string> blocked_vars_;
};

/**
 * @brief 沙箱环境类
 * 
 * 使用示例：
 * ```cpp
 * SandboxEnvironment sandbox;
 * sandbox.SetResourceLimit(ResourceLimit{...});
 * sandbox.SetSandboxPolicy(SandboxPolicy{...});
 * 
 * auto result = sandbox.Execute(skill_code, input, context);
 * ```
 */
class SandboxEnvironment {
public:
    SandboxEnvironment();
    ~SandboxEnvironment();
    
    /**
     * @brief 设置资源限制
     */
    void SetResourceLimit(const ResourceLimit& limit);
    
    /**
     * @brief 设置沙箱策略
     */
    void SetSandboxPolicy(const SandboxPolicy& policy);
    
    /**
     * @brief 检查是否可以访问文件
     */
    bool CanAccessFile(const std::filesystem::path& path) const;
    
    /**
     * @brief 检查是否可以建立网络连接
     */
    bool CanConnectNetwork(const std::string& host, int port) const;
    
    /**
     * @brief 获取过滤后的环境变量
     */
    std::map<std::string, std::string> GetEnvironment() const;
    
    /**
     * @brief 执行代码（带沙箱保护）
     */
    template<typename RuntimeType>
    Result<SkillResult> Execute(
        RuntimeType& runtime,
        const std::string& skill_code,
        const SkillInput& input,
        const SkillContext& context) {
        
        // 1. 安全检查
        auto security_check_result = SecurityCheck(skill_code);
        if (!security_check_result.IsSuccess()) {
            return Result<SkillResult>::Error(security_check_result.GetErrorMessage());
        }
        
        // 2. 应用资源限制
        ApplyResourceLimit();
        
        // 3. 执行代码
        auto result = runtime.Execute(skill_code, input, context);
        
        // 4. 审计日志
        LogExecution(skill_code, result);
        
        return result;
    }
    
private:
    ResourceLimit resource_limit_;
    SandboxPolicy sandbox_policy_;
    FileSystemPolicy fs_policy_;
    NetworkPolicy network_policy_;
    EnvironmentPolicy env_policy_;
    
    bool is_active_{false};
    
    /**
     * @brief 安全检查
     */
    Result<void> SecurityCheck(const std::string& code);
    
    /**
     * @brief 应用资源限制
     */
    void ApplyResourceLimit();
    
    /**
     * @brief 审计日志
     */
    void LogExecution(const std::string& code, const Result<SkillResult>& result);
    
    /**
     * @brief 检测危险代码模式
     */
    bool DetectDangerousPatterns(const std::string& code);
};

} // namespace cs
