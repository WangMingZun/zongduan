#pragma once
/**
 * @file SkillBuilder.h
 * @brief 技能构建器 - 流式 API 创建技能描述符
 * 
 * 使用 Builder 模式提供流畅的链式调用接口
 * 支持自动验证和默认值填充
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include "../SkillDescriptor.h"
#include "../registry/SemanticVersion.h"
#include "../../Result.h"
#include <vector>

namespace cs {

/**
 * @brief 技能依赖项
 */
struct SkillDependencyItem {
    std::string skill_id;
    std::string version_constraint;
    
    SkillDependencyItem() = default;
    SkillDependencyItem(const std::string& id, const std::string& constraint)
        : skill_id(id), version_constraint(constraint) {}
};

/**
 * @brief 技能构建器类
 * 
 * 使用示例：
 * ```cpp
 * auto descriptor = SkillBuilder::Create()
 *     .WithId("vision.image_analysis")
 *     .WithName("图像分析")
 *     .WithDescription("分析图像内容")
 *     .WithVersion("1.0.0")
 *     .WithRuntime(RuntimeType::PYTHON)
 *     .WithQuality(0.95, 1000)
 *     .WithDependency("opencv", "^4.0.0")
 *     .Build();
 * ```
 */
class SkillBuilder {
public:
    /**
     * @brief 创建构建器实例
     */
    static SkillBuilder Create();
    
    /**
     * @brief 设置技能 ID
     * @param skill_id 技能唯一标识符
     * @return 构建器引用（支持链式调用）
     */
    SkillBuilder& WithId(const std::string& skill_id);
    
    /**
     * @brief 设置技能名称
     * @param name 技能显示名称
     * @return 构建器引用
     */
    SkillBuilder& WithName(const std::string& name);
    
    /**
     * @brief 设置技能描述
     * @param description 技能详细描述
     * @return 构建器引用
     */
    SkillBuilder& WithDescription(const std::string& description);
    
    /**
     * @brief 设置技能版本
     * @param version 语义化版本号（如 "1.0.0"）
     * @return 构建器引用
     */
    SkillBuilder& WithVersion(const std::string& version);
    
    /**
     * @brief 设置运行时类型
     * @param runtime 运行时类型
     * @return 构建器引用
     */
    SkillBuilder& WithRuntime(RuntimeType runtime);
    
    /**
     * @brief 设置运行时名称
     * @param runtime_name 运行时名称字符串
     * @return 构建器引用
     */
    SkillBuilder& WithRuntimeName(const std::string& runtime_name);
    
    /**
     * @brief 设置质量要求
     * @param min_accuracy 最小精度（0.0-1.0）
     * @param max_latency_ms 最大延迟（毫秒）
     * @return 构建器引用
     */
    SkillBuilder& WithQuality(double min_accuracy, int max_latency_ms);
    
    /**
     * @brief 添加依赖项
     * @param dependency_id 依赖的技能 ID
     * @param version_constraint 版本约束（可选，如 "^1.0.0"）
     * @return 构建器引用
     */
    SkillBuilder& WithDependency(const std::string& dependency_id,
                                const std::string& version_constraint = "");
    
    /**
     * @brief 设置资源路径
     * @param resource_path 资源文件路径
     * @return 构建器引用
     */
    SkillBuilder& WithResourcePath(const std::string& resource_path);
    
    /**
     * @brief 设置标签列表
     * @param tags 标签列表
     * @return 构建器引用
     */
    SkillBuilder& WithTags(const std::vector<std::string>& tags);
    
    /**
     * @brief 设置权限要求
     * @param permissions 权限列表
     * @return 构建器引用
     */
    SkillBuilder& WithPermissions(const std::vector<std::string>& permissions);
    
    /**
     * @brief 构建技能描述符
     * @return Result<SkillDescriptor> 构建结果
     */
    Result<SkillDescriptor> Build() const;
    
    /**
     * @brief 重置构建器状态
     */
    void Reset();
    
private:
    SkillDescriptor descriptor_;
    std::vector<SkillDependencyItem> dependencies_;
    std::vector<std::string> resources_;
    
    /**
     * @brief 验证必填字段
     */
    bool ValidateRequiredFields() const;
    
    /**
     * @brief 验证格式正确性
     */
    bool ValidateFormats() const;
    
    /**
     * @brief 应用默认值
     */
    void ApplyDefaults();
};

} // namespace cs
