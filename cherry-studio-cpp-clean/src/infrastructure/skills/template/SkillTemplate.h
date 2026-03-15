#pragma once
/**
 * @file SkillTemplate.h
 * @brief 技能模板系统 - 提供预定义模板和代码生成功能
 * 
 * 用途：
 * 1. 定义多种语言和运行时的技能模板
 * 2. 基于模板生成技能框架代码
 * 3. 支持参数化配置和自定义template
 * 4. 快速技能原型开发
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include "../SkillDescriptor.h"
#include "../../Result.h"
#include <map>
#include <memory>

namespace cs {

/**
 * @brief 模板参数项
 */
struct TemplateParameter {
    std::string name;              // 参数名称
    std::string type;              // 参数类型 (string, number, boolean, path)
    std::string description;       // 参数描述
    std::string default_value;     // 默认值
    bool required{true};           // 是否必须
    std::vector<std::string> options;  // 可选值列表
};

/**
 * @brief 技能模板类
 * 
 * 提供基于模板的代码生成和技能框架创建
 */
class SkillTemplate {
public:
    /**
     * @brief 模板类型枚举
     */
    enum class TemplateType {
        PYTHON_BASIC,        // Python 基础模板
        PYTHON_ADVANCED,     // Python 高级模板
        NODEJS_BASIC,        // Node.js 基础模板
        NODEJS_ADVANCED,     // Node.js 高级模板
        CPP_BASIC,          // C++ 基础模板
        CPP_ADVANCED,       // C++ 高级模板
        BINARY_WRAPPER,     // 二进制包装器模板
        WASM_TEMPLATE,      // WebAssembly 模板
        CUSTOM              // 自定义模板
    };
    
    /**
     * @brief 构造函数
     * @param template_type 模板类型
     * @param runtime_type 运行时类型
     */
    SkillTemplate(TemplateType template_type, RuntimeType runtime_type);
    
    /**
     * @brief 获取默认模板
     * @param runtime 运行时类型
     * @return Result<std::shared_ptr<SkillTemplate>> 返回模板实例
     */
    static Result<std::shared_ptr<SkillTemplate>> GetDefaultTemplate(RuntimeType runtime);
    
    /**
     * @brief 创建自定义模板
     * @param template_id 模板标识符
     * @param template_code 模板代码
     * @return Result<std::shared_ptr<SkillTemplate>> 返回模板实例
     */
    static Result<std::shared_ptr<SkillTemplate>> CreateCustomTemplate(
        const std::string& template_id,
        const std::string& template_code
    );
    
    /**
     * @brief 生成技能代码框架
     * @param descriptor 技能描述符
     * @return Result<std::string> 返回生成的代码
     */
    Result<std::string> Generate(const SkillDescriptor& descriptor);
    
    /**
     * @brief 生成包含参数的代码框架
     * @param descriptor 技能描述符
     * @param parameters 模板参数字典
     * @return Result<std::string> 返回生成的代码
     */
    Result<std::string> GenerateWithParameters(
        const SkillDescriptor& descriptor,
        const std::map<std::string, std::string>& parameters
    );
    
    /**
     * @brief 验证模板格式
     * @param template_str 模板字符串
     * @return true 格式有效
     */
    bool ValidateTemplate(const std::string& template_str);
    
    /**
     * @brief 获取模板参数定义
     * @return 参数列表
     */
    std::vector<TemplateParameter> GetParameters() const;
    
    /**
     * @brief 添加模板参数
     * @param param 参数定义
     */
    void AddParameter(const TemplateParameter& param);
    
    /**
     * @brief 获取模板类型
     */
    TemplateType GetTemplateType() const { return template_type_; }
    
    /**
     * @brief 获取运行时类型
     */
    RuntimeType GetRuntimeType() const { return runtime_type_; }
    
    /**
     * @brief 获取模板标识符
     */
    const std::string& GetTemplateId() const { return template_id_; }
    
    /**
     * @brief 获取模板摘要
     */
    const std::string& GetDescription() const { return description_; }
    
private:
    TemplateType template_type_;
    RuntimeType runtime_type_;
    std::string template_id_;
    std::string description_;
    std::string template_code_;
    std::vector<TemplateParameter> parameters_;
    
    /**
     * @brief 初始化内置模板
     */
    void InitializeBuiltinTemplate();
    
    /**
     * @brief 替换模板变量
     * @param code 模板代码
     * @param descriptor 技能描述符
     * @param parameters 额外参数字典
     * @return 替换后的代码
     */
    std::string ReplaceVariables(
        const std::string& code,
        const SkillDescriptor& descriptor,
        const std::map<std::string, std::string>& parameters = {}
    );
    
    /**
     * @brief 获取 Python 基础模板
     */
    static std::string GetPythonBasicTemplate();
    
    /**
     * @brief 获取 Python 高级模板
     */
    static std::string GetPythonAdvancedTemplate();
    
    /**
     * @brief 获取 Node.js 基础模板
     */
    static std::string GetNodeJsBasicTemplate();
    
    /**
     * @brief 获取 Node.js 高级模板
     */
    static std::string GetNodeJsAdvancedTemplate();
    
    /**
     * @brief 获取 C++ 基础模板
     */
    static std::string GetCppBasicTemplate();
    
    /**
     * @brief 获取 C++ 高级模板
     */
    static std::string GetCppAdvancedTemplate();
    
    /**
     * @brief 获取二进制包装器模板
     */
    static std::string GetBinaryWrapperTemplate();
};

} // namespace cs
