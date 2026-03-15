# Cherry Studio C++ 项目实现计划

## 项目规模
- **总源文件**: 150+ 个 .h/.cpp 文件
- **总代码行数**: 估算 80,000+ 行
- **实现阶段**: 16 个 Phase

## 完成策略
采用**分批并行生成**策略，最大化生成效率：

### Phase 1-2: 基础设施层（100 行/文件）
```
✓ Logger.h/.cpp          - 日志系统（已60%）
✓ Database.h/.cpp        - SQLite3 + sqlcipher 封装
✓ Config.h/.cpp          - 配置管理器 + AES 加密
✓ EventBus.h/.cpp        - 类型安全事件总线
✓ Events.h               - 事件类型定义
✓ CrashHandler.h/.cpp    - SEH + MiniDump
✓ ThreadPool.h/.cpp      - jthread 线程池（IO/CPU/Timer）
✓ I18n.h/.cpp            - 多语言系统（20+语言）
✓ AutoUpdater.h/.cpp     - 自动更新 + 镜像选择
✓ Utils.h/.cpp           - 工具函数（UTF-8/路径/时间）
✓ VectorStore.h/.cpp     - sqlite-vec 向量存储
```

### Phase 3: LLM 服务层（关键）
```
- ILLMProvider.h         - 统一接口
- LLMService.h/.cpp      - 调度器 + 多Key轮询
- OpenAIProvider.h/.cpp  - OpenAI + 兼容 API
- (可选) 其他 Provider
```

### Phase 4-5: 知识库 RAG
```
- KnowledgeBaseManager.h/.cpp
- DocumentIngester.h/.cpp
- TextChunker.h/.cpp
- VectorIndexer.h/.cpp
- RagEngine.h/.cpp
```

### Phase 6-14: 其他服务 + 应用逻辑
```
- 对话系统 (ChatManager, etc.)
- 助手系统 (AssistantManager)
- Agent 系统 (AgentManager)
- 其他模块...
```

### Phase 15: UI 层
```
- UIFramework.h/.cpp
- MainWindow.h/.cpp
- 所有 views/controls/dialogs
```

### Phase 16: 完圆
```
- 其他 LLM Provider (20+)
- 资源文件 (models.json, i18n, etc.)
- 单元测试 (12+ 文件)
- 性能优化 + 调试
```

## 当前状态检查清单

### ✓ 已完成
- [x] 项目整体结构
- [x] CMakeLists.txt (初步)
- [x] 主程序入口 (main.cpp)
- [x] Application 框架
- [x] Logger 框架 (80%)
- [x] 部分基础模块框架

### ⚠️ 部分完成
- [ ] Logger 完整实现
- [ ] 其他基础设施模块实现

### ❌ 未开始
- [ ] 大部分源文件 (.h/.cpp) 实现
- [ ] 资源文件 (JSON 配置)
- [ ] 单元测试

## 文件生成优先级

### 第一批（必须，否则无法编译）
1. Utils.h/.cpp - 基础工具函数集
2. Database.h/.cpp - 数据库封装
3. Config.h/.cpp - 配置管理
4. EventBus.h/.cpp + Events.h - 事件系统

### 第二批（支撑服务层）
5. CrashHandler.h/.cpp
6. ThreadPool.h/.cpp
7. I18n.h/.cpp
8. AutoUpdater.h/.cpp
9. VectorStore.h/.cpp

### 第三批（服务层关键）
10. HttpClient.h/.cpp (services/http/)
11. CryptoService.h/.cpp (services/crypto/)
12. ILLMProvider.h (services/llm/)
13. LLMService.h/.cpp
14. OpenAIProvider.h/.cpp

### 第四批及以后
（其他所有文件）

## 代码生成规范

### 必须遵守
1. C++20 标准，MSVC 2022 兼容
2. 每个 .h 加 `#pragma once`
3. 内存管理：unique_ptr/shared_ptr，禁裸 new/delete
4. 错误处理：std::optional/std::expected + 日志记录
5. 异步操作：std::future，禁深层回调嵌套
6. 线程安全：std::mutex + RAII，禁 race condition
7. 字符编码：内部 UTF-16 (wstring)，对外 UTF-8
8. HWND/HANDLE：全 RAII，自动清理

## 估计工作量

| 阶段 | 文件数 | 代码行数 | 优先级 |
|-----|------|--------|------|
| Phase 1-2 | 11 | ~5,000 | ★★★★★ 关键 |
| Phase 3 | 3-5 | ~2,000 | ★★★★★ 关键 |
| Phase 4-5 | 8 | ~3,000 | ★★★★ 高 |
| Phase 6-14 | 40 | ~30,000 | ★★★ 中 |
| Phase 15 | 30 | ~25,000 | ★★★ 中 |
| Phase 16 | 35 | ~15,000 | ★★ 低 |
| **总计** | **~127** | **~80K** | — |

## 下一步行动

1. [ ] 完成 Phase 1-2 (基础设施层)
   - 生成所有 11 个基础模块
   - 验证编译通过

2. [ ] 完成 Phase 3 (LLM 服务)
   - 生成 5 个 Provider 相关文件
   - 编写基础单元测试

3. [ ] 以此类推，逐 Phase 推进

---

## Phase 17: 能力增强适配层 (Capability Enhancement Layer)

### 背景
不同大模型能力差异大：有些没工具调用、有些没联网搜索、有些没图像识别、有些没深度思考。需要统一的**能力增强适配层**来弥补模型能力短板。

### 设计目标
- **没能力 → 给辅助**: 弥补模型缺失能力
- **有能力 → 可增益**: 增强已有能力效果
- **可开关**: 用户可自主控制是否启用

### 模块设计

#### 17.1 能力标记扩展 (ModelCapabilities)
```cpp
// 扩展 ModelProfile.h
struct ModelCapabilities {
    // 基础能力
    bool supports_vision = false;           // 图像理解
    bool supports_function_calling = false; // 工具调用
    bool supports_reasoning = false;        // 深度思考/推理
    bool supports_search = false;           // 联网搜索
    bool supports_streaming = false;        // 流式输出
    bool supports_json_mode = false;        // JSON模式
};
```

#### 17.2 统一配置界面
```cpp
// src/modules/capability/CapabilityConfig.h
struct EnhancementConfig {
    bool auto_enhance = true;
    
    // 工具调用辅助
    struct { bool enabled = true; Strategy strategy = Auto; } tool_assistant;
    
    // 联网搜索代理
    struct { bool enabled = true; Strategy strategy = Auto; } search_proxy;
    
    // 图像理解代理
    struct { bool enabled = true; bool prefer_native = true; } vision_proxy;
    
    // 推理增强器 (规划+反思)
    struct { 
        bool enabled = false;       // 默认关闭
        ReasoningMode mode = PlanOnly;
        bool auto_reflect = true;
    } reasoning;
};
```

#### 17.3 推理增强器 (ReasoningEnhancer) - 核心模块
```cpp
class ReasoningEnhancer {
public:
    void SetEnabled(bool enabled);
    bool IsEnabled() const;
    
    enum class ReasoningMode {
        Disabled,   // 禁用
        PlanOnly,   // 仅规划分解
        Full        // 完整增强
    };
    void SetMode(ReasoningMode mode);
    
    // 规划分解 - 把复杂问题拆解成步骤
    std::vector<PlanStep> DecomposeTask(const std::string& task);
    
    // 自我反思 - 检查答案质量
    std::string Reflect(const std::string& question, const std::string& answer);
    
    // 逐步推理 - Chain-of-Thought
    std::string ThinkStepByStep(const std::string& problem);
};
```

#### 17.4 工具调用辅助 (ToolAssistant)
```cpp
class ToolAssistant {
public:
    bool NeedsAssistance(const ModelCapabilities& caps);
    std::vector<Tool> SelectTools(const std::string& userQuery);
    
    // 模拟函数调用 (适用于无function calling的模型)
    std::string ExecuteTools模拟(const std::vector<Tool>& tools, 
                                  const std::string& query);
    void SetEnabled(bool enabled);
};
```

#### 17.5 联网搜索代理 (SearchProxy)
```cpp
class SearchProxy {
public:
    bool NeedsSearch(const std::string& query, const ModelCapabilities& caps);
    std::string InjectSearchResults(const std::string& query, 
                                    const ModelCapabilities& caps);
    
    enum class Strategy { Auto, Always, Manual };
    void SetStrategy(Strategy s);
};
```

#### 17.6 图像理解代理 (VisionProxy)
```cpp
class VisionProxy {
public:
    bool NeedsAssistance(const std::vector<std::string>& images,
                         const ModelCapabilities& caps);
    std::string DescribeImage(const std::string& imagePath);
    std::string ExtractText(const std::string& imagePath);  // OCR备选
};
```

### 文件清单
```
src/modules/capability/
├── CapabilityConfig.h       # 统一配置
├── ModelCapabilities.h      # 能力标记扩展
├── CapabilityEnhancer.h    # 能力增强器主类
├── ReasoningEnhancer.h/.cpp # 推理增强 (规划+反思)
├── ToolAssistant.h/.cpp     # 工具调用辅助
├── SearchProxy.h/.cpp       # 联网搜索代理
└── VisionProxy.h/.cpp       # 图像理解代理
```

### 实现优先级
| 模块 | 优先级 | 说明 |
|------|--------|------|
| ReasoningEnhancer | 🔴 高 | 规划+反思最有价值，先行 |
| ToolAssistant | 🔴 高 | 弥补开源模型工具调用 |
| SearchProxy | 🟡 中 | 联网搜索辅助 |
| VisionProxy | 🟡 中 | OCR备选方案 |

### 调用流程
```
User Request → CapabilityEnhancer
                    ↓
    检测模型能力 → 判断需要哪些辅助
                    ↓
    [推理增强] → 规划分解/自我反思
    [工具辅助] → 自动选择工具/模拟执行
    [搜索代理] → 搜索结果注入
    [视觉代理] → OCR/图像描述
                    ↓
               LLM Model
                    ↓
               Response (已增强)
```

---

## Phase 18: 全类型文件处理与分享系统

### 背景
需要支持几乎所有常见文件类型的处理和分享功能。

### 支持的文件类型清单

#### 文档类
- [ ] 语音 (Audio): MP3, WAV, AAC, OGG, FLAC, M4A, WMA
- [ ] 语音电话 (Voice Call): 录音文件
- [ ] PPT/PPTX
- [ ] TXT/文本文件
- [ ] Word/DOC/DOCX
- [ ] PDF
- [ ] Excel/XLS/XLSX
- [ ] CSV
- [ ] Markdown/MD
- [ ] 笔记文档 (Note)
- [ ] 电子书 (EPUB, MOBI, AZW3)
- [ ] 富文本 (RTF)

#### 媒体类
- [ ] 图片: JPG, JPEG, PNG, GIF, BMP, WEBP, SVG, ICO, TIFF
- [ ] 视频: MP4, AVI, MKV, MOV, WMV, FLV, WEBM
- [ ] 音频: (同语音类)
- [ ] 动图: GIF, APNG, WEBP
- [ ] 表情包
- [ ] 矢量图: SVG, AI, EPS
- [ ] 原画/设计稿: PSD, AI

#### 资源类
- [ ] 文件包/压缩包: ZIP, RAR, 7Z, TAR, GZ
- [ ] 软件包: EXE, MSI, DMG, APPIMAGE
- [ ] 安装包
- [ ] 源码: CPP, H, PY, JS, TS, JAVA, GO, RS, CS等
- [ ] 脚本: BAT, PS1, SH, PY, RB, PL
- [ ] 插件/扩展: DLL, SO, NODE, VSIX, CRX
- [ ] 小程序: WXAPKG, TTFP
- [ ] APP: APK, IPA, XAPK

#### 系统类
- [ ] 驱动: INF, SYS, DLL
- [ ] 压缩包 (同资源类)
- [ ] 数据库: DB, SQLITE, MDB

#### 数据类
- [ ] JSON
- [ ] XML
- [ ] 日志/LOG
- [ ] 传感器数据
- [ ] 接口数据/API
- [ ] 物联网数据 (IoT)
- [ ] 二维码/条码: QR, Barcode
- [ ] 矢量图形: SVG

#### Web类
- [ ] 网页/HTML
- [ ] H5内容
- [ ] 游戏 (Web Game)
- [ ] 网络直播流
- [ ] 实时频道/实时流
- [ ] 弹幕数据
- [ ] 在线会议数据
- [ ] 实时互动/连麦数据

#### 创意类
- [ ] VR内容
- [ ] AR内容
- [ ] 3D模型: OBJ, FBX, STL, GLTF, GLB, 3DS
- [ ] CAD文件: DWG, DXF
- [ ] 数字资产
- [ ] 思维导图: XMMIND, MINDMANAGER
- [ ] 流程图
- [ ] 原型图
- [ ] 设计稿: Sketch, FIGMA链接

### 模块设计

#### FileProcessor 文件处理器
```cpp
class FileProcessor {
public:
    enum class FileType {
        Audio, Video, Image, Document, Archive,
        SourceCode, Database, Data, Web, Creative3D
    };
    
    static FileType Detect(const std::string& path);
    static bool IsSupported(const std::string& path);
    
    // 预览生成
    std::future<PreviewResult> GeneratePreview(const std::string& path);
    
    // 格式转换
    std::future<bool> Convert(const std::string& src, 
                              const std::string& dst, 
                              const ConvertOptions& opts);
    
    // 元数据提取
    Metadata ExtractMetadata(const std::string& path);
};
```

#### FileShareManager 文件分享管理器
```cpp
class FileShareManager {
public:
    // 本地分享
    bool ShareLocal(const std::string& filePath, const ShareOptions& opts);
    
    // 生成分享链接/二维码
    std::string GenerateShareLink(const std::string& filePath);
    
    // 接收文件
    bool ReceiveFile(const std::string& source, const std::string& dest);
};
```

---

## Phase 19: 智能CLI工作台

### 背景
聊天页面内置CLI工具，可执行项目构建、测试等任务。

### CLI核心规则 ("铁律")

```
1. 收到任务从对话提取出"用户要求"、"用户说明"两条全自动指导方针
2. 每个环节步骤边写边编译边对照用户要求、用户说明进行功能能力验证
3. 核查自己行为准确性，每一小节完成除对本小节记录核查验证必全局回顾纪录核查验证
4. 确保方向与质量，从小环境小细节小起点到整体大局全程有记录、有透明可追溯
5. 保证最次功能质量对用户要求、用户说明，必须满足用户要求、用户说明所有功能要求
6. 可覆盖全指标而不可不达标用户要求、用户说明要求
7. 过程中用户有想法及要求会根据原有用户要求、用户说明调整，该要求直至项目全部完成不可松懈
```

### 心跳修复机制

```cpp
class CLIHeartbeat {
public:
    // 心跳监控 - 检测项目执行是否停下来
    void StartHeartbeat(TaskID taskId);
    void StopHeartbeat();
    
    // 检测非必要人工问题
    enum class BlockType {
        None,           // 正常执行
        Compilation,    // 编译错误
        Linking,        // 链接错误  
        TestFailure,    // 测试失败
        RuntimeError,   // 运行时错误
        Resource,       // 资源不足
        Permission,     // 权限问题
        MissingDep,     // 依赖缺失
        Configuration   // 配置错误
    };
    
    // 自动修复尝试
    bool TryAutoFix(BlockType type, const std::string& error);
    
    // 升级处理 (无法自动修复时)
    void EscalateToHuman(const std::string& issue, 
                        const std::vector<AttemptedFix>& attempts);
};
```

### CLI执行器

```cpp
class CLIExecutor {
public:
    // 执行CLI命令
    std::future<CLIResult> Execute(const std::string& command,
                                   const ExecuteOptions& opts);
    
    // 交互式执行 (可输入)
    std::future<CLIResult> ExecuteInteractive(const std::string& command);
    
    // 管道执行
    std::future<CLIResult> ExecutePipeline(const std::vector<std::string>& commands);
    
    // 环境配置
    bool ConfigureEnvironment(const EnvConfig& config);
    
    // 编译构建
    BuildResult BuildProject(const BuildConfig& config);
    
    // 测试运行
    TestResult RunTests(const TestConfig& config);
};
```

### 安全沙箱

```cpp
class CLISandbox {
public:
    // 隔离执行环境
    bool CreateSandbox(const SandboxConfig& config);
    
    // 权限控制
    bool GrantPermission(PermissionType perm);
    bool RevokePermission(PermissionType perm);
    
    // 资源限制
    void SetMemoryLimit(size_t bytes);
    void SetTimeLimit(std::chrono::seconds timeout);
    void SetNetworkAccess(bool allowed);
    
    // 审计日志
    std::vector<AuditLog> GetAuditLogs();
};
```

### 聊天页面集成

```cpp
class ChatCLIIntegration {
public:
    // 在聊天中执行CLI
    Message SendCLICommand(const std::string& command);
    
    // 流式输出
    void OnOutputChunk(const std::string& chunk);
    void OnError(const std::string& error);
    
    // 安装包/说明书生成
    std::string GenerateInstallPackage();
    std::string GenerateManual();
    
    // 多任务并行
    std::vector<TaskID> ExecuteMultiple(const std::vector<std::string>& commands);
};
```

---

## Phase 20: C++技能工作台

### 背景
自我造技能、自我测试安装、自我优化的完整系统。

### 技能工作台

```cpp
class SkillWorkbench {
public:
    // 创建新技能
    SkillID CreateSkill(const SkillTemplate& tmpl);
    
    // 技能编辑器
    bool EditSkill(SkillID id, const SkillSource& source);
    
    // 语法检查
    std::vector<SyntaxError> CheckSyntax(const SkillSource& source);
    
    // 编译技能
    CompileResult CompileSkill(const SkillSource& source);
    
    // 安全测试 (沙箱环境)
    TestResult TestInSandbox(const SkillID& id, 
                           const TestCases& cases);
    
    // 安装技能
    bool InstallSkill(const SkillID& id);
    
    // 卸载技能
    bool UninstallSkill(const SkillID& id);
    
    // 技能市场发布
    bool PublishToMarket(const SkillID& id, 
                       const MarketListing& listing);
};
```

### 技能生成器

```cpp
class SkillGenerator {
public:
    // AI辅助生成技能
    SkillID GenerateFromPrompt(const std::string& prompt);
    
    // 从模板生成
    SkillID GenerateFromTemplate(TemplateID tmplId,
                                const TemplateVars& vars);
    
    // 技能优化建议
    std::vector<OptimizationSuggestion> SuggestOptimizations(SkillID id);
    
    // 自我优化
    bool AutoOptimize(SkillID id);
    
    // 技能升级
    bool UpgradeSkill(SkillID id, const SkillSource& newVersion);
};
```

### 技能安全测试

```cpp
class SkillSecurityTester {
public:
    // 漏洞扫描
    std::vector<SecurityVulnerability> Scan(const SkillSource& source);
    
    // 权限检查
    bool CheckPermissions(const SkillManifest& manifest);
    
    // 资源使用检测
    ResourceUsage Profile(const SkillID& id);
    
    // 合规检查
    bool CheckCompliance(const SkillID& id);
    
    // 签名验证
    bool VerifySignature(const SkillID& id);
};
```

---

## Phase 21: 多模型讨论内核

### 背景
复杂问题可多模型协商讨论，达成共识后整理输出。

### 两层开关设计

#### 第一层: 原始能力开关
```cpp
struct Layer1Config {
    bool use_raw_capability = true;        // 原始能力
    bool use_deep_thinking = false;        // 原始深度思考
    std::vector<std::string> enabled_models;  // 启用的模型列表
};
```

#### 第二层: 规划分析增强开关
```cpp
struct Layer2Config {
    bool use_enhancement = true;           // 全模型用规划分析辅助增强版
    // 增强配置 (继承自 ReasoningEnhancer)
    ReasoningEnhancer::Config reasoning_config;
    ToolAssistant::Config tool_config;
    SearchProxy::Config search_config;
};
```

### 讨论内核

```cpp
class MultiModelDiscussKernel {
public:
    // 启动讨论
    DiscussionID StartDiscussion(const DiscussionTopic& topic,
                                 const Layer1Config& layer1,
                                 const Layer2Config& layer2);
    
    // 发送消息到讨论
    void PostToDiscussion(DiscussionID id, const std::string& message);
    
    // 观看讨论 (前端页面)
    std::vector<DiscussionMessage> GetDiscussionHistory(DiscussionID id);
    
    // 后台讨论 (不显示页面)
    void RunBackgroundDiscussion(DiscussionID id);
    
    // 停止讨论
    void StopDiscussion(DiscussionID id);
    
    // 协商结果
    struct DiscussionResult {
        std::string consensus;              // 协商共识
        std::vector<ModelOpinion> opinions; // 各模型观点
        std::string summary;                // 总结
        bool reached_consensus;
    };
    DiscussionResult GetResult(DiscussionID id);
};
```

### 讨论角色管理

```cpp
class DiscussionRoles {
public:
    // 角色类型
    enum class Role {
        Host,         // 主人/需求者 - 发起讨论
        Participant,  // 参与者 - 模型
        Observer     // 观察者 - 可选
    };
    
    // 添加模型参与者
    bool AddParticipant(DiscussionID id, 
                       const std::string& model_id,
                       Role role = Role::Participant);
    
    // 用户以需求者身份加入讨论
    bool JoinAsHost(DiscussionID id, const std::string& user_id);
    
    // 用户退出讨论
    void LeaveDiscussion(DiscussionID id, const std::string& user_id);
};
```

### 输出格式支持

```cpp
enum class OutputFormat {
    Chat,        // 默认聊天形式
    Stream,      // 流式输出
    PPT,         // PowerPoint
    Document,    // Word/PDF
    Spreadsheet, // Excel/CSV
    Markdown,    // Markdown
    Image,       // 图片
    Video,       // 视频
    Audio,       // 音频
    // ... 所有Phase 18支持的文件类型
};

class OutputFormatter {
public:
    // 格式化输出
    std::string Format(const DiscussionResult& result, 
                      OutputFormat format);
    
    // 流式输出
    void FormatStream(const DiscussionResult& result,
                     std::function<void(const std::string&)> callback);
};
```

### 前端界面设计

```
┌─────────────────────────────────────────────────────┐
│  多模型讨论 - 复杂问题协商内核                         │
├─────────────────────────────────────────────────────┤
│  [第一层开关]                                        │
│  ○ 原始能力    ● 原始深度思考                         │
│                                                      │
│  [第二层开关]                                        │
│  ☑ 全模型规划分析增强                                │
│                                                      │
│  参与者: [GPT-4] [Claude] [Gemini] [+] 添加模型     │
│                                                      │
│  [开始讨论] [后台运行] [停止]                        │
├─────────────────────────────────────────────────────┤
│  讨论过程 (可展开/折叠):                            │
│  ┌───────────────────────────────────────────────┐  │
│  │ 🧠 GPT-4: 我建议先分析需求...                 │  │
│  │ 🧠 Claude: 同意，但需要考虑...                │  │
│  │ 🧠 Gemini: 补充一个关键点...                  │  │
│  └───────────────────────────────────────────────┘  │
│                                                      │
│  [以需求者身份加入讨论]                               │
├─────────────────────────────────────────────────────┤
│  协商结果:                                          │
│  ┌───────────────────────────────────────────────┐  │
│  │ ✓ 共识: 需要分三步走...                       │  │
│  │ 总结: 1. 2. 3.                               │  │
│  └───────────────────────────────────────────────┘  │
│                                                      │
│  输出格式: [聊天] [流式] [PPT] [Word] [PDF] ...    │
│  [生成安装包] [生成说明书]                           │
└─────────────────────────────────────────────────────┘
```

---

## Phase 22: 多任务多技能并行系统

### 背景
一边干活一边聊天，多任务多技能稳定并行。

### 任务调度器

```cpp
class TaskScheduler {
public:
    // 提交任务
    TaskID SubmitTask(const Task& task, TaskPriority priority = Normal);
    
    // 并行任务组
    TaskGroupID CreateTaskGroup(const std::vector<Task>& tasks);
    
    // 任务状态
    enum class TaskStatus {
        Pending, Running, Completed, Failed, Cancelled
    };
    TaskStatus GetStatus(TaskID id);
    
    // 任务结果
    TaskResult GetResult(TaskID id);
    
    // 取消任务
    bool CancelTask(TaskID id);
    
    // 优先级调整
    bool SetPriority(TaskID id, TaskPriority priority);
};
```

### 资源管理

```cpp
class ResourceManager {
public:
    // CPU/内存限制
    void SetResourceLimit(ResourceType type, size_t limit);
    
    // 并发数控制
    void SetMaxConcurrency(size_t max);
    
    // 任务隔离
    void IsolateTask(TaskID id);
    
    // 资源监控
    ResourceUsage GetCurrentUsage();
};
```

### 与聊天集成

```cpp
class ChatTaskIntegration {
public:
    // 聊天中查看任务状态
    std::string GetTaskStatusMessage(TaskID id);
    
    // 任务进度推送
    void OnTaskProgress(TaskID id, float progress);
    
    // 任务完成通知
    void OnTaskComplete(TaskID id, const TaskResult& result);
    
    // 任务列表视图
    std::vector<TaskSummary> GetRunningTasks();
};
```

---

更新日期: 2026-03-13
