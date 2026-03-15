/**
 * @file DependencyGraph.cpp
 * @brief 技能依赖图实现
 */

#include "infrastructure/skills/registry/DependencyGraph.h"
#include <algorithm>
#include <queue>

namespace cs {

// ============================================================================
// DependencyGraph 实现
// ============================================================================

Result<void> DependencyGraph::AddDependency(const std::string& from_skill,
                                           const std::string& to_skill,
                                           const std::string& version_constraint) {
    // 确保两个节点都存在
    if (nodes_.find(from_skill) == nodes_.end()) {
        nodes_[from_skill] = DependencyNode(from_skill);
    }
    if (nodes_.find(to_skill) == nodes_.end()) {
        nodes_[to_skill] = DependencyNode(to_skill);
    }
    
    // 添加依赖关系
    auto& node = nodes_[from_skill];
    if (std::find(node.dependencies.begin(), node.dependencies.end(), to_skill) 
        == node.dependencies.end()) {
        node.dependencies.push_back(to_skill);
    }
    
    // 设置版本约束（如果有）
    if (!version_constraint.empty() && !to_skill.empty()) {
        // 这里可以存储版本约束到某个地方，简化处理暂时忽略
        (void)version_constraint;
    }
    
    return Result<void>::Success();
}

void DependencyGraph::RemoveDependency(const std::string& from_skill,
                                      const std::string& to_skill) {
    auto it = nodes_.find(from_skill);
    if (it != nodes_.end()) {
        auto& deps = it->second.dependencies;
        deps.erase(std::remove(deps.begin(), deps.end(), to_skill), deps.end());
    }
}

bool DependencyGraph::HasCircularDependency() const {
    std::unordered_set<std::string> visited;
    std::unordered_set<std::string> rec_stack;
    std::vector<std::string> path;
    
    for (const auto& [node_id, _] : nodes_) {
        if (visited.find(node_id) == visited.end()) {
            if (HasCycleDFS(node_id, visited, rec_stack, path)) {
                return true;
            }
        }
    }
    
    return false;
}

bool DependencyGraph::HasCycleDFS(const std::string& node,
                                 std::unordered_set<std::string>& visited,
                                 std::unordered_set<std::string>& rec_stack,
                                 std::vector<std::string>& path) const {
    visited.insert(node);
    rec_stack.insert(node);
    path.push_back(node);
    
    auto it = nodes_.find(node);
    if (it != nodes_.end()) {
        for (const auto& dep : it->second.dependencies) {
            if (visited.find(dep) == visited.end()) {
                if (HasCycleDFS(dep, visited, rec_stack, path)) {
                    return true;
                }
            } else if (rec_stack.find(dep) != rec_stack.end()) {
                // 找到循环
                return true;
            }
        }
    }
    
    path.pop_back();
    rec_stack.erase(node);
    return false;
}

std::vector<std::string> DependencyGraph::GetCircularPath() const {
    std::unordered_set<std::string> visited;
    std::unordered_set<std::string> rec_stack;
    std::vector<std::string> path;
    
    for (const auto& [node_id, _] : nodes_) {
        if (visited.find(node_id) == visited.end()) {
            if (HasCycleDFS(node_id, visited, rec_stack, path)) {
                return path;
            }
        }
    }
    
    return {};
}

std::vector<std::string> DependencyGraph::GetDependencies(const std::string& skill_id) const {
    auto it = nodes_.find(skill_id);
    if (it != nodes_.end()) {
        return it->second.dependencies;
    }
    return {};
}

std::vector<std::string> DependencyGraph::GetDependents(const std::string& skill_id) const {
    std::vector<std::string> dependents;
    
    for (const auto& [node_id, node] : nodes_) {
        if (std::find(node.dependencies.begin(), node.dependencies.end(), skill_id) 
            != node.dependencies.end()) {
            dependents.push_back(node_id);
        }
    }
    
    return dependents;
}

std::vector<std::string> DependencyGraph::GetLoadOrder() const {
    std::vector<std::string> result;
    std::unordered_set<std::string> visited;
    std::unordered_map<std::string, int> in_degree;
    
    // 计算入度
    for (const auto& [node_id, node] : nodes_) {
        if (in_degree.find(node_id) == in_degree.end()) {
            in_degree[node_id] = 0;
        }
        for (const auto& dep : node.dependencies) {
            in_degree[dep]++;
        }
    }
    
    // Kahn's algorithm 拓扑排序
    std::queue<std::string> queue;
    for (const auto& [node_id, degree] : in_degree) {
        if (degree == 0) {
            queue.push(node_id);
        }
    }
    
    while (!queue.empty()) {
        auto node = queue.front();
        queue.pop();
        result.push_back(node);
        
        auto it = nodes_.find(node);
        if (it != nodes_.end()) {
            for (const auto& dep : it->second.dependencies) {
                in_degree[dep]--;
                if (in_degree[dep] == 0) {
                    queue.push(dep);
                }
            }
        }
    }
    
    // 反转结果，让被依赖的先加载
    std::reverse(result.begin(), result.end());
    return result;
}

Result<void> DependencyGraph::ResolveAll() {
    if (HasCircularDependency()) {
        return Result<void>::Error("Circular dependency detected");
    }
    
    // 标记所有节点为已解析
    for (auto& [node_id, node] : nodes_) {
        node.resolved = true;
    }
    
    return Result<void>::Success();
}

bool DependencyGraph::ValidateVersionConstraint(const std::string& skill_id,
                                               const std::string& required_version) const {
    auto it = nodes_.find(skill_id);
    if (it == nodes_.end()) {
        return false;
    }
    
    // 简化实现，实际应该比较版本
    (void)required_version;
    return it->second.resolved;
}

void DependencyGraph::SetSkillVersion(const std::string& skill_id,
                                     const SemanticVersion& version) {
    if (nodes_.find(skill_id) == nodes_.end()) {
        nodes_[skill_id] = DependencyNode(skill_id);
    }
    nodes_[skill_id].version = version;
}

void DependencyGraph::Clear() {
    nodes_.clear();
}

size_t DependencyGraph::GetDependencyCount() const {
    size_t count = 0;
    for (const auto& [_, node] : nodes_) {
        count += node.dependencies.size();
    }
    return count;
}

// ============================================================================
// DependencyResolver 实现
// ============================================================================

DependencyResolver::DependencyResolver(DependencyGraph& graph)
    : graph_(graph) {}

Result<void> DependencyResolver::Resolve(const std::string& skill_id) {
    auto it = graph_.GetAllNodes().find(skill_id);
    if (it == graph_.GetAllNodes().end()) {
        failed_deps_.push_back(skill_id);
        return Result<void>::Error("Skill not found: " + skill_id);
    }
    
    // 递归解析依赖
    for (const auto& dep : it->second.dependencies) {
        auto resolve_result = Resolve(dep);
        if (!resolve_result.IsSuccess()) {
            failed_deps_.push_back(dep);
            return resolve_result;
        }
    }
    
    return Result<void>::Success();
}

Result<void> DependencyResolver::ResolveAll() {
    failed_deps_.clear();
    
    for (const auto& [skill_id, _] : graph_.GetAllNodes()) {
        auto result = Resolve(skill_id);
        if (!result.IsSuccess()) {
            return result;
        }
    }
    
    return graph_.ResolveAll();
}

} // namespace cs
