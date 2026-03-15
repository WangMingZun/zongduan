#pragma once
/**
 * @file SkillRegistry.h
 * @brief 技能注册表 - 统一存储和管理所有技能
 * 
 * 核心功能：
 * 1. 技能的集中注册和管理
 * 2. 按 ID/名称/标签查询技能
 * 3. 技能生命周期管理（注册/更新/注销）
 * 4. 线程安全的并发访问
 * 
 * 设计原则：
 * - 单例模式（全局唯一注册表）
 * - 读写锁优化（多读少写场景）
 * - RAII 资源管理
 * - 事件通知机制
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include "infrastructure/skills/ISkill.h"
#include "infrastructure/skills/SkillDescriptor.h"
#include "infrastructure/skills/runtimes/ISkillRuntime.h"
#include <shared_mutex>
#include <functional>
#include <vector>

namespace cs {

/**
 * @brief 技能注册信息
 */
struct SkillRegistration {
    SkillDescriptor descriptor;           // 技能描述符
    SkillRuntimePtr runtime;              // 运行时实例
    std::shared_ptr<ISkill> skill;        // 技能实例
    bool enabled{true};                   // 是否启用
    std::chrono::system_clock::time_point registered_at;  // 注册时间
    
    SkillRegistration() = default;
    SkillRegistration(const SkillDescriptor& desc, 
                     const SkillRuntimePtr& rt,
                     const std::shared_ptr<ISkill>& sk)
        : descriptor(desc), runtime(rt), skill(sk) {}
};

/**
 * @brief 技能查询过滤器
 */
struct SkillQuery {
    std::optional<std::string> id;             // 按 ID 过滤
    std::optional<std::string> name;           // 按名称过滤
    std::optional<std::vector<std::string>> tags;  // 按标签过滤
    std::optional<std::string> category;       // 按类别过滤
    std::optional<bool> enabled_only;          // 只查询启用的技能
    std::optional<double> min_accuracy;        // 最小精度要求
    std::optional<int> max_latency_ms;         // 最大延迟要求
    
    /**
     * @brief 构建查询
     */
    static SkillQuery Builder() {
        return SkillQuery();
    }
    
    /**
     * @brief 按 ID 过滤
     */
    SkillQuery& WithId(const std::string& id) {
        this->id = id;
        return *this;
    }
    
    /**
     * @brief 按标签过滤
     */
    SkillQuery& WithTags(const std::vector<std::string>& tags) {
        this->tags = tags;
        return *this;
    }
    
    /**
     * @brief 按质量要求过滤
     */
    SkillQuery& WithQualityRequirements(double min_accuracy, int max_latency_ms) {
        this->min_accuracy = min_accuracy;
        this->max_latency_ms = max_latency_ms;
        return *this;
    }
};

/**
 * @brief 技能注册表事件回调
 */
using SkillRegisteredCallback = std::function<void(const std::string& skill_id)>;
using SkillUnregisteredCallback = std::function<void(const std::string& skill_id)>;
using SkillUpdatedCallback = std::function<void(const std::string& skill_id)>;

/**
 * @brief 技能注册表类（单例模式）
 * 
 * 使用示例：
 * ```cpp
 * auto& registry = SkillRegistry::GetInstance();
 * 
 * // 注册技能
 * registry.RegisterSkill("calculator", descriptor, runtime, skill);
 * 
 * // 查询技能
 * auto skill = registry.GetSkill("calculator");
 * if (skill) {
 *     auto result = skill->Execute(input, context);
 * }
 * 
 * // 批量查询
 * auto skills = registry.QuerySkills(SkillQuery::Builder().WithTags({"vision"}));
 * ```
 */
class SkillRegistry {
public:
    /**
     * @brief 获取全局单例
     */
    static SkillRegistry& GetInstance();
    
    /**
     * @brief 禁止拷贝和移动
     */
    SkillRegistry(const SkillRegistry&) = delete;
    SkillRegistry& operator=(const SkillRegistry&) = delete;
    SkillRegistry(SkillRegistry&&) = delete;
    SkillRegistry& operator=(SkillRegistry&&) = delete;
    
    /**
     * @brief 注册技能
     * 
     * @param skill_id 技能 ID
     * @param descriptor 技能描述符
     * @param runtime 运行时实例
     * @param skill 技能实例
     * @return Result<void> 注册结果
     */
    Result<void> RegisterSkill(
        const std::string& skill_id,
        const SkillDescriptor& descriptor,
        const SkillRuntimePtr& runtime,
        const std::shared_ptr<ISkill>& skill);
    
    /**
     * @brief 注销技能
     * 
     * @param skill_id 技能 ID
     * @return Result<void> 注销结果
     */
    Result<void> UnregisterSkill(const std::string& skill_id);
    
    /**
     * @brief 获取技能
     * 
     * @param skill_id 技能 ID
     * @return 技能实例（如果不存在返回 nullptr）
     */
    std::shared_ptr<ISkill> GetSkill(const std::string& skill_id) const;
    
    /**
     * @brief 获取技能注册信息
     * 
     * @param skill_id 技能 ID
     * @return 注册信息（如果不存在返回 nullptr）
     */
    std::shared_ptr<SkillRegistration> GetSkillInfo(const std::string& skill_id) const;
    
    /**
     * @brief 查询技能列表
     * 
     * @param query 查询条件
     * @return 符合条件的技能列表
     */
    std::vector<std::shared_ptr<ISkill>> QuerySkills(const SkillQuery& query) const;
    
    /**
     * @brief 获取所有技能
     * 
     * @return 所有技能的 ID 列表
     */
    std::vector<std::string> GetAllSkillIds() const;
    
    /**
     * @brief 检查技能是否已注册
     * 
     * @param skill_id 技能 ID
     * @return true=已注册，false=未注册
     */
    bool IsRegistered(const std::string& skill_id) const;
    
    /**
     * @brief 获取注册的技能数量
     * 
     * @return 技能数量
     */
    size_t GetSkillCount() const;
    
    /**
     * @brief 启用/禁用技能
     * 
     * @param skill_id 技能 ID
     * @param enabled true=启用，false=禁用
     * @return Result<void> 操作结果
     */
    Result<void> SetSkillEnabled(const std::string& skill_id, bool enabled);
    
    /**
     * @brief 检查技能是否已启用
     * 
     * @param skill_id 技能 ID
     * @return true=已启用，false=已禁用
     */
    bool IsSkillEnabled(const std::string& skill_id) const;
    
    /**
     * @brief 注册事件回调
     */
    void OnSkillRegistered(SkillRegisteredCallback callback);
    void OnSkillUnregistered(SkillUnregisteredCallback callback);
    void OnSkillUpdated(SkillUpdatedCallback callback);
    
    /**
     * @brief 清空所有注册
     */
    void Clear();
    
private:
    /**
     * @brief 私有构造函数（单例模式）
     */
    SkillRegistry() = default;
    ~SkillRegistry() = default;
    
    /**
     * @brief 内部实现类
     */
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
