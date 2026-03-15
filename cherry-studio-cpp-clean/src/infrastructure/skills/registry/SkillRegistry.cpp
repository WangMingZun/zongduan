/**
 * @file SkillRegistry.cpp
 * @brief 技能注册表实现
 */

#include "infrastructure/skills/registry/SkillRegistry.h"
#include <mutex>

namespace cs {

// ============================================================================
// SkillRegistry 内部实现
// ============================================================================

class SkillRegistry::Impl {
public:
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, SkillRegistration> skills_;
    
    std::vector<SkillRegisteredCallback> registered_callbacks_;
    std::vector<SkillUnregisteredCallback> unregistered_callbacks_;
    std::vector<SkillUpdatedCallback> updated_callbacks_;
};

// ============================================================================
// SkillRegistry 单例实现
// ============================================================================

SkillRegistry& SkillRegistry::GetInstance() {
    static SkillRegistry instance;
    return instance;
}

SkillRegistry::SkillRegistry() : pimpl_(std::make_unique<Impl>()) {}

SkillRegistry::~SkillRegistry() = default;

// ============================================================================
// 核心方法实现
// ============================================================================

Result<void> SkillRegistry::RegisterSkill(
    const std::string& skill_id,
    const SkillDescriptor& descriptor,
    const SkillRuntimePtr& runtime,
    const std::shared_ptr<ISkill>& skill) {
    
    std::unique_lock lock(pimpl_->mutex_);
    
    if (pimpl_->skills_.find(skill_id) != pimpl_->skills_.end()) {
        return Result<void>::Error("Skill already registered: " + skill_id);
    }
    
    SkillRegistration registration(descriptor, runtime, skill);
    registration.registered_at = std::chrono::system_clock::now();
    
    pimpl_->skills_[skill_id] = std::move(registration);
    
    // 通知回调
    for (auto& callback : pimpl_->registered_callbacks_) {
        callback(skill_id);
    }
    
    return Result<void>::Success();
}

Result<void> SkillRegistry::UnregisterSkill(const std::string& skill_id) {
    std::unique_lock lock(pimpl_->mutex_);
    
    auto it = pimpl_->skills_.find(skill_id);
    if (it == pimpl_->skills_.end()) {
        return Result<void>::Error("Skill not found: " + skill_id);
    }
    
    pimpl_->skills_.erase(it);
    
    // 通知回调
    for (auto& callback : pimpl_->unregistered_callbacks_) {
        callback(skill_id);
    }
    
    return Result<void>::Success();
}

std::shared_ptr<ISkill> SkillRegistry::GetSkill(const std::string& skill_id) const {
    std::shared_lock lock(pimpl_->mutex_);
    
    auto it = pimpl_->skills_.find(skill_id);
    if (it != pimpl_->skills_.end()) {
        return it->second.skill;
    }
    
    return nullptr;
}

std::shared_ptr<SkillRegistration> SkillRegistry::GetSkillInfo(const std::string& skill_id) const {
    std::shared_lock lock(pimpl_->mutex_);
    
    auto it = pimpl_->skills_.find(skill_id);
    if (it != pimpl_->skills_.end()) {
        return std::make_shared<SkillRegistration>(it->second);
    }
    
    return nullptr;
}

std::vector<std::shared_ptr<ISkill>> SkillRegistry::QuerySkills(const SkillQuery& query) const {
    std::shared_lock lock(pimpl_->mutex_);
    
    std::vector<std::shared_ptr<ISkill>> results;
    
    for (const auto& [id, registration] : pimpl_->skills_) {
        bool match = true;
        
        // 按 ID 过滤
        if (query.id.has_value() && id != query.id.value()) {
            match = false;
        }
        
        // 按启用状态过滤
        if (query.enabled_only.has_value() && query.enabled_only.value() && !registration.enabled) {
            match = false;
        }
        
        // 按质量要求过滤
        if (query.min_accuracy.has_value()) {
            if (registration.descriptor.GetMinAccuracy() < query.min_accuracy.value()) {
                match = false;
            }
        }
        
        if (match) {
            results.push_back(registration.skill);
        }
    }
    
    return results;
}

std::vector<std::string> SkillRegistry::GetAllSkillIds() const {
    std::shared_lock lock(pimpl_->mutex_);
    
    std::vector<std::string> ids;
    ids.reserve(pimpl_->skills_.size());
    
    for (const auto& [id, _] : pimpl_->skills_) {
        ids.push_back(id);
    }
    
    return ids;
}

bool SkillRegistry::IsRegistered(const std::string& skill_id) const {
    std::shared_lock lock(pimpl_->mutex_);
    return pimpl_->skills_.find(skill_id) != pimpl_->skills_.end();
}

size_t SkillRegistry::GetSkillCount() const {
    std::shared_lock lock(pimpl_->mutex_);
    return pimpl_->skills_.size();
}

Result<void> SkillRegistry::SetSkillEnabled(const std::string& skill_id, bool enabled) {
    std::unique_lock lock(pimpl_->mutex_);
    
    auto it = pimpl_->skills_.find(skill_id);
    if (it == pimpl_->skills_.end()) {
        return Result<void>::Error("Skill not found: " + skill_id);
    }
    
    it->second.enabled = enabled;
    
    // 通知回调
    for (auto& callback : pimpl_->updated_callbacks_) {
        callback(skill_id);
    }
    
    return Result<void>::Success();
}

bool SkillRegistry::IsSkillEnabled(const std::string& skill_id) const {
    std::shared_lock lock(pimpl_->mutex_);
    
    auto it = pimpl_->skills_.find(skill_id);
    if (it != pimpl_->skills_.end()) {
        return it->second.enabled;
    }
    
    return false;
}

void SkillRegistry::OnSkillRegistered(SkillRegisteredCallback callback) {
    std::unique_lock lock(pimpl_->mutex_);
    pimpl_->registered_callbacks_.push_back(std::move(callback));
}

void SkillRegistry::OnSkillUnregistered(SkillUnregisteredCallback callback) {
    std::unique_lock lock(pimpl_->mutex_);
    pimpl_->unregistered_callbacks_.push_back(std::move(callback));
}

void SkillRegistry::OnSkillUpdated(SkillUpdatedCallback callback) {
    std::unique_lock lock(pimpl_->mutex_);
    pimpl_->updated_callbacks_.push_back(std::move(callback));
}

void SkillRegistry::Clear() {
    std::unique_lock lock(pimpl_->mutex_);
    pimpl_->skills_.clear();
}

} // namespace cs
