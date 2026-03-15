================================================================================
Phase 17-4.3 设计方案 - 技能注册中心
================================================================================

【📋 设计目标】

构建一个完整的技能注册和管理系统，提供：
1. 技能注册表（SkillRegistry）- 统一存储和管理所有技能
2. 技能发现机制 - 自动发现和加载技能
3. 技能版本管理 - 支持多版本共存和版本控制
4. 技能依赖管理 - 处理技能间的依赖关系


【🎯 核心功能】

1. SkillRegistry（技能注册表）
   - 技能的集中存储和管理
   - 按 ID/名称/标签查询技能
   - 技能生命周期管理（注册/更新/注销）
   - 线程安全的并发访问

2. SkillDiscovery（技能发现）
   - 从文件系统自动扫描技能
   - 从配置文件加载技能描述
   - 验证技能的有效性
   - 支持热插拔（动态加载/卸载）

3. SkillVersioning（版本管理）
   - 语义化版本支持（major.minor.patch）
   - 多版本共存
   - 版本兼容性检查
   - 版本升级策略

4. SkillDependency（依赖管理）
   - 声明技能依赖
   - 依赖解析和验证
   - 循环依赖检测
   - 依赖加载顺序管理


【🏗️ 架构设计】

层次结构：
```
┌─────────────────────────────────────┐
│     Application Layer (应用层)       │
│   - 使用技能注册表访问技能          │
└─────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────┐
│     Registry Layer (注册表層)        │
│   - SkillRegistry (核心注册表)       │
│   - SkillQuery (查询接口)            │
└─────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────┐
│    Discovery Layer (发现层)          │
│   - SkillDiscovery (发现器)          │
│   - SkillLoader (加载器)             │
│   - SkillValidator (验证器)          │
└─────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────┐
│    Versioning Layer (版本层)         │
│   - SemanticVersion (语义版本)       │
│   - VersionManager (版本管理器)      │
└─────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────┐
│   Dependency Layer (依赖层)          │
│   - DependencyGraph (依赖图)         │
│   - DependencyResolver (解析器)      │
└─────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────┐
│   Storage Layer (存储层)             │
│   - SkillDescriptor (技能描述符)     │
│   - SkillCatalog (技能目录)          │
└─────────────────────────────────────┘
```


【📦 核心类设计】

1. class SkillRegistry
   职责：技能的集中注册和查询
   方法：
   - RegisterSkill(skill_id, descriptor, runtime)
   - UnregisterSkill(skill_id)
   - GetSkill(skill_id)
   - QuerySkills(filters)
   - GetAllSkills()
   - IsRegistered(skill_id)
   - GetSkillCount()

2. class SkillDiscovery
   职责：自动发现可用技能
   方法：
   - ScanDirectory(path)
   - LoadFromConfig(config_path)
   - DiscoverAll()
   - ValidateSkill(descriptor)
   - HotReload(skill_id)

3. class SemanticVersion
   职责：语义化版本管理
   属性：
   - major, minor, patch
   - prerelease, build_metadata
   方法：
   - Compare(other)
   - IsCompatible(other)
   - ToString()
   - Parse(string)

4. class DependencyGraph
   职责：管理技能依赖关系
   方法：
   - AddDependency(from_skill, to_skill, version_constraint)
   - RemoveDependency(from_skill, to_skill)
   - ResolveDependencies(skill_id)
   - DetectCircularDependencies()
   - GetLoadOrder()


【🔧 关键实现细节】

1. 线程安全
   - 使用 std::shared_mutex 实现读写锁
   - 读操作共享（多个并发读取）
   - 写操作独占（注册/注销时互斥）

2. 技能存储
   - std::unordered_map<skill_id, SkillEntry>
   - SkillEntry 包含：descriptor + runtime + metadata

3. 依赖解析算法
   - 拓扑排序确定加载顺序
   - DFS 检测循环依赖
   - 版本约束匹配（>=, <=, ^, ~）

4. 热插拔机制
   - 引用计数跟踪技能使用情况
   - 延迟卸载（等待引用归零）
   - 事件通知（注册/注销回调）


【💡 使用示例】

// 1. 创建注册表
auto registry = std::make_shared<SkillRegistry>();

// 2. 创建发现器并扫描技能
SkillDiscovery discovery(registry);
discovery.ScanDirectory("./skills");
discovery.LoadFromConfig("./skills/premium_catalog.json");

// 3. 查询和使用技能
auto skill = registry->GetSkill("vision.image_analysis");
if (skill) {
    auto result = skill->Execute(input, context);
}

// 4. 版本管理
SemanticVersion v1("1.0.0");
SemanticVersion v2("1.1.0");
bool compatible = v1.IsCompatible(v2);  // true (minor 版本兼容)

// 5. 依赖管理
DependencyGraph deps;
deps.AddDependency("skill_a", "skill_b", "^1.0.0");
auto load_order = deps.GetLoadOrder();  // ["skill_b", "skill_a"]


【📊 预期代码量】

头文件：
- SkillRegistry.h (~300 行)
- SkillDiscovery.h (~200 行)
- SemanticVersion.h (~150 行)
- DependencyGraph.h (~250 行)

源文件：
- SkillRegistry.cpp (~200 行)
- SkillDiscovery.cpp (~300 行)
- SemanticVersion.cpp (~100 行)
- DependencyGraph.cpp (~250 行)

测试文件：
- test_registry.cpp (~400 行)

总计：~2150 行


【🎯 验收标准】

功能验收：
✓ 成功注册和查询技能
✓ 从目录扫描加载技能
✓ 版本兼容性检查正确
✓ 依赖解析和循环检测工作正常
✓ 线程安全通过压力测试

性能验收：
✓ 技能查询 < 1ms
✓ 千级技能数量下性能稳定
✓ 内存占用合理

质量验收：
✓ 编译无警告
✓ 单元测试覆盖率 > 85%
✓ 文档完整清晰


================================================================================
下一步：实现上述设计方案
预计时间：1-2 小时
================================================================================
