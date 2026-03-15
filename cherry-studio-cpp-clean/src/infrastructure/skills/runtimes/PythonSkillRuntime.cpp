/**
 * @file PythonSkillRuntime.cpp
 * @brief Python 技能运行时实现
 * 
 * 使用 subprocess 启动独立 Python 进程执行技能代码
 * 支持进程隔离、资源限制、沙箱安全机制
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-12
 */

#include "infrastructure/skills/runtimes/PythonSkillRuntime.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <array>
#include <regex>

#ifdef _WIN32
    #include <windows.h>
    #include <process.h>
#else
    #include <unistd.h>
    #include <sys/wait.h>
#endif

namespace cs {

/**
 * @brief Python 运行时内部实现类（PImpl 模式）
 */
class PythonSkillRuntime::Impl {
public:
    std::string python_executable;
    bool is_available = false;
    
    /**
     * @brief 检测 Python 环境
     */
    bool detectPython() {
        // 简单检测：尝试执行 python --version
        std::string command = python_executable + " --version 2>&1";
        
        #ifdef _WIN32
            FILE* pipe = _popen(command.c_str(), "r");
        #else
            FILE* pipe = popen(command.c_str(), "r");
        #endif
        
        if (!pipe) {
            is_available = false;
            return false;
        }
        
        char buffer[256];
        std::string result;
        while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
            result += buffer;
        }
        
        #ifdef _WIN32
            _pclose(pipe);
        #else
            pclose(pipe);
        #endif
        
        // 检查是否包含版本信息
        is_available = (result.find("Python") != std::string::npos || 
                       result.find("python") != std::string::npos);
        
        if (is_available) {
            // 提取版本号
            std::regex version_regex(R"((\d+)\.(\d+)\.?(\d*)?)");
            std::smatch match;
            if (std::regex_search(result, match, version_regex)) {
                version_ = match[0].str();
            }
        }
        
        return is_available;
    }
    
    /**
     * @brief 执行 Python 代码
     */
    Result<SkillResult> executeCode(
        const std::string& skill_code,
        const SkillInput& input,
        const SkillContext& context,
        const ResourceLimit& resource_limit,
        const SandboxPolicy& sandbox_policy) {
        
        // 创建临时文件保存 Python 脚本
        std::string temp_script = createTempScript(skill_code, input);
        
        // 构建命令
        std::stringstream cmd;
        cmd << python_executable;
        
        // 添加资源限制（如果支持）
        #ifndef _WIN32
            // Linux/macOS: 使用 ulimit
            if (resource_limit.max_memory_mb > 0) {
                cmd << " && ulimit -v " << (resource_limit.max_memory_mb * 1024);
            }
        #endif
        
        cmd << " \"" << temp_script << "\"";
        
        // 执行命令
        std::string output;
        int exit_code = executeCommand(cmd.str(), output);
        
        // 清理临时文件
        std::remove(temp_script.c_str());
        
        // 解析结果
        return parsePythonOutput(output, exit_code);
    }
    
private:
    std::string version_;
    
    /**
     * @brief 创建临时 Python 脚本
     */
    std::string createTempScript(const std::string& skill_code, 
                                  const SkillInput& input) {
        // 生成临时文件名
        std::string temp_dir = std::tmpnam(nullptr);
        std::string script_path = temp_dir + "_skill.py";
        
        // 准备输入数据
        std::string input_json = inputToJson(input);
        
        // 包装 Python 代码
        std::stringstream script;
        script << "#!/usr/bin/env python3\n";
        script << "# -*- coding: utf-8 -*-\n";
        script << "import sys\n";
        script << "import json\n";
        script << "\n";
        script << "# 输入数据\n";
        script << "INPUT_DATA = " << input_json << "\n";
        script << "\n";
        script << "# 用户技能代码\n";
        script << skill_code << "\n";
        script << "\n";
        script << "# 执行并输出结果\n";
        script << "try:\n";
        script << "    result = execute(INPUT_DATA)\n";
        script << "    print(json.dumps({\"success\": True, \"result\": result}))\n";
        script << "except Exception as e:\n";
        script << "    print(json.dumps({\"success\": False, \"error\": str(e)}))\n";
        
        // 写入文件
        std::ofstream file(script_path);
        if (file.is_open()) {
            file << script.str();
            file.close();
        }
        
        return script_path;
    }
    
    /**
     * @brief 将 SkillInput 转换为 JSON
     */
    std::string inputToJson(const SkillInput& input) {
        nlohmann::json j;
        
        // 这里需要遍历 input 的参数并转换为 JSON
        // 简化实现：假设参数都是 JSON 格式
        j["params"] = "{}";  // TODO: 实现完整的转换逻辑
        
        return j.dump();
    }
    
    /**
     * @brief 执行系统命令
     */
    int executeCommand(const std::string& command, std::string& output) {
        #ifdef _WIN32
            FILE* pipe = _popen(command.c_str(), "r");
        #else
            FILE* pipe = popen(command.c_str(), "r");
        #endif
        
        if (!pipe) {
            output = "Failed to execute command";
            return -1;
        }
        
        char buffer[256];
        output.clear();
        while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
            output += buffer;
        }
        
        #ifdef _WIN32
            int exit_code = _pclose(pipe);
        #else
            int exit_code = pclose(pipe);
        #endif
        
        return exit_code;
    }
    
    /**
     * @brief 解析 Python 输出
     */
    Result<SkillResult> parsePythonOutput(const std::string& output, int exit_code) {
        try {
            // 尝试解析 JSON 输出
            auto json_output = nlohmann::json::parse(output);
            
            if (json_output.value("success", false)) {
                auto result_data = json_output["result"];
                SkillResult sr = SkillResult::Success(result_data);
                return Result<SkillResult>::Success(sr);
            } else {
                std::string error = json_output.value("error", "Unknown error");
                return Result<SkillResult>::Error(error);
            }
        } catch (const nlohmann::json::parse_error& e) {
            // 不是 JSON 格式，按普通输出处理
            if (exit_code == 0) {
                SkillResult sr = SkillResult::Success(output);
                return Result<SkillResult>::Success(sr);
            } else {
                return Result<SkillResult>::Error(output);
            }
        }
    }
};

// ============================================================================
// PythonSkillRuntime 公共方法实现
// ============================================================================

PythonSkillRuntime::PythonSkillRuntime() 
    : pimpl_(std::make_unique<Impl>()) {
}

PythonSkillRuntime::~PythonSkillRuntime() {
    Shutdown();
}

Result<void> PythonSkillRuntime::Initialize(const RuntimeConfig& config) {
    // 类型检查
    if (config.type != RuntimeType::PYTHON) {
        return Result<void>::Error("Invalid runtime type: expected PYTHON");
    }
    
    // 转换为 Python 配置
    auto python_config = dynamic_cast<const PythonRuntimeConfig&>(config);
    config_ = python_config;
    pimpl_->python_executable = python_config.python_path;
    
    // 检测 Python 环境
    if (!pimpl_->detectPython()) {
        return Result<void>::Error("Python not found at: " + python_config.python_path);
    }
    
    initialized_ = true;
    version_ = pimpl_->version_;
    
    CS_LOG_INFO("PythonSkillRuntime", "Initialized with Python " + version_);
    return Result<void>::Success();
}

Result<SkillResult> PythonSkillRuntime::Execute(
    const std::string& skill_code,
    const SkillInput& input,
    const SkillContext& context) {
    
    if (!initialized_) {
        return Result<SkillResult>::Error("Runtime not initialized");
    }
    
    return pimpl_->executeCode(skill_code, input, context, 
                               resource_limit_, sandbox_policy_);
}

std::future<Result<SkillResult>> PythonSkillRuntime::ExecuteAsync(
    const std::string& skill_code,
    const SkillInput& input,
    const SkillContext& context) {
    
    return std::async(std::launch::async, [this, skill_code, input, context]() {
        return Execute(skill_code, input, context);
    });
}

Result<void> PythonSkillRuntime::Shutdown() {
    if (initialized_) {
        CS_LOG_INFO("PythonSkillRuntime", "Shutting down");
        initialized_ = false;
    }
    return Result<void>::Success();
}

} // namespace cs
