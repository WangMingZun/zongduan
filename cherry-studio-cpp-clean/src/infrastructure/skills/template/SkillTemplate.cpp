/**
 * @file SkillTemplate.cpp
 * @brief 技能模板系统实现 - 提供预定义模板和代码生成功能
 */

#include "SkillTemplate.h"
#include "../registry/SemanticVersion.h"
#include "../../Logger.h"
#include <sstream>
#include <algorithm>
#include <regex>
#include <chrono>

namespace cs {

// ============================================================================
// SkillTemplate 构造和初始化
// ============================================================================

SkillTemplate::SkillTemplate(TemplateType template_type, RuntimeType runtime_type)
    : template_type_(template_type)
    , runtime_type_(runtime_type) {
    
    // 根据模板类型设置模板ID和描述
    switch (template_type) {
        case TemplateType::PYTHON_BASIC:
            template_id_ = "python-basic";
            description_ = "Python基础技能模板，适合简单的数据处理和AI任务";
            break;
        case TemplateType::PYTHON_ADVANCED:
            template_id_ = "python-advanced";
            description_ = "Python高级技能模板，支持异步、并发和高性能处理";
            break;
        case TemplateType::NODEJS_BASIC:
            template_id_ = "nodejs-basic";
            description_ = "Node.js基础技能模板，适合Web和API任务";
            break;
        case TemplateType::NODEJS_ADVANCED:
            template_id_ = "nodejs-advanced";
            description_ = "Node.js高级技能模板，支持Stream和多进程";
            break;
        case TemplateType::CPP_BASIC:
            template_id_ = "cpp-basic";
            description_ = "C++基础技能模板，用于高性能计算";
            break;
        case TemplateType::CPP_ADVANCED:
            template_id_ = "cpp-advanced";
            description_ = "C++高级技能模板，支持SIMD和GPU加速";
            break;
        case TemplateType::BINARY_WRAPPER:
            template_id_ = "binary-wrapper";
            description_ = "二进制包装器模板，用于集成现有可执行";
            break;
        case TemplateType::WASM_TEMPLATE:
            template_id_ = "wasm";
            description_ = "WebAssembly模板，用于浏览器和边缘计算";
            break;
        case TemplateType::CUSTOM:
            template_id_ = "custom";
            description_ = "自定义模板";
            break;
    }
    
    InitializeBuiltinTemplate();
}

// ============================================================================
// 静态工厂方法
// ============================================================================

Result<std::shared_ptr<SkillTemplate>> SkillTemplate::GetDefaultTemplate(RuntimeType runtime) {
    std::shared_ptr<SkillTemplate> template_ptr;
    
    switch (runtime) {
        case RuntimeType::PYTHON:
            template_ptr = std::make_shared<SkillTemplate>(TemplateType::PYTHON_BASIC, runtime);
            break;
        case RuntimeType::NODEJS:
            template_ptr = std::make_shared<SkillTemplate>(TemplateType::NODEJS_BASIC, runtime);
            break;
        case RuntimeType::CPP_NATIVE:
            template_ptr = std::make_shared<SkillTemplate>(TemplateType::CPP_BASIC, runtime);
            break;
        case RuntimeType::BINARY:
            template_ptr = std::make_shared<SkillTemplate>(TemplateType::BINARY_WRAPPER, runtime);
            break;
        case RuntimeType::WEBASSEMBLY:
            template_ptr = std::make_shared<SkillTemplate>(TemplateType::WASM_TEMPLATE, runtime);
            break;
        default:
            return Result<std::shared_ptr<SkillTemplate>>::Error("Unknown runtime type");
    }
    
    return Result<std::shared_ptr<SkillTemplate>>::Success(template_ptr);
}

Result<std::shared_ptr<SkillTemplate>> SkillTemplate::CreateCustomTemplate(
    const std::string& template_id,
    const std::string& template_code) {
    
    if (template_id.empty() || template_code.empty()) {
        return Result<std::shared_ptr<SkillTemplate>>::Error(
            "Template ID and code cannot be empty"
        );
    }
    
    auto template_ptr = std::make_shared<SkillTemplate>(TemplateType::CUSTOM, RuntimeType::PYTHON);
    template_ptr->template_id_ = template_id;
    template_ptr->template_code_ = template_code;
    template_ptr->description_ = "Custom template: " + template_id;
    
    return Result<std::shared_ptr<SkillTemplate>>::Success(template_ptr);
}

// ============================================================================
// 代码生成方法
// ============================================================================

Result<std::string> SkillTemplate::Generate(const SkillDescriptor& descriptor) {
    std::map<std::string, std::string> params;
    return GenerateWithParameters(descriptor, params);
}

Result<std::string> SkillTemplate::GenerateWithParameters(
    const SkillDescriptor& descriptor,
    const std::map<std::string, std::string>& parameters) {
    
    try {
        if (template_code_.empty()) {
            return Result<std::string>::Error(
                "Template code is not initialized for " + template_id_
            );
        }
        
        // 替换模板变量
        std::string generated_code = ReplaceVariables(template_code_, descriptor, parameters);
        
        // 验证生成的代码格式
        if (!ValidateTemplate(generated_code)) {
            return Result<std::string>::Error(
                "Generated code validation failed for skill: " + descriptor.GetSkillId()
            );
        }
        
        return Result<std::string>::Success(generated_code);
    }
    catch (const std::exception& e) {
        return Result<std::string>::Error(
            std::string("Code generation failed: ") + e.what()
        );
    }
}

// ============================================================================
// 模板验证和参数管理
// ============================================================================

bool SkillTemplate::ValidateTemplate(const std::string& template_str) {
    if (template_str.empty()) {
        return false;
    }
    
    // 对于 Python 和 Node.js，检查基本的语法结构
    if (runtime_type_ == RuntimeType::PYTHON) {
        // 检查是否包含函数定义或类定义
        return template_str.find("def ") != std::string::npos ||
               template_str.find("class ") != std::string::npos;
    }
    else if (runtime_type_ == RuntimeType::NODEJS) {
        // 检查是否包含函数导出
        return template_str.find("module.exports") != std::string::npos ||
               template_str.find("export ") != std::string::npos;
    }
    
    // 对于其他运行时，基本验证（不为空）
    return !template_str.empty();
}

std::vector<TemplateParameter> SkillTemplate::GetParameters() const {
    return parameters_;
}

void SkillTemplate::AddParameter(const TemplateParameter& param) {
    parameters_.push_back(param);
}

// ============================================================================
// 变量替换实现
// ============================================================================

std::string SkillTemplate::ReplaceVariables(
    const std::string& code,
    const SkillDescriptor& descriptor,
    const std::map<std::string, std::string>& parameters) {
    
    std::string result = code;
    
    // 替换基本变量
    std::map<std::string, std::string> vars;
    vars["{{skill_id}}"] = descriptor.GetSkillId();
    vars["{{skill_name}}"] = descriptor.GetName();
    vars["{{skill_description}}"] = descriptor.GetDescription();
    vars["{{skill_version}}"] = descriptor.GetVersion();
    vars["{{author}}"] = descriptor.GetAuthor();
    vars["{{timestamp}}"] = std::to_string(
        std::chrono::system_clock::now().time_since_epoch().count()
    );
    
    // 替换所有基本变量
    for (const auto& [key, value] : vars) {
        size_t pos = 0;
        while ((pos = result.find(key, pos)) != std::string::npos) {
            result.replace(pos, key.length(), value);
            pos += value.length();
        }
    }
    
    // 替换自定义参数
    for (const auto& [key, value] : parameters) {
        std::string placeholder = "{{" + key + "}}";
        size_t pos = 0;
        while ((pos = result.find(placeholder, pos)) != std::string::npos) {
            result.replace(pos, placeholder.length(), value);
            pos += value.length();
        }
    }
    
    return result;
}

// ============================================================================
// 内置模板初始化
// ============================================================================

void SkillTemplate::InitializeBuiltinTemplate() {
    switch (template_type_) {
        case TemplateType::PYTHON_BASIC:
            template_code_ = GetPythonBasicTemplate();
            break;
        case TemplateType::PYTHON_ADVANCED:
            template_code_ = GetPythonAdvancedTemplate();
            break;
        case TemplateType::NODEJS_BASIC:
            template_code_ = GetNodeJsBasicTemplate();
            break;
        case TemplateType::NODEJS_ADVANCED:
            template_code_ = GetNodeJsAdvancedTemplate();
            break;
        case TemplateType::CPP_BASIC:
            template_code_ = GetCppBasicTemplate();
            break;
        case TemplateType::CPP_ADVANCED:
            template_code_ = GetCppAdvancedTemplate();
            break;
        case TemplateType::BINARY_WRAPPER:
            template_code_ = GetBinaryWrapperTemplate();
            break;
        default:
            break;
    }
}

// ============================================================================
// Python 模板
// ============================================================================

std::string SkillTemplate::GetPythonBasicTemplate() {
    return R"(#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
{{skill_name}} - {{skill_description}}

Author: {{author}}
Version: {{skill_version}}
"""

import logging
import json
from typing import Any, Dict, Optional

# 配置日志
logging.basicConfig(level=logging.INFO)
logger = logging.getLogger(__name__)


class {{skill_name_camel}}Skill:
    """{{skill_name}} 技能实现"""
    
    def __init__(self):
        """初始化技能"""
        self.skill_id = "{{skill_id}}"
        self.name = "{{skill_name}}"
        self.version = "{{skill_version}}"
        logger.info(f"Initialized {self.name} v{self.version}")
    
    def execute(self, inputs: Dict[str, Any]) -> Dict[str, Any]:
        """
        执行技能
        
        Args:
            inputs: 输入参数字典
            
        Returns:
            包含结果的字典
        """
        try:
            logger.info(f"Executing {self.name} with inputs: {inputs}")
            
            # TODO: 实现核心业务逻辑
            result = {
                "status": "success",
                "data": inputs,
                "message": f"Successfully executed {self.name}"
            }
            
            return result
        except Exception as e:
            logger.error(f"Error executing {self.name}: {str(e)}")
            return {
                "status": "error",
                "error": str(e),
                "message": f"Failed to execute {self.name}"
            }
    
    async def execute_async(self, inputs: Dict[str, Any]) -> Dict[str, Any]:
        """
        异步执行技能
        
        Args:
            inputs: 输入参数字典
            
        Returns:
            包含结果的字典
        """
        return self.execute(inputs)


# 模块级函数
skill = {{skill_name_camel}}Skill()


def execute(inputs: Dict[str, Any]) -> Dict[str, Any]:
    """模块级执行函数"""
    return skill.execute(inputs)


def main():
    """主函数用于本地测试"""
    test_input = {
        "message": "Hello {{skill_name}}"
    }
    result = execute(test_input)
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
)";
}

std::string SkillTemplate::GetPythonAdvancedTemplate() {
    return R"(#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
{{skill_name}} - {{skill_description}} (Advanced)

Author: {{author}}
Version: {{skill_version}}
"""

import asyncio
import logging
import json
from typing import Any, Dict, Optional, List
from concurrent.futures import ThreadPoolExecutor
from enum import Enum

# 配置日志
logging.basicConfig(level=logging.INFO)
logger = logging.getLogger(__name__)


class SkillStatus(Enum):
    """技能执行状态"""
    IDLE = "idle"
    RUNNING = "running"
    COMPLETED = "completed"
    FAILED = "failed"


class {{skill_name_camel}}AdvancedSkill:
    """{{skill_name}} 高级技能实现"""
    
    def __init__(self, max_workers: int = 5):
        """初始化技能"""
        self.skill_id = "{{skill_id}}"
        self.name = "{{skill_name}}"
        self.version = "{{skill_version}}"
        self.status = SkillStatus.IDLE
        self.executor = ThreadPoolExecutor(max_workers=max_workers)
        logger.info(f"Initialized {self.name} v{self.version} (Advanced)")
    
    def execute(self, inputs: Dict[str, Any]) -> Dict[str, Any]:
        """同步执行"""
        try:
            self.status = SkillStatus.RUNNING
            logger.info(f"Executing {self.name}")
            
            # TODO: 实现高级业务逻辑
            result = self._process(inputs)
            
            self.status = SkillStatus.COMPLETED
            return result
        except Exception as e:
            self.status = SkillStatus.FAILED
            logger.error(f"Error: {str(e)}")
            return self._error_response(str(e))
    
    async def execute_async(self, inputs: Dict[str, Any]) -> Dict[str, Any]:
        """异步执行"""
        loop = asyncio.get_event_loop()
        return await loop.run_in_executor(self.executor, self.execute, inputs)
    
    def _process(self, inputs: Dict[str, Any]) -> Dict[str, Any]:
        """处理逻辑"""
        return {
            "status": "success",
            "data": inputs,
            "message": f"Processed by {self.name}"
        }
    
    def _error_response(self, error: str) -> Dict[str, Any]:
        """生成错误响应"""
        return {
            "status": "error",
            "error": error,
            "message": f"Failed to execute {self.name}"
        }


# 全局技能实例
skill = {{skill_name_camel}}AdvancedSkill()


def execute(inputs: Dict[str, Any]) -> Dict[str, Any]:
    """执行函数"""
    return skill.execute(inputs)


async def execute_async(inputs: Dict[str, Any]) -> Dict[str, Any]:
    """异步执行函数"""
    return await skill.execute_async(inputs)


if __name__ == "__main__":
    # 测试
    test_input = {"message": "Test {{skill_name}}"}
    result = execute(test_input)
    print(json.dumps(result, indent=2))
)";
}

std::string SkillTemplate::GetNodeJsBasicTemplate() {
    return R"(/**
 * {{skill_name}} - {{skill_description}}
 * 
 * Author: {{author}}
 * Version: {{skill_version}}
 */

const fs = require('fs');
const path = require('path');

/**
 * {{skill_name}} 技能类
 */
class {{skill_name_camel}}Skill {
    constructor() {
        this.skillId = '{{skill_id}}';
        this.name = '{{skill_name}}';
        this.version = '{{skill_version}}';
        console.log(`Initialized ${this.name} v${this.version}`);
    }

    /**
     * 执行技能
     * @param {Object} inputs - 输入参数
     * @returns {Promise<Object>} 执行结果
     */
    async execute(inputs) {
        try {
            console.log(`Executing ${this.name} with inputs:`, inputs);
            
            // TODO: 实现核心业务逻辑
            const result = {
                status: 'success',
                data: inputs,
                message: `Successfully executed ${this.name}`
            };
            
            return result;
        } catch (error) {
            console.error(`Error executing ${this.name}:`, error);
            return {
                status: 'error',
                error: error.message,
                message: `Failed to execute ${this.name}`
            };
        }
    }
}

// 创建默认实例
const skill = new {{skill_name_camel}}Skill();

/**
 * 模块导出
 */
module.exports = {
    execute: (inputs) => skill.execute(inputs),
    skill: skill
};

// 本地测试
if (require.main === module) {
    const testInput = { message: 'Hello {{skill_name}}' };
    skill.execute(testInput).then(result => {
        console.log(JSON.stringify(result, null, 2));
    });
}
)";
}

std::string SkillTemplate::GetNodeJsAdvancedTemplate() {
    return R"(/**
 * {{skill_name}} - {{skill_description}} (Advanced)
 * 
 * Author: {{author}}
 * Version: {{skill_version}}
 */

const { EventEmitter } = require('events');
const { Worker } = require('worker_threads');
const path = require('path');

/**
 * 技能执行状态
 */
const SkillStatus = {
    IDLE: 'idle',
    RUNNING: 'running',
    COMPLETED: 'completed',
    FAILED: 'failed'
};

/**
 * {{skill_name}} 高级技能类
 */
class {{skill_name_camel}}AdvancedSkill extends EventEmitter {
    constructor(options = {}) {
        super();
        this.skillId = '{{skill_id}}';
        this.name = '{{skill_name}}';
        this.version = '{{skill_version}}';
        this.status = SkillStatus.IDLE;
        this.maxWorkers = options.maxWorkers || 5;
        this.workers = [];
        console.log(`Initialized ${this.name} v${this.version} (Advanced)`);
    }

    /**
     * 执行技能
     * @param {Object} inputs - 输入参数
     * @returns {Promise<Object>} 执行结果
     */
    async execute(inputs) {
        try {
            this.status = SkillStatus.RUNNING;
            this.emit('start', { name: this.name });
            
            const result = await this._process(inputs);
            
            this.status = SkillStatus.COMPLETED;
            this.emit('complete', { name: this.name });
            return result;
        } catch (error) {
            this.status = SkillStatus.FAILED;
            this.emit('error', error);
            return this._errorResponse(error.message);
        }
    }

    /**
     * 处理逻辑
     * @private
     */
    async _process(inputs) {
        return {
            status: 'success',
            data: inputs,
            message: `Processed by ${this.name}`
        };
    }

    /**
     * 错误响应
     * @private
     */
    _errorResponse(error) {
        return {
            status: 'error',
            error: error,
            message: `Failed to execute ${this.name}`
        };
    }

    /**
     * 清理资源
     */
    async cleanup() {
        for (const worker of this.workers) {
            await worker.terminate();
        }
        this.workers = [];
    }
}

// 创建默认实例
const skill = new {{skill_name_camel}}AdvancedSkill();

/**
 * 模块导出
 */
module.exports = {
    execute: (inputs) => skill.execute(inputs),
    skill: skill,
    SkillStatus: SkillStatus
};

// 本地测试
if (require.main === module) {
    const testInput = { message: 'Test {{skill_name}}' };
    skill.execute(testInput).then(result => {
        console.log(JSON.stringify(result, null, 2));
        skill.cleanup();
    });
}
)";
}

std::string SkillTemplate::GetCppBasicTemplate() {
    return R"(/**
 * {{skill_name}} - {{skill_description}}
 * 
 * Author: {{author}}
 * Version: {{skill_version}}
 */

#pragma once

#include <string>
#include <vector>
#include <memory>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

/**
 * {{skill_name}} C++技能实现
 */
class {{skill_name_camel}}Skill {
public:
    /**
     * 构造函数
     */
    {{skill_name_camel}}Skill() 
        : skill_id_("{{skill_id}}")
        , name_("{{skill_name}}")
        , version_("{{skill_version}}")
    {
        // TODO: 初始化
    }
    
    /**
     * 析构函数
     */
    virtual ~{{skill_name_camel}}Skill() = default;
    
    /**
     * 执行技能
     * @param inputs JSON格式的输入
     * @return 包含结果的JSON对象
     */
    virtual json Execute(const json& inputs) {
        try {
            // TODO: 实现核心逻辑
            json result;
            result["status"] = "success";
            result["data"] = inputs;
            result["message"] = "Successfully executed " + name_;
            return result;
        }
        catch (const std::exception& e) {
            json error;
            error["status"] = "error";
            error["error"] = e.what();
            error["message"] = "Failed to execute " + name_;
            return error;
        }
    }
    
    /**
     * 获取技能ID
     */
    const std::string& GetSkillId() const { return skill_id_; }
    
    /**
     * 获取技能名称
     */
    const std::string& GetName() const { return name_; }
    
    /**
     * 获取版本
     */
    const std::string& GetVersion() const { return version_; }

private:
    std::string skill_id_;
    std::string name_;
    std::string version_;
};

/**
 * C++接口导出函数
 */
extern "C" {
    {{skill_name_camel}}Skill* CreateSkill() {
        return new {{skill_name_camel}}Skill();
    }
    
    void DestroySkill({{skill_name_camel}}Skill* skill) {
        delete skill;
    }
}
)";
}

std::string SkillTemplate::GetCppAdvancedTemplate() {
    return R"(/**
 * {{skill_name}} - {{skill_description}} (Advanced)
 * 
 * Author: {{author}}
 * Version: {{skill_version}}
 */

#pragma once

#include <string>
#include <vector>
#include <memory>
#include <thread>
#include <atomic>
#include <memory>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

/**
 * 技能执行状态
 */
enum class SkillStatus {
    IDLE,
    RUNNING,
    COMPLETED,
    FAILED
};

/**
 * {{skill_name}} C++高级技能实现
 */
class {{skill_name_camel}}AdvancedSkill {
public:
    {{skill_name_camel}}AdvancedSkill(int max_workers = 5)
        : skill_id_("{{skill_id}}")
        , name_("{{skill_name}}")
        , version_("{{skill_version}}")
        , status_(SkillStatus::IDLE)
        , max_workers_(max_workers)
    {
        // TODO: 初始化
    }
    
    virtual ~{{skill_name_camel}}AdvancedSkill() {
        Cleanup();
    }
    
    /**
     * 执行技能（同步）
     */
    json Execute(const json& inputs) {
        status_ = SkillStatus::RUNNING;
        try {
            // TODO: 实现高级处理逻辑
            json result = Process(inputs);
            status_ = SkillStatus::COMPLETED;
            return result;
        }
        catch (const std::exception& e) {
            status_ = SkillStatus::FAILED;
            return ErrorResponse(e.what());
        }
    }
    
    /**
     * 获取当前状态
     */
    SkillStatus GetStatus() const {
        return status_;
    }

protected:
    /**
     * 处理逻辑
     */
    virtual json Process(const json& inputs) {
        json result;
        result["status"] = "success";
        result["data"] = inputs;
        result["message"] = "Processed by " + name_;
        return result;
    }
    
    /**
     * 错误响应
     */
    json ErrorResponse(const std::string& error) {
        json response;
        response["status"] = "error";
        response["error"] = error;
        response["message"] = "Failed to execute " + name_;
        return response;
    }

private:
    std::string skill_id_;
    std::string name_;
    std::string version_;
    std::atomic<SkillStatus> status_;
    int max_workers_;
    
    void Cleanup() {
        // TODO: 清理资源
    }
};

/**
 * C++接口导出
 */
extern "C" {
    {{skill_name_camel}}AdvancedSkill* CreateAdvancedSkill() {
        return new {{skill_name_camel}}AdvancedSkill();
    }
    
    void DestroyAdvancedSkill({{skill_name_camel}}AdvancedSkill* skill) {
        delete skill;
    }
}
)";
}

std::string SkillTemplate::GetBinaryWrapperTemplate() {
    return R"(#!/bin/bash
# {{skill_name}} - Binary Wrapper
# Version: {{skill_version}}
# Author: {{author}}

set -e

# Configuration
SKILL_ID="{{skill_id}}"
SKILL_NAME="{{skill_name}}"
BINARY_PATH="${BINARY_PATH:=/usr/local/bin/{{skill_id}}}"
LOG_FILE="${LOG_FILE:=/var/log/${SKILL_ID}.log}"

# Functions
log() {
    echo "[$(date +'%Y-%m-%d %H:%M:%S')] $*" >> "$LOG_FILE"
}

execute() {
    local input_file=$1
    local output_file=$2
    
    log "Executing $SKILL_NAME with input: $input_file"
    
    if [ ! -f "$BINARY_PATH" ]; then
        log "Error: Binary not found at $BINARY_PATH"
        exit 1
    fi
    
    # Execute the binary and capture output
    if "$BINARY_PATH" "$input_file" > "$output_file" 2>&1; then
        log "Execution completed successfully"
        exit 0
    else
        log "Execution failed with exit code $?"
        exit 1
    fi
}

# Main
log "Starting $SKILL_NAME ({{skill_version}})"
execute "$@"
)";
}

} // namespace cs
