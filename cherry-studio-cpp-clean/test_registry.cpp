/**
 * @file test_registry.cpp
 * @brief Phase 17-4.3 技能注册中心单元测试
 * 
 * 测试内容：
 * 1. SemanticVersion 版本管理测试
 * 2. SkillRegistry 注册表测试
 * 3. DependencyGraph 依赖图测试
 * 4. 集成测试
 */

#include <iostream>
#include <cassert>
#include <thread>
#include <vector>

// Phase 17-4.3 头文件
#include "infrastructure/skills/registry/SemanticVersion.h"
#include "infrastructure/skills/registry/SkillRegistry.h"
#include "infrastructure/skills/registry/SkillDiscovery.h"
#include "infrastructure/skills/registry/DependencyGraph.h"

// Phase 17-4.1 技能框架
#include "src/infrastructure/skills/SkillBase.h"
#include "src/infrastructure/skills/runtimes/SkillRuntimeFactory.h"

using namespace cs;

/**
 * @brief 测试 1: 语义化版本解析
 */
void Test_SemanticVersionParsing() {
    std::cout << "\n=== [版本测试 1] 语义化版本解析 ===" << std::endl;
    
    // 测试基本版本
    SemanticVersion v1("1.2.3");
    assert(v1.GetMajor() == 1);
    assert(v1.GetMinor() == 2);
    assert(v1.GetPatch() == 3);
    std::cout << "✓ 基本版本解析正确：1.2.3" << std::endl;
    
    // 测试预发布版本
    SemanticVersion v2("1.0.0-alpha.1");
    assert(v2.GetPrerelease() == "alpha.1");
    std::cout << "✓ 预发布版本解析正确：1.0.0-alpha.1" << std::endl;
    
    // 测试构建元数据
    SemanticVersion v3("1.0.0+build.123");
    assert(v3.GetBuild() == "build.123");
    std::cout << "✓ 构建元数据解析正确：1.0.0+build.123" << std::endl;
    
    // 测试完整版本
    SemanticVersion v4("2.1.0-beta+build.456");
    assert(v4.GetMajor() == 2);
    assert(v4.GetPrerelease() == "beta");
    assert(v4.GetBuild() == "build.456");
    std::cout << "✓ 完整版本解析正确：2.1.0-beta+build.456" << std::endl;
    
    // 测试 Parse 失败情况
    auto invalid = SemanticVersion::Parse("invalid.version");
    assert(!invalid.has_value());
    std::cout << "✓ 无效版本正确返回 nullopt" << std::endl;
}

/**
 * @brief 测试 2: 版本比较
 */
void Test_SemanticVersionComparison() {
    std::cout << "\n=== [版本测试 2] 版本比较 ===" << std::endl;
    
    SemanticVersion v1("1.0.0");
    SemanticVersion v2("2.0.0");
    SemanticVersion v3("1.1.0");
    SemanticVersion v4("1.0.1");
    
    assert(v1 < v2);
    assert(v1 < v3);
    assert(v1 < v4);
    assert(v3 < v2);
    assert(v4 < v3);
    std::cout << "✓ 版本大小比较正确" << std::endl;
    
    // 测试预发布版本比较
    SemanticVersion v5("1.0.0-alpha");
    SemanticVersion v6("1.0.0");
    assert(v5 < v6);  // 预发布版本 < 正式版
    std::cout << "✓ 预发布版本小于正式版" << std::endl;
    
    // 测试相等
    SemanticVersion v7("1.0.0");
    assert(v1 == v7);
    std::cout << "✓ 版本相等判断正确" << std::endl;
}

/**
 * @brief 测试 3: 版本兼容性检查
 */
void Test_SemanticVersionCompatibility() {
    std::cout << "\n=== [版本测试 3] 版本兼容性检查 ===" << std::endl;
    
    // 主版本相同兼容
    SemanticVersion v1("1.0.0");
    SemanticVersion v2("1.5.0");
    assert(v1.IsCompatible(v2));
    std::cout << "✓ 主版本相同兼容：1.0.0 ~ 1.5.0" << std::endl;
    
    // 主版本不同不兼容
    SemanticVersion v3("2.0.0");
    assert(!v1.IsCompatible(v3));
    std::cout << "✓ 主版本不同不兼容：1.0.0 ≁ 2.0.0" << std::endl;
    
    // 主版本为 0 时特殊处理
    SemanticVersion v4("0.1.0");
    SemanticVersion v5("0.1.5");
    SemanticVersion v6("0.2.0");
    assert(v4.IsCompatible(v5));
    assert(!v4.IsCompatible(v6));
    std::cout << "✓ 主版本为 0 时次版本必须相同：0.1.0 ~ 0.1.5, 0.1.0 ≁ 0.2.0" << std::endl;
}

/**
 * @brief 测试 4: 版本约束匹配
 */
void Test_VersionConstraint() {
    std::cout << "\n=== [版本测试 4] 版本约束匹配 ===" << std::endl;
    
    SemanticVersion version("1.2.3");
    
    // 测试 ^ (caret) 约束
    assert(version.Satisfies("^1.2.3"));  // >=1.2.3 <2.0.0
    assert(version.Satisfies("^1.0.0"));
    assert(!version.Satisfies("^1.3.0"));
    std::cout << "✓ Caret 约束匹配正确：^1.2.3" << std::endl;
    
    // 测试 ~ (tilde) 约束
    assert(version.Satisfies("~1.2.3"));  // >=1.2.3 <1.3.0
    assert(!version.Satisfies("~1.3.0"));
    std::cout << "✓ Tilde 约束匹配正确：~1.2.3" << std::endl;
    
    // 测试 >= 约束
    assert(version.Satisfies(">=1.0.0"));
    assert(version.Satisfies(">=1.2.3"));
    assert(!version.Satisfies(">=2.0.0"));
    std::cout << "✓ 大于等于约束匹配正确：>=1.0.0" << std::endl;
    
    // 测试 < 约束
    assert(version.Satisfies("<2.0.0"));
    assert(!version.Satisfies("<1.0.0"));
    std::cout << "✓ 小于约束匹配正确：<2.0.0" << std::endl;
}

/**
 * @brief 测试 5: 技能注册表基本操作
 */
void Test_RegistryBasicOperations() {
    std::cout << "\n=== [注册表测试 5] 基本操作 ===" << std::endl;
    
    auto& registry = SkillRegistry::GetInstance();
    registry.Clear();  // 清空以便测试
    
    // 测试注册技能
    class TestSkill : public SkillBase {
    public:
        TestSkill() 
            : SkillBase("test", "测试技能", "v1.0.0") {}
        
    protected:
        Result<SkillResult> OnExecute(const SkillInput& input,
                                      const SkillContext& context) override {
            (void)input;
            (void)context;
            nlohmann::json result;
            result["message"] = "OK";
            return Result<SkillResult>::Success(SkillResult::Success(result));
        }
    };
    
    SkillDescriptor desc;
    desc.SetSkillId("test.skill");
    desc.SetName("Test Skill");
    desc.SetDescription("A test skill");
    
    auto runtime = CreatePythonRuntime();
    auto skill = std::make_shared<TestSkill>();
    
    auto result = registry.RegisterSkill("test_skill", desc, runtime, skill);
    assert(result.IsSuccess());
    std::cout << "✓ 技能注册成功" << std::endl;
    
    // 测试获取技能
    auto retrieved = registry.GetSkill("test_skill");
    assert(retrieved != nullptr);
    std::cout << "✓ 技能获取成功" << std::endl;
    
    // 测试检查是否已注册
    assert(registry.IsRegistered("test_skill"));
    assert(!registry.IsRegistered("nonexistent"));
    std::cout << "✓ 注册状态检查正确" << std::endl;
    
    // 测试获取技能数量
    assert(registry.GetSkillCount() == 1);
    std::cout << "✓ 技能数量统计正确" << std::endl;
    
    // 测试注销技能
    auto unregister_result = registry.UnregisterSkill("test_skill");
    assert(unregister_result.IsSuccess());
    assert(!registry.IsRegistered("test_skill"));
    std::cout << "✓ 技能注销成功" << std::endl;
}

/**
 * @brief 测试 6: 技能查询构建器
 */
void Test_SkillQueryBuilder() {
    std::cout << "\n=== [注册表测试 6] 查询构建器 ===" << std::endl;
    
    auto& registry = SkillRegistry::GetInstance();
    registry.Clear();
    
    // 构建查询
    SkillQuery query = SkillQuery::Builder()
        .WithId("test.skill")
        .WithTags({"vision", "premium"})
        .WithQualityRequirements(0.95, 1000);
    
    assert(query.id.has_value());
    assert(query.tags.has_value());
    assert(query.min_accuracy.has_value());
    std::cout << "✓ 查询构建器工作正常" << std::endl;
    
    // 测试空查询
    SkillQuery empty_query = SkillQuery::Builder();
    auto skills = registry.QuerySkills(empty_query);
    assert(skills.empty());
    std::cout << "✓ 空查询返回空列表" << std::endl;
}

/**
 * @brief 测试 7: 依赖图基本操作
 */
void Test_DependencyGraphBasic() {
    std::cout << "\n=== [依赖图测试 7] 基本操作 ===" << std::endl;
    
    DependencyGraph graph;
    
    // 添加依赖
    auto result = graph.AddDependency("skill_a", "skill_b", "^1.0.0");
    assert(result.IsSuccess());
    std::cout << "✓ 依赖添加成功：skill_a -> skill_b" << std::endl;
    
    // 获取依赖
    auto deps = graph.GetDependencies("skill_a");
    assert(deps.size() == 1);
    assert(deps[0] == "skill_b");
    std::cout << "✓ 依赖获取正确" << std::endl;
    
    // 移除依赖
    graph.RemoveDependency("skill_a", "skill_b");
    auto deps_after = graph.GetDependencies("skill_a");
    assert(deps_after.empty());
    std::cout << "✓ 依赖移除成功" << std::endl;
}

/**
 * @brief 测试 8: 循环依赖检测
 */
void Test_CircularDependencyDetection() {
    std::cout << "\n=== [依赖图测试 8] 循环依赖检测 ===" << std::endl;
    
    DependencyGraph graph;
    
    // 创建循环依赖：A -> B -> C -> A
    graph.AddDependency("A", "B");
    graph.AddDependency("B", "C");
    graph.AddDependency("C", "A");
    
    bool has_cycle = graph.HasCircularDependency();
    assert(has_cycle);
    std::cout << "✓ 正确检测到循环依赖：A -> B -> C -> A" << std::endl;
    (void)has_cycle;  // 已用于 assert，避免警告
    
    // 测试无循环依赖
    DependencyGraph graph2;
    graph2.AddDependency("X", "Y");
    graph2.AddDependency("Y", "Z");
    
    bool has_cycle2 = graph2.HasCircularDependency();
    assert(!has_cycle2);  // 使用变量
    std::cout << "✓ 正确判断无循环依赖：X -> Y -> Z" << std::endl;
    (void)has_cycle2;  // 避免警告
}

/**
 * @brief 测试 9: 拓扑排序（加载顺序）
 */
void Test_TopologicalSort() {
    std::cout << "\n=== [依赖图测试 9] 拓扑排序（加载顺序） ===" << std::endl;
    
    DependencyGraph graph;
    
    // 创建依赖关系：App -> LibB -> LibA
    graph.AddDependency("App", "LibB");
    graph.AddDependency("LibB", "LibA");
    
    auto load_order = graph.GetLoadOrder();
    
    // LibA 应该最先加载，然后是 LibB，最后是 App
    assert(load_order.size() == 3);
    
    // 找到各个库的位置
    auto find_pos = [&load_order](const std::string& name) {
        for (size_t i = 0; i < load_order.size(); ++i) {
            if (load_order[i] == name) return i;
        }
        return (size_t)-1;
    };
    
    size_t pos_liba = find_pos("LibA");
    size_t pos_libb = find_pos("LibB");
    size_t pos_app = find_pos("App");
    
    assert(pos_liba != (size_t)-1);
    assert(pos_libb != (size_t)-1);
    assert(pos_app != (size_t)-1);
    assert(pos_liba < pos_libb);
    assert(pos_libb < pos_app);
    
    std::cout << "✓ 拓扑排序正确：" << std::endl;
    for (const auto& node : load_order) {
        std::cout << "  - " << node << std::endl;
    }
    (void)pos_liba;  // 用于后续可能的扩展测试
    (void)pos_libb;
    (void)pos_app;
}

/**
 * @brief 测试 10: 并发安全性测试
 */
void Test_ConcurrentAccess() {
    std::cout << "\n=== [注册表测试 10] 并发安全性测试 ===" << std::endl;
    
    auto& registry = SkillRegistry::GetInstance();
    registry.Clear();
    
    const int thread_count = 10;
    std::vector<std::thread> threads;
    
    // 多个线程同时读取
    for (int i = 0; i < thread_count; ++i) {
        threads.emplace_back([&registry, i]() {
            // 并发读取不应该崩溃
            registry.IsRegistered("test_" + std::to_string(i));
            registry.GetSkillCount();
        });
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "✓ 并发读取测试通过（" << thread_count << " 线程）" << std::endl;
}

/**
 * @brief 主测试函数
 */
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "Phase 17-4.3 技能注册中心单元测试" << std::endl;
    std::cout << "========================================" << std::endl;
    
    try {
        // 版本管理测试
        Test_SemanticVersionParsing();
        Test_SemanticVersionComparison();
        Test_SemanticVersionCompatibility();
        Test_VersionConstraint();
        
        // 注册表测试
        Test_RegistryBasicOperations();
        Test_SkillQueryBuilder();
        
        // 依赖图测试
        Test_DependencyGraphBasic();
        Test_CircularDependencyDetection();
        Test_TopologicalSort();
        
        // 并发测试
        Test_ConcurrentAccess();
        
        std::cout << "\n========================================" << std::endl;
        std::cout << "✓ 所有 Phase 17-4.3 测试通过！" << std::endl;
        std::cout << "========================================" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "\n❌ 测试失败：" << e.what() << std::endl;
        return 1;
    }
}
