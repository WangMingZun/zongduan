/**
 * @file SkillDiscovery.cpp
 * @brief 技能发现器实现
 */

#include "infrastructure/skills/registry/SkillDiscovery.h"
#include <fstream>

namespace cs {

// ============================================================================
// DiscoveryConfig 实现
// ============================================================================

DiscoveryConfig& DiscoveryConfig::AddScanPath(const std::string& path) {
    scan_paths.push_back(std::filesystem::path(path));
    return *this;
}

DiscoveryConfig& DiscoveryConfig::SetCatalogFile(const std::string& path) {
    catalog_file = path;
    return *this;
}

DiscoveryConfig& DiscoveryConfig::EnableAutoValidate(bool enable) {
    auto_validate = enable;
    return *this;
}

DiscoveryConfig& DiscoveryConfig::EnableRecursiveScan(bool enable) {
    recursive_scan = enable;
    return *this;
}

// ============================================================================
// SkillDiscovery 内部实现
// ============================================================================

class SkillDiscovery::Impl {
public:
    // 可以在这里添加私有成员
};

// ============================================================================
// SkillDiscovery 核心方法
// ============================================================================

SkillDiscovery::SkillDiscovery(SkillRegistry& registry)
    : registry_(registry), pimpl_(std::make_unique<Impl>()) {}

SkillDiscovery::~SkillDiscovery() = default;

std::vector<DiscoveryResult> SkillDiscovery::ScanDirectory(const std::filesystem::path& path) {
    std::vector<DiscoveryResult> results;
    
    if (!std::filesystem::exists(path)) {
        return results;
    }
    
    // 扫描目录中的 JSON 文件
    for (const auto& entry : std::filesystem::directory_iterator(path)) {
        if (entry.is_regular_file() && entry.path().extension() == ".json") {
            auto descriptor = LoadDescriptorFromFile(entry.path());
            if (descriptor) {
                results.push_back(DiscoveryResult::Success(
                    descriptor->GetSkillId(), *descriptor));
                discovered_count_++;
            } else {
                results.push_back(DiscoveryResult::Error(
                    entry.path().string(), "Failed to load descriptor"));
                failed_count_++;
            }
        }
    }
    
    return results;
}

std::vector<DiscoveryResult> SkillDiscovery::LoadFromConfig(
    const std::filesystem::path& config_path) {
    
    std::vector<DiscoveryResult> results;
    
    if (!std::filesystem::exists(config_path)) {
        return results;
    }
    
    try {
        std::ifstream file(config_path);
        nlohmann::json catalog_json;
        file >> catalog_json;
        
        auto descriptors = ParseSkillCatalog(catalog_json);
        
        for (const auto& desc : descriptors) {
            results.push_back(DiscoveryResult::Success(desc.GetSkillId(), desc));
            discovered_count_++;
        }
    } catch (...) {
        results.push_back(DiscoveryResult::Error(
            config_path.string(), "Failed to parse catalog file"));
        failed_count_++;
    }
    
    return results;
}

std::vector<DiscoveryResult> SkillDiscovery::DiscoverAll(const DiscoveryConfig& config) {
    std::vector<DiscoveryResult> all_results;
    
    // 从配置文件加载
    if (!config.catalog_file.empty()) {
        auto results = LoadFromConfig(config.catalog_file);
        all_results.insert(all_results.end(), results.begin(), results.end());
    }
    
    // 扫描目录
    for (const auto& path : config.scan_paths) {
        auto results = ScanDirectory(path);
        all_results.insert(all_results.end(), results.begin(), results.end());
    }
    
    return all_results;
}

Result<void> SkillDiscovery::ValidateSkill(const SkillDescriptor& descriptor) {
    // 验证技能 ID
    if (descriptor.GetSkillId().empty()) {
        return Result<void>::Error("Empty skill ID");
    }
    
    // 验证名称
    if (descriptor.GetName().empty()) {
        return Result<void>::Error("Empty skill name");
    }
    
    // 验证版本
    auto version_opt = SemanticVersion::Parse(descriptor.GetVersion());
    if (!version_opt.has_value()) {
        return Result<void>::Error("Invalid version format: " + descriptor.GetVersion());
    }
    
    // 验证质量要求
    if (descriptor.GetMinAccuracy() < 0.0 || descriptor.GetMinAccuracy() > 1.0) {
        return Result<void>::Error("Invalid min_accuracy value");
    }
    
    if (descriptor.GetMaxLatencyMs() <= 0) {
        return Result<void>::Error("Invalid max_latency_ms value");
    }
    
    return Result<void>::Success();
}

Result<void> SkillDiscovery::HotReload(const std::string& skill_id) {
    // 先注销旧技能
    if (registry_.IsRegistered(skill_id)) {
        auto result = registry_.UnregisterSkill(skill_id);
        if (!result.IsSuccess()) {
            return result;
        }
    }
    
    // TODO: 重新加载技能
    return Result<void>::Success();
}

// ============================================================================
// 辅助方法
// ============================================================================

std::optional<SkillDescriptor> SkillDiscovery::LoadDescriptorFromFile(
    const std::filesystem::path& file_path) {
    
    try {
        std::ifstream file(file_path);
        nlohmann::json json;
        file >> json;
        
        return SkillDescriptor::FromJson(json);
    } catch (...) {
        return std::nullopt;
    }
}

std::vector<SkillDescriptor> SkillDiscovery::ParseSkillCatalog(
    const nlohmann::json& catalog_json) {
    
    std::vector<SkillDescriptor> descriptors;
    
    try {
        if (catalog_json.is_array()) {
            for (const auto& item : catalog_json) {
                auto desc = SkillDescriptor::FromJson(item);
                descriptors.push_back(desc);
            }
        } else if (catalog_json.is_object() && catalog_json.contains("skills")) {
            for (const auto& item : catalog_json["skills"]) {
                auto desc = SkillDescriptor::FromJson(item);
                descriptors.push_back(desc);
            }
        }
    } catch (...) {
        // 解析失败，返回空列表
    }
    
    return descriptors;
}

SkillRuntimePtr SkillDiscovery::CreateRuntime(const SkillDescriptor& descriptor) {
    // 根据运行时名称创建对应的运行时
    const auto& runtime_name = descriptor.GetRuntime();
    
    if (runtime_name.find("python") != std::string::npos) {
        return CreatePythonRuntime();
    }
    
    if (runtime_name.find("node") != std::string::npos) {
        return CreateNodeRuntime();
    }
    
    // 默认使用 Python 运行时
    return CreatePythonRuntime();
}

std::shared_ptr<ISkill> SkillDiscovery::CreateSkill(const SkillDescriptor& descriptor) {
    // TODO: 根据技能类型创建具体的技能实例
    // 这需要根据实际的技能实现来定制
    (void)descriptor;
    return nullptr;
}

} // namespace cs
