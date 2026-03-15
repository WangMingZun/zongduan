/**
 * @file SkillBuilder.cpp
 * @brief 技能构建器实现
 */

#include "SkillBuilder.h"

namespace cs {

// ============================================================================
// SkillBuilder 静态方法
// ============================================================================

SkillBuilder SkillBuilder::Create() {
    return SkillBuilder();
}

// ============================================================================
// SkillBuilder 链式调用方法
// ============================================================================

SkillBuilder& SkillBuilder::WithId(const std::string& skill_id) {
    descriptor_.SetSkillId(skill_id);
    return *this;
}

SkillBuilder& SkillBuilder::WithName(const std::string& name) {
    descriptor_.SetName(name);
    return *this;
}

SkillBuilder& SkillBuilder::WithDescription(const std::string& description) {
    descriptor_.SetDescription(description);
    return *this;
}

SkillBuilder& SkillBuilder::WithVersion(const std::string& version) {
    descriptor_.SetVersion(version);
    return *this;
}

SkillBuilder& SkillBuilder::WithRuntime(RuntimeType runtime) {
    // 将 RuntimeType 转换为字符串
    switch (runtime) {
        case RuntimeType::PYTHON:
            descriptor_.SetRuntime("python");
            break;
        case RuntimeType::NODEJS:
            descriptor_.SetRuntime("nodejs");
            break;
        case RuntimeType::CPP_NATIVE:
            descriptor_.SetRuntime("cpp");
            break;
        case RuntimeType::BINARY:
            descriptor_.SetRuntime("binary");
            break;
        case RuntimeType::WEBASSEMBLY:
            descriptor_.SetRuntime("wasm");
            break;
        default:
            descriptor_.SetRuntime("python");  // 默认使用 Python
    }
    return *this;
}

SkillBuilder& SkillBuilder::WithRuntimeName(const std::string& runtime_name) {
    descriptor_.SetRuntime(runtime_name);
    return *this;
}

SkillBuilder& SkillBuilder::WithQuality(double min_accuracy, int max_latency_ms) {
    descriptor_.SetMinAccuracy(min_accuracy);
    descriptor_.SetMaxLatencyMs(max_latency_ms);
    descriptor_.SetRequireConfidence(true);  // 巧手模式强制要求置信度
    return *this;
}

SkillBuilder& SkillBuilder::WithDependency(const std::string& dependency_id,
                                          const std::string& version_constraint) {
    dependencies_.emplace_back(dependency_id, version_constraint);
    return *this;
}

SkillBuilder& SkillBuilder::WithResourcePath(const std::string& resource_path) {
    resources_.push_back(resource_path);
    return *this;
}

SkillBuilder& SkillBuilder::WithTags(const std::vector<std::string>& tags) {
    for (const auto& tag : tags) {
        descriptor_.AddTag(tag);
    }
    return *this;
}

SkillBuilder& SkillBuilder::WithPermissions(const std::vector<std::string>& permissions) {
    for (const auto& perm : permissions) {
        descriptor_.AddPermission(perm);
    }
    return *this;
}

// ============================================================================
// SkillBuilder 构建和验证方法
// ============================================================================

Result<SkillDescriptor> SkillBuilder::Build() const {
    // 创建临时副本用于验证
    SkillBuilder temp = *this;
    temp.ApplyDefaults();
    
    // 验证必填字段
    if (!temp.ValidateRequiredFields()) {
        return Result<SkillDescriptor>::Error("Missing required fields");
    }
    
    // 验证格式
    if (!temp.ValidateFormats()) {
        return Result<SkillDescriptor>::Error("Invalid field format");
    }
    
    // 设置依赖关系到描述符
    temp.descriptor_.ClearDependencies();
    for (const auto& dep : temp.dependencies_) {
        temp.descriptor_.AddDependency(dep.skill_id);
        if (!dep.version_constraint.empty()) {
            // 这里可以存储版本约束到某个地方
            // 简化处理，暂时忽略
        }
    }
    
    // 设置资源
    temp.descriptor_.SetResources(temp.resources_);
    
    return Result<SkillDescriptor>::Success(temp.descriptor_);
}

void SkillBuilder::Reset() {
    descriptor_ = SkillDescriptor();
    dependencies_.clear();
    resources_.clear();
}

bool SkillBuilder::ValidateRequiredFields() const {
    // 检查必填字段
    if (descriptor_.GetSkillId().empty()) {
        return false;
    }
    if (descriptor_.GetName().empty()) {
        return false;
    }
    if (descriptor_.GetDescription().empty()) {
        return false;
    }
    if (descriptor_.GetVersion().empty()) {
        return false;
    }
    if (descriptor_.GetRuntime().empty()) {
        return false;
    }
    
    return true;
}

bool SkillBuilder::ValidateFormats() const {
    // 验证版本格式
    auto version_opt = SemanticVersion::Parse(descriptor_.GetVersion());
    if (!version_opt.has_value()) {
        return false;
    }
    
    // 验证质量要求范围
    if (descriptor_.GetMinAccuracy() < 0.0 || descriptor_.GetMinAccuracy() > 1.0) {
        return false;
    }
    if (descriptor_.GetMaxLatencyMs() <= 0) {
        return false;
    }
    
    // 验证技能 ID 格式（简单检查）
    const auto& skill_id = descriptor_.GetSkillId();
    if (skill_id.find(' ') != std::string::npos) {
        return false;  // ID 不能包含空格
    }
    
    return true;
}

void SkillBuilder::ApplyDefaults() {
    // 如果版本未设置，默认为 1.0.0
    if (descriptor_.GetVersion().empty()) {
        descriptor_.SetVersion("1.0.0");
    }
    
    // 如果运行时未设置，默认为 Python
    if (descriptor_.GetRuntime().empty()) {
        descriptor_.SetRuntime("python");
    }
    
    // 如果质量要求未设置，使用巧手模式标准
    if (descriptor_.GetMinAccuracy() == 0.0) {
        descriptor_.SetMinAccuracy(0.95);
    }
    if (descriptor_.GetMaxLatencyMs() == 0) {
        descriptor_.SetMaxLatencyMs(1000);
    }
    
    // 默认启用置信度要求
    if (!descriptor_.GetRequireConfidence()) {
        descriptor_.SetRequireConfidence(true);
    }
}

} // namespace cs
