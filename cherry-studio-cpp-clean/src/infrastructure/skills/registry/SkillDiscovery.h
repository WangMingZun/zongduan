#pragma once
/**
 * @file SkillDiscovery.h
 * @brief 技能发现器 - 自动发现和加载技能
 * 
 * 核心功能：
 * 1. 从文件系统扫描技能
 * 2. 从配置文件加载技能描述
 * 3. 验证技能的有效性
 * 4. 支持热插拔（动态加载/卸载）
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include "infrastructure/skills/registry/SkillRegistry.h"
#include <filesystem>
#include <vector>

namespace cs {

/**
 * @brief 技能发现结果
 */
struct DiscoveryResult {
    std::string skill_id;
    bool success{false};
    std::string error_message;
    SkillDescriptor descriptor;
    
    static DiscoveryResult Success(const std::string& id, const SkillDescriptor& desc) {
        DiscoveryResult result;
        result.skill_id = id;
        result.success = true;
        result.descriptor = desc;
        return result;
    }
    
    static DiscoveryResult Error(const std::string& id, const std::string& msg) {
        DiscoveryResult result;
        result.skill_id = id;
        result.success = false;
        result.error_message = msg;
        return result;
    }
};

/**
 * @brief 技能发现器配置
 */
struct DiscoveryConfig {
    std::vector<std::filesystem::path> scan_paths;      // 扫描路径列表
    std::string catalog_file;                            // 技能目录文件路径
    bool auto_validate{true};                           // 自动验证技能
    bool recursive_scan{true};                          // 递归扫描子目录
    std::vector<std::string> file_patterns{"*.json"};   // 文件匹配模式
    
    DiscoveryConfig& AddScanPath(const std::string& path);
    DiscoveryConfig& SetCatalogFile(const std::string& path);
    DiscoveryConfig& EnableAutoValidate(bool enable = true);
    DiscoveryConfig& EnableRecursiveScan(bool enable = true);
};

/**
 * @brief 技能发现器类
 * 
 * 使用示例：
 * ```cpp
 * auto& registry = SkillRegistry::GetInstance();
 * SkillDiscovery discovery(registry);
 * 
 * // 配置发现器
 * DiscoveryConfig config;
 * config.AddScanPath("./skills")
 *       .SetCatalogFile("./skills/premium_catalog.json");
 * 
 * // 开始发现
 * auto results = discovery.DiscoverAll(config);
 * 
 * for (const auto& result : results) {
 *     if (result.success) {
 *         std::cout << "发现技能：" << result.skill_id << std::endl;
 *     }
 * }
 * ```
 */
class SkillDiscovery {
public:
    /**
     * @brief 构造函数
     * @param registry 技能注册表引用
     */
    explicit SkillDiscovery(SkillRegistry& registry);
    ~SkillDiscovery();
    
    /**
     * @brief 扫描目录发现技能
     * 
     * @param path 扫描路径
     * @return 发现结果列表
     */
    std::vector<DiscoveryResult> ScanDirectory(const std::filesystem::path& path);
    
    /**
     * @brief 从配置文件加载技能
     * 
     * @param config_path 配置文件路径（JSON 格式）
     * @return 发现结果列表
     */
    std::vector<DiscoveryResult> LoadFromConfig(const std::filesystem::path& config_path);
    
    /**
     * @brief 使用配置进行完整发现
     * 
     * @param config 发现器配置
     * @return 所有发现结果
     */
    std::vector<DiscoveryResult> DiscoverAll(const DiscoveryConfig& config);
    
    /**
     * @brief 验证技能描述符
     * 
     * @param descriptor 技能描述符
     * @return Result<void> 验证结果
     */
    Result<void> ValidateSkill(const SkillDescriptor& descriptor);
    
    /**
     * @brief 热重载技能
     * 
     * @param skill_id 技能 ID
     * @return Result<void> 重载结果
     */
    Result<void> HotReload(const std::string& skill_id);
    
    /**
     * @brief 获取已发现的技能数量
     */
    size_t GetDiscoveredCount() const { return discovered_count_; }
    
    /**
     * @brief 获取失败的发现数量
     */
    size_t GetFailedCount() const { return failed_count_; }
    
private:
    SkillRegistry& registry_;
    size_t discovered_count_{0};
    size_t failed_count_{0};
    
    class Impl;
    std::unique_ptr<Impl> pimpl_;
    
    /**
     * @brief 从 JSON 文件加载技能描述符
     */
    std::optional<SkillDescriptor> LoadDescriptorFromFile(
        const std::filesystem::path& file_path);
    
    /**
     * @brief 解析技能目录配置
     */
    std::vector<SkillDescriptor> ParseSkillCatalog(
        const nlohmann::json& catalog_json);
    
    /**
     * @brief 创建运行时实例
     */
    SkillRuntimePtr CreateRuntime(const SkillDescriptor& descriptor);
    
    /**
     * @brief 创建技能实例
     */
    std::shared_ptr<ISkill> CreateSkill(const SkillDescriptor& descriptor);
};

} // namespace cs
