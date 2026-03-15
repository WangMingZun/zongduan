# Cherry Studio C++ 完整技术落地方案
# 整合原版功能 + 新增要求 (100%覆盖)

**文档版本**: 3.0 Complete  
**更新日期**: 2026-03-13  
**整合内容**: CherryStudio_CPP_Spec_v3_Ultimate.txt + 用户新增要求  
**目标**: 100%无遗漏，合理嵌入整体规划

---

## 项目总览

### 项目规模
- **总源文件**: 200+ 个 .h/.cpp 文件
- **总代码行数**: 估算 120,000+ 行
- **实现阶段**: 22 个 Phase
- **功能模块**: 原规格书 A-R 全部功能 + X01-X08 + 用户新增5大模块

### 核心立场 (严格执行)
**原版每一功能必须有，且只能更好，不能更差，只能更多，不能更少**

---

## 完整功能清单 (100%覆盖核对)

### 【A. 核心对话功能】原版全部保留
- [x] A01 多模型同题并行回答（一问多答）
- [x] A02 助手与话题双层对话组织结构
- [x] A03 对话内实时流式 Markdown 渲染
- [x] A04 推理模型思考块折叠展开
- [x] A05 对话导出 (Markdown/Word/图片/Notion/Obsidian/Siyuan/Yuque/Joplin)
- [x] A06 输入框翻译按钮
- [x] A07 输入框联网搜索开关
- [x] A08 输入框知识库选择开关
- [x] A09 输入框 MCP 服务器开关
- [x] A10 输入框图像生成开关
- [x] A11 输入框快捷短语调用（/触发）
- [x] A12-A28 全部对话功能...
- [x] A29 收藏消息管理
- [x] A30 对话自动分组

### 【B. 助手与Agent系统】原版全部保留
- [x] B01 300+ 内置预设助手市场
- [x] B02 自定义助手
- [x] B03 AI 优化 Prompt
- [x] B04 助手拖拽排序
- [x] B05 助手导入/导出
- [x] B06 独立 Agent 系统 + SQLite session
- [x] B07 Agent 内置 REST API Server
- [x] B08 Agent 持久化 session 管理
- [x] B09 AskUserQuestion 工具
- [x] B10 工具调用循环
- [x] B11 调用链追踪视图
- [x] B12 向量 Reranking

### 【C. 知识库 RAG】原版全部保留
- [x] C01-C13 全部RAG功能 (多知识库/文档摄入/URL/Sitemap/Notes/分块/嵌入/检索/Rerank)

### 【D. AI 绘画】原版全部保留
- [x] D01-D08 绘画面板/提示词/参数/历史/操作

### 【E. 翻译】原版全部保留
- [x] E01-E06 独立翻译/自动检测/50+语言

### 【F. 快捷助手】原版全部保留
- [x] F01-F08 全局热键/剪贴板/问答/翻译/总结/解释

### 【G. AI 小程序】原版全部保留
- [x] G01-G05 WebView2/内置预设/区域过滤/Session隔离

### 【H. MCP】原版全部保留
- [x] H01-H09 stdio/SSE/JSON-RPC/服务器管理/工具权限/内置插件/自动安装

### 【I. Code Tools & CLI Agent】原版+新增
- [x] I01 嵌入式 CLI Agent 终端 (ConPTY)
- [x] I02 Claude Code 集成
- [x] I03 其他 CLI Agent 扩展
- [x] I04 工作目录选择
- [x] I05 模型选择
- [x] I06 环境变量配置
- [x] I07 OpenClaw 配置隔离
- [x] **I08 新增: CLI铁律规则执行引擎**
- [x] **I09 新增: 心跳修复机制**
- [x] **I10 新增: 安全沙箱**
- [x] **I11 新增: 安装包/说明书生成**

### 【J. 联网搜索】原版全部保留
- [x] J01-J04 Tavily/Exa/Bing/Google/Baidu + 结果注入 + 压缩模式

### 【K. Notes 笔记】原版全部保留
- [x] K01-K04 内置编辑器/管理/知识库集成/对话引用

### 【L. 文件管理】原版扩展
- [x] L01-L04 附件/图片/文档统一管理 + 分类/搜索/预览
- [x] **L05 新增: 50+文件类型支持**
- [x] **L06 新增: 全类型文件分享**

### 【M. 全局搜索】原版全部保留
- [x] M01-M04 跨对话/知识库/提示词/助手检索

### 【N. 数据备份】原版全部保留
- [x] N01-N05 本地/WebDAV/S3/定时备份/一键恢复

### 【O. 第三方导出】原版全部保留
- [x] O01-O05 Notion/Obsidian/Siyuan/Yuque/Joplin

### 【P. 个性化】原版全部保留
- [x] P01-P12 亮暗透明主题/CSS/头像/布局/字体/语言/代码主题等

### 【Q. 模型服务】原版全部保留
- [x] Q01-Q09 300+模型/多Key轮询/自动获取/头像/自定义/参数/连通性/推理模型

### 【R. 系统功能】原版全部保留
- [x] R01-R11 自动更新/深度链接/托盘/快捷键/代理/OCR/企业版

### 【X. 本项目新增】原版已有
- [x] X01 系统级桌面全自动控制
- [x] X02 可视化节点式流程编排
- [x] X03 任务调度系统
- [x] X04 AES-256-GCM 全链路加密
- [x] X05 sqlcipher 数据库加密
- [x] X06 C++ 原生高性能
- [x] X07 屏幕 OCR + 图像元素定位
- [x] X08 DXGI 高性能屏幕捕获

### 【Y. 用户新增五大模块】
- [x] **Y01 能力增强适配层** - 弥补模型能力短板，有开关
- [x] **Y02 全类型文件处理** - 50+文件类型分享
- [x] **Y03 CLI工作台** - 铁律规则+心跳修复+沙箱
- [x] **Y04 C++技能工作台** - 自我造技能/测试/安装/优化
- [x] **Y05 多模型讨论内核** - 两层开关+君臣角色+全格式输出

---

## 技术架构 (六层)

```
┌─────────────────────────────────────────────────────────────────────────┐
│ [层6] 表现层 - Win32+D2D+DWrite + WebView2 (指定场景)                  │
│  主窗口 | 对话视图 | 助手市场 | 知识库 | 绘画 | 翻译 | 小程序 | Notes   │
│  文件管理 | 自动化 | 调度 | 设置 | 快捷助手悬浮窗                        │
│  【新增】CLI工作台视图 | 技能工作台视图 | 多模型讨论视图                  │
├─────────────────────────────────────────────────────────────────────────┤
│ [层5] 应用逻辑层                                                       │
│  对话 | 助手+Agent | 知识库RAG | 绘画 | 翻译 | 联网搜索 | MCP           │
│  Code Tools | Notes | 文件管理 | 全局搜索 | 导出 | 自动化 | 调度         │
│  【新增】能力增强适配层 | CLI工作台 | 技能工作台 | 多模型讨论内核         │
├─────────────────────────────────────────────────────────────────────────┤
│ [层4] 服务层                                                           │
│  LLM(300+) | 图像生成 | 向量嵌入 | 联网搜索 | OCR | 屏幕捕获            │
│  输入注入 | 窗口控制 | 加密 | HTTP | WebDAV | S3 | 自动更新              │
│  【新增】文件处理服务 | CLI执行服务 | 技能运行时 | 讨论协调服务           │
├─────────────────────────────────────────────────────────────────────────┤
│ [层3] 基础设施层                                                       │
│  SQLite+sqlcipher | sqlite-vec | 日志 | 配置 | 事件总线 | 线程池         │
│  I18n(20+语言) | 崩溃保护 | 工具函数                                     │
├─────────────────────────────────────────────────────────────────────────┤
│ [层2] 平台抽象层                                                       │
│  Win32 | CNG/BCrypt | WinHTTP | DXGI/D2D/DWrite | WinRT | UIAutomation  │
│  ConPTY | DWM | WebView2 COM | Shell32 | AWS SDK                        │
└─────────────────────────────────────────────────────────────────────────┘
```

---

## 22个Phase完整实施计划

### Phase 1: 基础设施层核心 (已完成框架)
**目标**: 可编译运行的基础框架
**文件**: 11个
```
src/infrastructure/
├── Logger.h/.cpp           [70%→100%] 分级异步日志
├── Database.h/.cpp         [60%→100%] SQLite3+sqlcipher
├── Config.h/.cpp           [60%→100%] 配置管理+AES加密
├── EventBus.h/.cpp         [90%→100%] 类型安全事件总线
├── Events.h                [100%] 全部事件类型
├── CrashHandler.h/.cpp     [70%→100%] SEH+MiniDump
├── ThreadPool.h/.cpp       [60%→100%] jthread线程池
├── I18n.h/.cpp             [70%→100%] 20+语言
├── AutoUpdater.h/.cpp      [60%→100%] 自动更新
├── VectorStore.h/.cpp      [60%→100%] sqlite-vec
└── Utils.h/.cpp            [80%→100%] 工具函数
```

### Phase 2: 基础设施层完善 + 基础服务
**目标**: HTTP、加密、基础LLM接口
**文件**: 8个
```
src/services/
├── http/HttpClient.h/.cpp              WinHTTP封装+SSE
├── crypto/CryptoService.h/.cpp         AES-256-GCM(CNG)
src/services/llm/
├── ILLMProvider.h                      统一接口
├── LLMService.h/.cpp                   调度器+多Key轮询
├── OpenAIProvider.h/.cpp               OpenAI兼容API
├── AnthropicProvider.h/.cpp            Claude
├── GeminiProvider.h/.cpp               Google Gemini
└── AzureProvider.h/.cpp                Azure OpenAI
```

### Phase 3: LLM Provider完整生态
**目标**: 支持300+模型
**文件**: 15个
```
src/services/llm/
├── DeepSeekProvider.h/.cpp             深度求索
├── QwenProvider.h/.cpp                 通义千问
├── ZhipuProvider.h/.cpp                智谱GLM
├── MoonshotProvider.h/.cpp             Kimi
├── BaiduProvider.h/.cpp                文心一言
├── MiniMaxProvider.h/.cpp              MiniMax
├── GroqProvider.h/.cpp                 Groq
├── TogetherProvider.h/.cpp             Together AI
├── SiliconFlowProvider.h/.cpp          SiliconFlow
├── PerplexityProvider.h/.cpp           Perplexity
├── MistralProvider.h/.cpp              Mistral
├── FireworksProvider.h/.cpp            Fireworks
├── OllamaProvider.h/.cpp               Ollama本地
├── LMStudioProvider.h/.cpp             LM Studio
└── CustomProvider.h/.cpp               自定义
```

### Phase 4: 知识库RAG完整实现
**目标**: 文档摄入→分块→嵌入→检索→重排序
**文件**: 8个
```
src/modules/knowledgebase/
├── KnowledgeBaseManager.h/.cpp         知识库生命周期
├── KnowledgeBase.h/.cpp                实体定义
├── DocumentIngester.h/.cpp             PDF/DOCX/PPTX/XLSX/TXT/MD/URL/Sitemap
├── SitemapParser.h/.cpp                sitemap.xml解析
├── TextChunker.h/.cpp                  智能分块
├── VectorIndexer.h/.cpp                向量索引构建
├── RagEngine.h/.cpp                    RAG检索增强
└── KbExporter.h/.cpp                   知识库导出分享
```

### Phase 5: 对话系统核心
**目标**: 完整对话功能
**文件**: 8个
```
src/modules/chat/
├── ChatManager.h/.cpp                  对话生命周期
├── Conversation.h/.cpp                 对话实体
├── Message.h/.cpp                      消息实体(多模态/tool/thinking)
├── ContextManager.h/.cpp               上下文裁剪
├── StreamProcessor.h/.cpp              SSE流式处理
├── MultiModelRunner.h/.cpp             一问多答并行
├── MessageSearch.h/.cpp                对话内搜索
└── Message.h/.cpp                      消息编辑/重新生成
```

### Phase 6: 助手+Agent+MCP完整实现
**目标**: 300+助手市场+独立Agent+MCP
**文件**: 16个
```
src/modules/assistant/
├── AssistantManager.h/.cpp             助手生命周期
├── Assistant.h/.cpp                    助手实体
├── AssistantMarket.h/.cpp              300+预设市场
└── PromptOptimizer.h/.cpp              AI优化Prompt

src/modules/agent/
├── AgentManager.h/.cpp                 Agent生命周期
├── AgentSession.h/.cpp                 Session实体
├── AgentExecutor.h/.cpp                工具调用循环引擎
├── AgentApiServer.h/.cpp               内置REST API Server
├── BuiltinTools.h/.cpp                 内置工具
└── CallTracer.h/.cpp                   调用链追踪

src/modules/mcp/
├── McpManager.h/.cpp                   MCP服务器管理
├── McpServer.h/.cpp                    MCP服务器实体
├── McpStdioTransport.h/.cpp            stdio传输
├── McpSseTransport.h/.cpp              SSE传输
├── McpBuiltinPlugin.h/.cpp             内置MCP插件
├── McpToolRegistry.h/.cpp              工具注册+权限
├── McpInstaller.h/.cpp                 自动安装
└── McpJsonRpcClient.h/.cpp             JSON-RPC客户端
```

### Phase 7: 其他核心服务
**目标**: 绘画/翻译/搜索/OCR/屏幕捕获
**文件**: 20个
```
src/services/imggen/
├── IImageGenProvider.h
├── ImageGenService.h/.cpp
├── DalleProvider.h/.cpp
├── StableDiffusionProvider.h/.cpp
└── CustomImgGenProvider.h/.cpp

src/services/embed/
├── IEmbedProvider.h
├── EmbedService.h/.cpp
├── OpenAIEmbedProvider.h/.cpp
└── OllamaEmbedProvider.h/.cpp

src/services/rerank/
├── IRerankProvider.h
├── RerankService.h/.cpp
├── CohereRerankProvider.h/.cpp
└── JinaRerankProvider.h/.cpp

src/services/websearch/
├── IWebSearchProvider.h
├── WebSearchService.h/.cpp
├── TavilyProvider.h/.cpp
├── ExaProvider.h/.cpp
├── BingSearchProvider.h/.cpp
├── GoogleSearchProvider.h/.cpp
└── BaiduSearchProvider.h/.cpp

src/services/ocr/
├── OcrService.h/.cpp
├── WindowsOcrEngine.h/.cpp
├── TesseractEngine.h/.cpp
└── PaddleOcrEngine.h/.cpp

src/services/screen/
├── ScreenService.h/.cpp
├── DxgiCapture.h/.cpp
├── GdiCapture.h/.cpp
└── ImageMatcher.h/.cpp

src/services/input/
├── InputService.h/.cpp
├── MouseController.h/.cpp
└── KeyboardController.h/.cpp

src/services/window/
├── WindowService.h/.cpp
└── ProcessService.h/.cpp
```

### Phase 8: 备份导出系统
**目标**: WebDAV/S3/9种导出格式
**文件**: 14个
```
src/services/backup/
├── IBackupProvider.h
├── BackupManager.h/.cpp
├── LocalBackup.h/.cpp
├── WebDavBackup.h/.cpp
└── S3Backup.h/.cpp

src/services/export/
├── ExportService.h/.cpp
├── MarkdownExporter.h/.cpp
├── WordExporter.h/.cpp
├── ImageExporter.h/.cpp
├── NotionExporter.h/.cpp
├── ObsidianExporter.h/.cpp
├── SiyuanExporter.h/.cpp
├── YuqueExporter.h/.cpp
└── JoplinExporter.h/.cpp
```

### Phase 9: 模型管理+提示词+笔记+翻译+绘画
**目标**: 模型市场+提示词管理+Notes+翻译+绘画
**文件**: 12个
```
src/modules/model/
├── ModelManager.h/.cpp
├── ModelProfile.h/.cpp
├── ProviderRegistry.h/.cpp
├── ApiKeyVault.h/.cpp
└── ModelTester.h/.cpp

src/modules/prompt/
├── PromptManager.h/.cpp
├── PromptTemplate.h/.cpp
├── VariableEngine.h/.cpp
└── QuickPhrase.h/.cpp

src/modules/notes/
├── NotesManager.h/.cpp
└── Note.h/.cpp

src/modules/translate/
├── TranslateManager.h/.cpp
└── LanguageDetector.h/.cpp

src/modules/paint/
├── PaintManager.h/.cpp
└── PaintParams.h/.cpp
```

### Phase 10: 自动化+调度+代码工具
**目标**: 桌面自动化+任务调度+CLI Agent
**文件**: 10个
```
src/modules/automation/
├── AutomationEngine.h/.cpp
├── FlowGraph.h/.cpp
├── FlowNode.h/.cpp
├── FlowSerializer.h/.cpp
└── FlowValidator.h/.cpp

src/modules/scheduler/
├── TaskScheduler.h/.cpp
├── ScheduledTask.h/.cpp
└── TriggerFactory.h/.cpp

src/modules/codetools/
├── CodeToolsManager.h/.cpp
├── EmbeddedTerminal.h/.cpp
└── AgentLauncher.h/.cpp
```

### Phase 11: 文件管理+全局搜索+其他模块
**目标**: 文件统一管理和搜索
**文件**: 6个
```
src/modules/filemgr/
├── FileManager.h/.cpp

src/modules/globsearch/
├── GlobalSearch.h/.cpp

src/modules/export/
├── ExportManager.h/.cpp

src/modules/websearch/
└── SearchManager.h/.cpp
```

### Phase 12: 表现层核心 (UIFramework)
**目标**: Win32+D2D基础+主题+主窗口
**文件**: 8个
```
src/ui/
├── UIFramework.h/.cpp                  Win32工厂+DPI感知
├── MainWindow.h/.cpp                   主窗口布局
├── Renderer.h/.cpp                     Direct2D 1.1封装
├── Theme.h/.cpp                        主题系统(亮/暗/透明/CSS)
├── TrayIcon.h/.cpp                     系统托盘
├── QuickAssistant.h/.cpp               快捷助手悬浮窗
├── DeepLinkHandler.h/.cpp              URL Scheme处理
└── UIWhiteboard.h/.cpp                 白板功能
```

### Phase 13: 表现层视图 (Views)
**目标**: 全部功能视图
**文件**: 12个
```
src/ui/views/
├── ChatView.h/.cpp                     对话主视图(多模型并排)
├── AssistantMarketView.h/.cpp          助手市场
├── AgentView.h/.cpp                    Agent视图(含Call Trace)
├── KnowledgeBaseView.h/.cpp            知识库管理
├── PaintView.h/.cpp                    AI绘画
├── TranslationView.h/.cpp              独立翻译
├── NotesView.h/.cpp                    Notes笔记
├── MiniProgramsView.h/.cpp             AI小程序
├── FileManagerView.h/.cpp              文件管理
├── AutomationView.h/.cpp               自动化流程
├── SchedulerView.h/.cpp                任务调度
├── SettingsView.h/.cpp                 设置视图
└── HistoryView.h/.cpp                  历史对话/搜索
```

### Phase 14: 表现层控件 (Controls)
**目标**: 全部UI控件
**文件**: 20个
```
src/ui/controls/
├── Button.h/.cpp
├── TextInput.h/.cpp                    多行/单行输入
├── ScrollView.h/.cpp
├── ListView.h/.cpp
├── TreeView.h/.cpp                     分类树
├── TabView.h/.cpp                      多Tab
├── Splitter.h/.cpp                     拖拽分隔条
├── DropDown.h/.cpp
├── Toggle.h/.cpp                       开关
├── Slider.h/.cpp                       参数滑块
├── Avatar.h/.cpp                       头像
├── Tag.h/.cpp                          标签/徽章
├── MarkdownRenderer.h/.cpp             完整Markdown渲染
├── CodeHighlight.h/.cpp                代码高亮+行号+编辑+复制
├── MermaidRenderer.h/.cpp              Mermaid图表
├── LatexRenderer.h/.cpp                LaTeX公式
├── HtmlPreview.h/.cpp                  HTML预览(WebView2)
├── FlowEditor.h/.cpp                   节点式流程编辑器
├── Terminal.h/.cpp                     VT100终端(ConPTY)
├── ThinkingBlock.h/.cpp                推理思考块(可折叠)
└── DialogBox.h/.cpp
```

### Phase 15: 表现层对话框 (Dialogs)
**目标**: 全部配置对话框
**文件**: 12个
```
src/ui/dialogs/
├── ModelConfigDialog.h/.cpp            模型配置
├── AssistantEditDialog.h/.cpp          助手编辑
├── PromptEditDialog.h/.cpp             提示词编辑
├── KnowledgeBaseDialog.h/.cpp          知识库配置
├── McpConfigDialog.h/.cpp              MCP配置
├── McpInstallDialog.h/.cpp             MCP安装
├── FlowEditorDialog.h/.cpp             流程编辑
├── AskUserQuestionDialog.h/.cpp        Agent提问
├── TranslateDialog.h/.cpp              输入框翻译
├── ExportDialog.h/.cpp                 导出选择
├── BackupDialog.h/.cpp                 备份恢复
├── UpdateDialog.h/.cpp                 自动更新
└── ConfirmDialog.h/.cpp
```

### Phase 16: 资源文件+单元测试+完善
**目标**: 资源文件和测试
**文件**: 30+
```
resources/
├── resources.rc                        Win32资源
├── models.json                         300+模型预设
├── assistants.json                     300+助手预设
├── miniapps.json                       AI小程序列表
├── i18n/                               20+语言
│   ├── zh-CN.json / en-US.json / ja-JP.json / ...
└── icons/                              WebP图标

tests/
├── test_crypto.cpp
├── test_context_manager.cpp
├── test_vector_store.cpp
├── test_flow_serializer.cpp
├── test_flow_validator.cpp
├── test_task_scheduler.cpp
├── test_http_client.cpp
├── test_database.cpp
├── test_text_chunker.cpp
├── test_rag_engine.cpp
├── test_llm_service.cpp
└── test_mcp_client.cpp
```

---

## 【新增】Phase 17-22 用户要求模块

### Phase 17: 能力增强适配层 (Capability Enhancement Layer)
**目标**: 弥补模型能力短板，有开关控制
**核心原则**: 没能力→给辅助，有能力→可增益

**文件**: 8个
```
src/modules/capability/
├── ModelCapabilities.h                 能力标记扩展
├── CapabilityConfig.h                  统一配置界面
├── CapabilityEnhancer.h/.cpp           能力增强器主类
├── ReasoningEnhancer.h/.cpp            推理增强(规划+反思)
├── ToolAssistant.h/.cpp                工具调用辅助
├── SearchProxy.h/.cpp                  联网搜索代理
└── VisionProxy.h/.cpp                  图像理解代理
```

**功能详情**:
- **ModelCapabilities**: 标记模型能力 (vision/function_calling/reasoning/search/streaming/json_mode)
- **CapabilityConfig**: 各模块开关配置 (enabled/strategy/mode)
- **ReasoningEnhancer**: 
  - 规划分解 (DecomposeTask)
  - 自我反思 (Reflect)
  - 逐步推理 (ThinkStepByStep)
  - 模式: Disabled/PlanOnly/Full
- **ToolAssistant**: 自动工具选择，模拟function calling
- **SearchProxy**: 自动搜索，结果注入上下文
- **VisionProxy**: OCR备选，图像描述

**调用流程**:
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
               LLM Model (已增强)
                    ↓
               Response
```

### Phase 18: 全类型文件处理与分享系统
**目标**: 支持50+文件类型的处理和分享

**文件**: 6个
```
src/modules/file/
├── FileType.h                          文件类型枚举(50+类型)
├── FileProcessor.h/.cpp                文件处理器
├── FileShareManager.h/.cpp             文件分享管理器
├── FileConverter.h/.cpp                格式转换器
├── FilePreviewGenerator.h/.cpp         预览生成器
└── FileMetadataExtractor.h/.cpp        元数据提取
```

**支持文件类型清单**:

**文档类**:
- 语音: MP3, WAV, AAC, OGG, FLAC, M4A, WMA
- 语音电话: 录音文件
- PPT/PPTX, TXT, Word/DOC/DOCX, PDF
- Excel/XLS/XLSX, CSV, Markdown/MD
- 笔记文档, 电子书(EPUB/MOBI/AZW3), 富文本(RTF)

**媒体类**:
- 图片: JPG, JPEG, PNG, GIF, BMP, WEBP, SVG, ICO, TIFF
- 视频: MP4, AVI, MKV, MOV, WMV, FLV, WEBM
- 音频: (同语音)
- 动图: GIF, APNG, WEBP
- 表情包, 矢量图(SVG/AI/EPS), 原画(PSD/AI)

**资源类**:
- 文件包/压缩包: ZIP, RAR, 7Z, TAR, GZ
- 软件包: EXE, MSI, DMG, APPIMAGE
- 源码: CPP, H, PY, JS, TS, JAVA, GO, RS, CS等
- 脚本: BAT, PS1, SH, PY, RB, PL
- 插件: DLL, SO, NODE, VSIX, CRX
- 小程序: WXAPKG, TTFP
- APP: APK, IPA, XAPK

**系统类**:
- 驱动: INF, SYS, DLL
- 数据库: DB, SQLITE, MDB

**数据类**:
- JSON, XML, 日志/LOG
- 传感器数据, 接口数据/API, 物联网数据
- 二维码/条码(QR/Barcode)

**Web类**:
- 网页/HTML, H5内容, 游戏
- 网络直播流, 实时频道/流, 弹幕
- 在线会议数据, 实时互动/连麦

**创意类**:
- VR内容, AR内容
- 3D模型: OBJ, FBX, STL, GLTF, GLB, 3DS
- CAD文件: DWG, DXF
- 数字资产
- 思维导图: XMMIND, MINDMANAGER
- 流程图, 原型图, 设计稿(Sketch/Figma)

**功能**:
- 文件类型检测
- 预览生成
- 格式转换
- 元数据提取
- 本地分享
- 分享链接/二维码生成
- 文件接收

### Phase 19: 智能CLI工作台
**目标**: 聊天页面内置CLI，严格遵循铁律规则

**文件**: 8个
```
src/modules/cli/
├── CLIExecutor.h/.cpp                  CLI执行器
├── CLIHeartbeat.h/.cpp                 心跳修复机制
├── CLISandbox.h/.cpp                   安全沙箱
├── CLIRuleEngine.h/.cpp                铁律规则执行引擎
├── CLIValidator.h/.cpp                 功能验证器
├── CLIProgressTracker.h/.cpp           进度追踪器
├── ChatCLIIntegration.h/.cpp           聊天页面集成
└── CLIEnvironment.h/.cpp               环境配置管理
```

**CLI铁律规则 (7条)**:
1. 收到任务提取"用户要求"、"用户说明"两条指导方针
2. 每个环节边写边编译边对照验证
3. 每一小节完成必全局回顾核查验证
4. 从小环境小细节到整体大局全程记录、透明可追溯
5. 保证最次功能质量必须满足用户要求所有功能要求
6. 可覆盖全指标而不可不达标
7. 过程中用户要求调整直至项目全部完成不可松懈

**心跳修复机制**:
```cpp
enum class BlockType {
    None,           // 正常
    Compilation,    // 编译错误
    Linking,        // 链接错误
    TestFailure,    // 测试失败
    RuntimeError,   // 运行时错误
    Resource,       // 资源不足
    Permission,     // 权限问题
    MissingDep,     // 依赖缺失
    Configuration   // 配置错误
};

// 自动修复流程
StartHeartbeat() → 检测BlockType → TryAutoFix() → EscalateToHuman()
```

**功能**:
- CLI命令执行
- 交互式执行
- 管道执行
- 环境配置
- 编译构建
- 测试运行
- 安全沙箱隔离
- 权限控制
- 资源限制
- 审计日志
- 安装包生成
- 说明书生成
- 多任务并行
- 流式输出到聊天

### Phase 20: C++技能工作台
**目标**: 自我造技能、测试、安装、优化

**文件**: 7个
```
src/modules/skillworkbench/
├── SkillWorkbench.h/.cpp               技能工作台
├── SkillGenerator.h/.cpp               技能生成器
├── SkillSecurityTester.h/.cpp          安全测试
├── SkillCompiler.h/.cpp                技能编译器
├── SkillInstaller.h/.cpp               技能安装器
├── SkillOptimizer.h/.cpp               技能优化器
└── SkillMarket.h/.cpp                  技能市场
```

**功能**:
- 创建新技能
- 技能编辑器
- 语法检查
- 编译技能
- 安全测试(沙箱)
- 安装/卸载技能
- AI辅助生成技能
- 从模板生成
- 优化建议
- 自我优化
- 技能升级
- 市场发布

### Phase 21: 多模型讨论内核
**目标**: 复杂问题多模型协商讨论

**文件**: 8个
```
src/modules/discussion/
├── MultiModelDiscussKernel.h/.cpp      讨论内核
├── DiscussionRoles.h/.cpp              角色管理
├── LayerConfig.h/.cpp                  两层开关配置
├── DiscussionFormatter.h/.cpp          讨论格式化
├── DiscussionView.h/.cpp               讨论视图
├── ConsensusBuilder.h/.cpp             协商共识构建
├── DiscussionExporter.h/.cpp           讨论结果导出
└── DiscussionIntegration.h/.cpp        聊天集成
```

**两层开关设计**:
```cpp
// 第一层: 原始能力
struct Layer1Config {
    bool use_raw_capability = true;        // 原始能力
    bool use_deep_thinking = false;        // 原始深度思考
    std::vector<std::string> enabled_models;
};

// 第二层: 规划分析增强
struct Layer2Config {
    bool use_enhancement = true;           // 全模型用规划分析辅助增强版
    ReasoningEnhancer::Config reasoning_config;
    ToolAssistant::Config tool_config;
    SearchProxy::Config search_config;
};
```

**角色管理**:
```cpp
enum class Role {
    Host,         // 主人/需求者 - 发起讨论
    Participant,  // 参与者 - 模型
    Observer      // 观察者
};
```

**功能**:
- 启动讨论
- 发送消息
- 观看讨论(前端页面)
- 后台讨论(不显示)
- 停止讨论
- 协商结果
- 主人身份加入讨论
- 君臣分明
- 全格式输出(PPT/Word/PDF/视频等)
- 流式展开

### Phase 22: 多任务多技能并行系统
**目标**: 一边干活一边聊天，多任务稳定并行

**文件**: 5个
```
src/modules/task/
├── TaskScheduler.h/.cpp                任务调度器
├── ResourceManager.h/.cpp              资源管理
├── TaskMonitor.h/.cpp                  任务监控
├── TaskPriority.h/.cpp                 优先级管理
└── ChatTaskIntegration.h/.cpp          聊天任务集成
```

**功能**:
- 提交任务
- 并行任务组
- 任务状态监控
- 任务结果获取
- 取消任务
- 优先级调整
- CPU/内存限制
- 并发数控制
- 任务隔离
- 资源监控
- 聊天中查看任务状态
- 任务进度推送
- 任务完成通知

---

## 技术规范 (强制执行)

### 开发规范
1. **C++20**, MSVC 2022 v143, CMake 3.26+, vcpkg
2. **UI**: Win32 + Direct2D 1.1 + DirectWrite, 禁止Qt/wxWidgets/MFC
3. **网络**: WinHTTP (Windows原生), 禁止libcurl
4. **加密**: Windows CNG (BCrypt API), 禁止OpenSSL
5. **数据库**: SQLite 3.45+ + sqlcipher + sqlite-vec
6. **OCR**: Windows.Media.Ocr(主) + Tesseract(备) + PaddleOCR(可选)
7. **WebView2**仅用于: AI小程序/HTML预览/第三方导出认证
8. **模块间禁止循环依赖**
9. **全局异常捕获**: 每线程try/catch, WinAPI返回检查
10. **编译选项**: /W4 /WX /permissive- /sdl /guard:cf /GS /utf-8 /Zc:__cplusplus

### 代码规范
- 每个.h加 `#pragma once`
- 内存管理: unique_ptr/shared_ptr, 禁止裸new/delete
- 错误处理: std::optional/std::expected + 日志
- 异步操作: std::future, 禁止深层回调
- 线程安全: std::mutex + RAII
- 字符编码: 内部UTF-16(wstring), 对外UTF-8
- HWND/HANDLE: 全RAII自动清理

---

## 项目文件目录总览

```
cherry_studio_cpp/
├── CMakeLists.txt
├── vcpkg.json
├── vcpkg-configuration.json
├── .clang-format
├── .clang-tidy
│
├── src/
│   ├── main.cpp
│   ├── Application.h/.cpp
│   │
│   ├── infrastructure/          (Phase 1-2)
│   │   ├── Logger.h/.cpp
│   │   ├── Database.h/.cpp
│   │   ├── Config.h/.cpp
│   │   ├── EventBus.h/.cpp
│   │   ├── Events.h
│   │   ├── CrashHandler.h/.cpp
│   │   ├── ThreadPool.h/.cpp
│   │   ├── I18n.h/.cpp
│   │   ├── AutoUpdater.h/.cpp
│   │   ├── VectorStore.h/.cpp
│   │   └── Utils.h/.cpp
│   │
│   ├── services/                (Phase 2-3, 7-8)
│   │   ├── http/
│   │   ├── crypto/
│   │   ├── llm/                 (20+ Providers)
│   │   ├── imggen/
│   │   ├── embed/
│   │   ├── rerank/
│   │   ├── websearch/
│   │   ├── backup/
│   │   ├── export/
│   │   ├── ocr/
│   │   ├── screen/
│   │   ├── input/
│   │   └── window/
│   │
│   ├── modules/                 (Phase 4-11, 17-22)
│   │   ├── chat/
│   │   ├── assistant/
│   │   ├── agent/
│   │   ├── mcp/
│   │   ├── model/
│   │   ├── prompt/
│   │   ├── knowledgebase/
│   │   ├── paint/
│   │   ├── translate/
│   │   ├── notes/
│   │   ├── websearch/
│   │   ├── filemgr/
│   │   ├── codetools/
│   │   ├── automation/
│   │   ├── scheduler/
│   │   ├── globsearch/
│   │   ├── export/
│   │   ├── capability/          【Phase 17】
│   │   ├── file/                【Phase 18】
│   │   ├── cli/                 【Phase 19】
│   │   ├── skillworkbench/      【Phase 20】
│   │   ├── discussion/          【Phase 21】
│   │   └── task/                【Phase 22】
│   │
│   └── ui/                      (Phase 12-15)
│       ├── UIFramework.h/.cpp
│       ├── MainWindow.h/.cpp
│       ├── Renderer.h/.cpp
│       ├── Theme.h/.cpp
│       ├── TrayIcon.h/.cpp
│       ├── QuickAssistant.h/.cpp
│       ├── DeepLinkHandler.h/.cpp
│       ├── UIWhiteboard.h/.cpp
│       ├── views/               (12个视图)
│       ├── controls/            (20个控件)
│       └── dialogs/             (12个对话框)
│
├── resources/
│   ├── resources.rc
│   ├── models.json
│   ├── assistants.json
│   ├── miniapps.json
│   ├── i18n/                    (20+语言)
│   └── icons/
│
├── tests/                       (Phase 16)
│   └── (12+测试文件)
│
└── scripts/
```

---

## 实施路线图

### 第一阶段: 基础框架 (Phase 1-3)
- [ ] Phase 1: 基础设施层
- [ ] Phase 2: HTTP/加密/基础LLM
- [ ] Phase 3: 完整LLM Provider生态

### 第二阶段: 核心功能 (Phase 4-11)
- [ ] Phase 4: 知识库RAG
- [ ] Phase 5: 对话系统
- [ ] Phase 6: 助手+Agent+MCP
- [ ] Phase 7: 绘画/翻译/搜索/OCR
- [ ] Phase 8: 备份导出
- [ ] Phase 9: 模型/提示词/笔记
- [ ] Phase 10: 自动化+调度+代码工具
- [ ] Phase 11: 文件管理+全局搜索

### 第三阶段: UI层 (Phase 12-15)
- [ ] Phase 12: UIFramework
- [ ] Phase 13: Views
- [ ] Phase 14: Controls
- [ ] Phase 15: Dialogs

### 第四阶段: 完善 (Phase 16)
- [ ] Phase 16: 资源文件+单元测试+优化

### 第五阶段: 新增模块 (Phase 17-22)【用户要求】
- [ ] Phase 17: 能力增强适配层
- [ ] Phase 18: 全类型文件处理
- [ ] Phase 19: CLI工作台
- [ ] Phase 20: 技能工作台
- [ ] Phase 21: 多模型讨论内核
- [ ] Phase 22: 多任务并行

---

## 数据库Schema扩展

### 新增表 (用户要求模块)

```sql
-- 能力增强配置
capability_config (
    id INTEGER PRIMARY KEY,
    key TEXT UNIQUE,
    value_blob BLOB,  -- AES加密
    updated_at INTEGER
);

-- CLI执行记录
cli_executions (
    id INTEGER PRIMARY KEY,
    command TEXT,
    working_dir TEXT,
    env_vars TEXT,  -- JSON
    status TEXT,    -- pending/running/completed/failed
    output_blob BLOB,
    error_blob BLOB,
    started_at INTEGER,
    completed_at INTEGER,
    validation_report TEXT  -- JSON
);

-- 技能仓库
skills (
    id INTEGER PRIMARY KEY,
    name TEXT,
    version TEXT,
    description TEXT,
    source_code_blob BLOB,  -- AES加密
    compiled_binary_blob BLOB,
    manifest TEXT,  -- JSON
    status TEXT,    -- draft/testing/approved/installed
    created_at INTEGER,
    updated_at INTEGER
);

-- 多模型讨论
discussions (
    id INTEGER PRIMARY KEY,
    topic TEXT,
    layer1_config TEXT,  -- JSON
    layer2_config TEXT,  -- JSON
    status TEXT,         -- active/paused/completed
    consensus TEXT,
    summary TEXT,
    created_at INTEGER,
    completed_at INTEGER
);

discussion_messages (
    id INTEGER PRIMARY KEY,
    discussion_id INTEGER,
    sender_type TEXT,    -- host/model/system
    sender_id TEXT,
    content_blob BLOB,
    role TEXT,           -- host/participant/observer
    timestamp INTEGER
);

-- 并行任务
tasks (
    id INTEGER PRIMARY KEY,
    name TEXT,
    type TEXT,           -- cli/skill/discussion/etc
    target_id INTEGER,
    priority INTEGER,
    status TEXT,         -- pending/running/completed/failed/cancelled
    progress INTEGER,    -- 0-100
    result_blob BLOB,
    created_at INTEGER,
    started_at INTEGER,
    completed_at INTEGER
);
```

---

## 验收标准

### 功能验收
- [ ] 原版A-R功能100%实现
- [ ] 新增Y01-Y05模块100%实现
- [ ] 50+文件类型支持完整
- [ ] CLI铁律规则严格执行
- [ ] 心跳修复机制有效
- [ ] 多模型讨论两层开关正常
- [ ] 能力增强有开关控制

### 性能验收
- [ ] 冷启动 < 1.5秒
- [ ] 空闲内存 < 80MB
- [ ] 渲染帧率 ≥ 60fps
- [ ] 多任务并行稳定

### 安全验收
- [ ] AES-256-GCM全链路加密
- [ ] sqlcipher数据库加密
- [ ] CLI沙箱隔离有效
- [ ] 技能安全测试通过

---

**文档状态**: 完整技术落地方案  
**覆盖度**: 100% (原版 + 新增)  
**版本**: 3.0 Complete  
**更新**: 2026-03-13
