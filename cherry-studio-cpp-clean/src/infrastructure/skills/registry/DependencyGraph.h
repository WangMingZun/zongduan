#pragma once
/**
 * @file DependencyGraph.h
 * @brief 技能依赖图 - 管理和解析技能间的依赖关系
 * 
 * 核心功能：
 * 1. 添加/移除依赖关系
 * 2. 拓扑排序确定加载顺序
 * 3. 循环依赖检测
 * 4. 版本约束匹配
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include "infrastructure/skills/registry/SemanticVersion.h"
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <memory>

namespace cs {

/**
 * @brief 依赖关系描述
 */
struct Dependency {
    std::string from_skill;      // 依赖方
    std::string to_skill;        // 被依赖方
    std::string version_constraint;  // 版本约束（如 "^1.0.0"）
    
    Dependency() = default;
    Dependency(const std::string& from, const std::string& to, 
               const std::string& constraint = "")
        : from_skill(from), to_skill(to), version_constraint(constraint) {}
};

/**
 * @brief 依赖图节点
 */
struct DependencyNode {
    std::string skill_id;
    std::vector<std::string> dependencies;  // 依赖的技能 ID 列表
    SemanticVersion version;
    bool resolved{false};  // 是否已解析
    
    DependencyNode() = default;
    explicit DependencyNode(const std::string& id) : skill_id(id) {}
};

/**
 * @brief 依赖图类
 * 
 * 使用示例：
 * ```cpp
 * DependencyGraph graph;
 * 
 * // 添加依赖
 * graph.AddDependency("skill_a", "skill_b", "^1.0.0");
 * graph.AddDependency("skill_a", "skill_c", "~2.0.0");
 * 
 * // 检查循环依赖
 * if (graph.HasCircularDependency()) {
 *     // 处理循环依赖错误
 * }
 * 
 * // 获取加载顺序
 * auto order = graph.GetLoadOrder();
 * // order: ["skill_b", "skill_c", "skill_a"]
 * ```
 */
class DependencyGraph {
public:
    /**
     * @brief 默认构造函数
     */
    DependencyGraph() = default;
    ~DependencyGraph() = default;
    
    /**
     * @brief 添加依赖关系
     * 
     * @param from_skill 依赖方技能 ID
     * @param to_skill 被依赖方技能 ID
     * @param version_constraint 版本约束（可选）
     * @return Result<void> 添加结果
     */
    Result<void> AddDependency(const std::string& from_skill,
                               const std::string& to_skill,
                               const std::string& version_constraint = "");
    
    /**
     * @brief 移除依赖关系
     * 
     * @param from_skill 依赖方技能 ID
     * @param to_skill 被依赖方技能 ID
     */
    void RemoveDependency(const std::string& from_skill,
                         const std::string& to_skill);
    
    /**
     * @brief 检查是否存在循环依赖
     * 
     * @return true=存在循环依赖，false=无循环依赖
     */
    bool HasCircularDependency() const;
    
    /**
     * @brief 获取循环依赖的路径（如果存在）
     * 
     * @return 循环依赖路径，如果没有返回空向量
     */
    std::vector<std::string> GetCircularPath() const;
    
    /**
     * @brief 获取技能的依赖列表
     * 
     * @param skill_id 技能 ID
     * @return 依赖的技能 ID 列表
     */
    std::vector<std::string> GetDependencies(const std::string& skill_id) const;
    
    /**
     * @brief 获取依赖该技能的所有技能
     * 
     * @param skill_id 技能 ID
     * @return 依赖该技能的技能 ID 列表
     */
    std::vector<std::string> GetDependents(const std::string& skill_id) const;
    
    /**
     * @brief 获取拓扑排序后的加载顺序
     * 
     * @return 按依赖顺序排列的技能 ID 列表（被依赖的在前）
     */
    std::vector<std::string> GetLoadOrder() const;
    
    /**
     * @brief 解析所有依赖
     * 
     * @return Result<void> 解析结果
     */
    Result<void> ResolveAll();
    
    /**
     * @brief 验证版本约束
     * 
     * @param skill_id 技能 ID
     * @param required_version 需要的版本约束
     * @return true=满足版本约束
     */
    bool ValidateVersionConstraint(const std::string& skill_id,
                                   const std::string& required_version) const;
    
    /**
     * @brief 设置技能版本
     * 
     * @param skill_id 技能 ID
     * @param version 版本号
     */
    void SetSkillVersion(const std::string& skill_id, 
                        const SemanticVersion& version);
    
    /**
     * @brief 清空依赖图
     */
    void Clear();
    
    /**
     * @brief 获取所有节点
     */
    const std::unordered_map<std::string, DependencyNode>& GetAllNodes() const {
        return nodes_;
    }
    
    /**
     * @brief 获取依赖数量
     */
    size_t GetDependencyCount() const;
    
private:
    std::unordered_map<std::string, DependencyNode> nodes_;
    
    /**
     * @brief DFS 辅助函数 - 检测循环依赖
     */
    bool HasCycleDFS(const std::string& node,
                    std::unordered_set<std::string>& visited,
                    std::unordered_set<std::string>& rec_stack,
                    std::vector<std::string>& path) const;
    
    /**
     * @brief 拓扑排序辅助函数
     */
    void TopologicalSortUtil(const std::string& node,
                            std::unordered_set<std::string>& visited,
                            std::vector<std::string>& stack) const;
};

/**
 * @brief 依赖解析器
 * 
 * 负责解析和验证复杂的依赖关系
 */
class DependencyResolver {
public:
    /**
     * @brief 构造函数
     * @param graph 依赖图引用
     */
    explicit DependencyResolver(DependencyGraph& graph);
    
    /**
     * @brief 解析单个技能的依赖
     * 
     * @param skill_id 技能 ID
     * @return Result<void> 解析结果
     */
    Result<void> Resolve(const std::string& skill_id);
    
    /**
     * @brief 解析所有未解析的依赖
     * 
     * @return Result<void> 解析结果
     */
    Result<void> ResolveAll();
    
    /**
     * @brief 获取解析失败的依赖列表
     */
    const std::vector<std::string>& GetFailedDependencies() const {
        return failed_deps_;
    }
    
private:
    DependencyGraph& graph_;
    std::vector<std::string> failed_deps_;
};

} // namespace cs
