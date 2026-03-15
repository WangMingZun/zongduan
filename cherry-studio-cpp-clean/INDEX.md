# Cherry Studio C++ - 文件索引和导航指南

## 📚 文档导航

### 开始必读（按顺序）
1. **QUICK_START.md** ← 👈 从这里开始（5分钟快速编译）
2. **README.md** ← 完整的项目说明和开发指南
3. **PROJECT_STATUS.md** ← 项目完成进度和后续开发计划
4. **CherryStudio_CPP_Spec_v3_Ultimate.txt** ← 完整功能规格（100+ 项）
5. **此文件 (INDEX.md)** ← 快速查找文件和代码位置

---

## 🗂️ 项目目录详细导航

### 根目录文件

| 文件 | 用途 | 优先级 |
|------|------|--------|
| `CMakeLists.txt` | CMake 构建配置 | ⭐⭐⭐ 必须 |
| `vcpkg.json` | vcpkg 依赖配置 | ⭐⭐⭐ 必须 |
| `README.md` | 完整项目文档 | ⭐⭐⭐ 必读 |
| `QUICK_START.md` | 快速开始指南 | ⭐⭐⭐ 优先 |
| `PROJECT_STATUS.md` | 项目状态报告 | ⭐⭐ 参考 |
| `INDEX.md` | 本导航文件 | ⭐⭐ 参考 |

### 源代码目录 (src/)

#### 基础设施层 - src/infrastructure/

这一层包含所有跨模块的基础能力，是整个系统的基础。

| 文件 | 描述 | 行数 | 状态 | 何时使用 |
|------|------|------|------|---------|
| **Logger.h/.cpp** | 分级日志系统 | 150 | ✅ 完整 | 任何地方输出日志 |
| **Database.h/.cpp** | SQLite + sqlcipher 数据库 | 120 | ⚠️ 框架 | 数据持久化 |
| **Config.h/.cpp** | 配置管理 | 100 | ⚠️ 框架 | 读写配置 |
| **EventBus.h/.cpp** | 事件总线 | 80 | ✅ 完整 | 模块间通信（发布/订阅） |
| **Events.h** | 事件定义 | 150 | ✅ 完整 | 定义和监听事件 |
| **ThreadPool.h/.cpp** | 线程池 | 100 | ⚠️ 框架 | 异步任务执行 |
| **Utils.h/.cpp** | 工具函数 | 120 | ✅ 完整 | 格式转换、路径、时间 |
| **I18n.h/.cpp** | 国际化 | 80 | ⚠️ 框架 | 多语言支持 |
| **CrashHandler.h/.cpp** | 崩溃处理 | 60 | ⚠️ 框架 | 异常捕获、MiniDump |
| **AutoUpdater.h/.cpp** | 自动更新 | 80 | ⚠️ 框架 | 应用更新 |
| **VectorStore.h/.cpp** | 向量存储 | 90 | ⚠️ 框架 | 向量化检索 |

**关键代码示例**：
```cpp
// 日志：所有地方都用这个
CS_LOG_INFO("Category", "message");

// 事件：模块间通信
EventBus::Instance().Publish(MyEvent{});
EventBus::Instance().Subscribe<MyEvent>([](const auto& e) { ... });

// 配置：读写应用设置
Config::Instance().Get<std::string>("key", "default");
Config::Instance().Set("key", "value");
```

#### 服务层 - src/services/

这一层提供各种技术能力（HTTP、加密、LLM、OCR 等）。

**HTTP 和加密**：
| 文件 | 描述 | 状态 |
|------|------|------|
| `http/HttpClient.h/.cpp` | WinHTTP 网络请求 | ⚠️ 框架 |
| `crypto/CryptoService.h/.cpp` | AES-256-GCM 加密 | ⚠️ 框架 |

**LLM 多 Provider 系统** - 最重要的模块：
| 文件 | 描述 | 状态 |
|------|------|------|
| `llm/ILLMProvider.h` | 统一接口（关键！） | ✅ 完整 |
| `llm/LLMService.h/.cpp` | 多 Provider 调度器 | ⚠️ 框架 |
| `llm/OpenAIProvider.h/.cpp` | OpenAI (GPT-4 等) | ⚠️ 框架 |
| `llm/AnthropicProvider.h/.cpp` | Anthropic (Claude) | ⚠️ 框架 |
| `llm/GeminiProvider.h/.cpp` | Google (Gemini) | ⚠️ 框架 |
| `llm/AzureProvider.h/.cpp` | Azure OpenAI | ⚠️ 框架 |

**其他服务** (框架定义)：
| 文件 | 描述 |
|------|------|
| `embed/` | 向量嵌入 |
| `imggen/` | 图像生成 |
| `ocr/` | 光学字符识别（3 引擎） |
| `websearch/` | 联网搜索 |
| `rerank/` | 结果重排序 |
| `screen/` | 屏幕捕获 |
| `input/` | 输入注入 |
| `window/` | 窗口控制 |
| `backup/` | 数据备份 |
| `export/` | 多格式导出 |

**关键代码示例**：
```cpp
// LLM 调用
auto provider = std::make_unique<OpenAIProvider>();
provider->Authenticate("sk-...");
LLMService::Instance().RegisterProvider("openai", std::move(provider));

LLMRequest req;
req.model_id = "gpt-4";
req.messages.push_back({"user", "Hello"});
LLMResponse resp = LLMService::Instance().Call("openai", req);
```

#### 应用逻辑层 - src/modules/

这一层实现业务逻辑和功能模块。

| 模块 | 文件 | 描述 | 状态 |
|------|------|------|------|
| **chat/** | ChatManager.h/.cpp | 对话管理 | ⚠️ 框架 |
| | Conversation.h | 对话/消息实体 | ⚠️ 框架 |
| **assistant/** | AssistantManager.h/.cpp | 助手管理 | ⚠️ 框架 |
| | Assistant.h | 助手实体 | ⚠️ 框架 |
| **knowledgebase/** | KnowledgeBaseManager.h/.cpp | 知识库 RAG | ⚠️ 框架 |
| | DocumentIngester.h | 文档摄入 | 📋 计划 |
| **model/** | ModelManager.h | 模型管理 | 📋 计划 |
| **agent/** | AgentManager.h | Agent 系统 | 📋 计划 |
| **mcp/** | McpManager.h | MCP 协议 | 📋 计划 |
| **automation/** | AutomationEngine.h | 流程自动化 | 📋 计划 |
| **scheduler/** | TaskScheduler.h | 任务调度 | 📋 计划 |
| **notes/** | NotesManager.h | 笔记管理 | 📋 计划 |

**关键代码示例**：
```cpp
// 创建对话
int64_t conv_id = ChatManager::Instance().CreateConversation("New Chat", asst_id);

// 添加消息
ChatManager::Instance().AddMessage(conv_id, "user", "Hello world");

// 获取对话
auto conv = ChatManager::Instance().GetConversation(conv_id);
```

#### UI 表现层 - src/ui/

这一层实现用户界面（Win32 + Direct2D）。

| 文件 | 描述 | 状态 |
|------|------|------|
| **UIFramework.h/.cpp** | Win32 框架、D2D 初始化 | ⚠️ 框架 |
| **MainWindow.h/.cpp** | 主窗口、消息循环 | ⚠️ 框架 |
| **Renderer.h** | Direct2D 渲染引擎 | 📋 计划 |
| **Theme.h** | 亮/暗/透明主题 | 📋 计划 |
| **MarkdownRenderer.h** | Markdown 完整渲染 | 📋 计划 |
| **ChatView.h** | 对话视图 | 📋 计划 |
| 其他视图 | AssistantMarketView 等 | 📋 计划 |

#### 主应用程序 - src/

| 文件 | 描述 | 状态 |
|------|------|------|
| **Application.h/.cpp** | 主应用类、初始化链 | ✅ 框架 |
| **main.cpp** | wWinMain 程序入口 | ✅ 框架 |

### 资源目录 - resources/

| 文件 | 内容 | 条目数 | 优先级 |
|------|------|--------|--------|
| **models.json** | 300+ 模型预设 | 50+ | ⭐⭐⭐ 核心 |
| **i18n.json** | 多语言翻译 | 2 语言 | ⭐⭐ |
| assistants.json | 助手预设库 | (待) | 🔄 计划 |
| icons/ | 模型/助手图标 | (待) | 🔄 计划 |

### 测试目录 - tests/

| 文件 | 测试项 | 状态 |
|------|--------|------|
| **CMakeLists.txt** | GTest 集成配置 | ✅ |
| **test_logger.cpp** | Logger 单元测试 | ✅ |
| **test_database.cpp** | Database 单元测试 | ✅ |
| **test_llm.cpp** | LLM 服务单元测试 | ✅ |

---

## 🔍 按功能快速查找代码

### 我想...

#### 输出日志
```cpp
#include "infrastructure/Logger.h"
CS_LOG_INFO("Category", "Message");
CS_LOG_ERROR("Category", "Error message");
```
**文件**：`src/infrastructure/Logger.h/.cpp`

#### 读写配置
```cpp
#include "infrastructure/Config.h"
Config::Instance().Get<std::string>("key", "default");
Config::Instance().Set("key", "value");
```
**文件**：`src/infrastructure/Config.h/.cpp`

#### 发送 HTTP 请求
```cpp
#include "services/http/HttpClient.h"
auto resp = HttpClient::Instance().Post(url, body);
```
**文件**：`src/services/http/HttpClient.h/.cpp`

#### 调用 LLM
```cpp
#include "services/llm/LLMService.h"
LLMService::Instance().RegisterProvider("openai", provider);
LLMResponse resp = LLMService::Instance().Call(request);
```
**文件**：`src/services/llm/`

#### 执行异步任务
```cpp
#include "infrastructure/ThreadPool.h"
ThreadPool::Instance().SubmitIO([]() { /* task */ });
```
**文件**：`src/infrastructure/ThreadPool.h/.cpp`

#### 模块间通信
```cpp
#include "infrastructure/EventBus.h"
EventBus::Instance().Publish(MyEvent{});
EventBus::Instance().Subscribe<MyEvent>([](auto& e) { ... });
```
**文件**：`src/infrastructure/EventBus.h/.cpp` 和 `Events.h`

#### 加密敏感数据
```cpp
#include "services/crypto/CryptoService.h"
string encrypted = CryptoService::Instance().Encrypt(plaintext);
```
**文件**：`src/services/crypto/CryptoService.h/.cpp`

#### 管理对话
```cpp
#include "modules/chat/ChatManager.h"
ChatManager::Instance().CreateConversation(title, asst_id);
ChatManager::Instance().AddMessage(conv_id, role, content);
```
**文件**：`src/modules/chat/ChatManager.h/.cpp`

#### 管理助手
```cpp
#include "modules/assistant/AssistantManager.h"
AssistantManager::Instance().CreateAssistant(assistant);
AssistantManager::Instance().ExportAssistants(path);
```
**文件**：`src/modules/assistant/AssistantManager.h/.cpp`

#### 进行 RAG 检索
```cpp
#include "modules/knowledgebase/KnowledgeBaseManager.h"
auto results = KnowledgeBaseManager::Instance().Search(kb_id, query);
```
**文件**：`src/modules/knowledgebase/KnowledgeBaseManager.h/.cpp`

---

## 📊 架构分层图

```
┌────────────────────────────────────────────────────────────┐
│              UI 表现层 (src/ui/)                           │
│   Application.h/.cpp, UIFramework, MainWindow, Views       │
└─────────────────────────┬──────────────────────────────────┘
                          ↓
┌────────────────────────────────────────────────────────────┐
│          应用逻辑层 (src/modules/)                          │
│ Chat, Assistant, KnowledgeBase, Model, Agent, Automation   │
└─────────────────────────┬──────────────────────────────────┘
                          ↓
┌────────────────────────────────────────────────────────────┐
│          服务层 (src/services/)                            │
│ HTTP, Crypto, LLM(多Provider), OCR, Screen, Input, Window  │
│ Backup, Export, WebSearch, ImageGen, Embed, Rerank        │
└─────────────────────────┬──────────────────────────────────┘
                          ↓
┌────────────────────────────────────────────────────────────┐
│          基础设施层 (src/infrastructure/)                   │
│ Logger, Database, Config, EventBus, ThreadPool, Utils      │
│ I18n, CrashHandler, AutoUpdater, VectorStore              │
└────────────────────────────────────────────────────────────┘
```

---

## 🎯 学习路径

### 初学者路径
1. 阅读 QUICK_START.md（5 分钟）
2. 编译运行项目（5 分钟）
3. 理解基础设施层（Logger, Config, EventBus）（30 分钟）
4. 尝试添加简单功能（e.g., 新的日志输出）（20 分钟）

### 中级开发者路径
1. 理解服务层架构（HTTP, LLM Provider 模式）（1 小时）
2. 添加新的 LLM Provider（1-2 小时）
3. 理解应用逻辑层模块（Chat, Assistant, KnowledgeBase）（2 小时）
4. 添加新的对话功能（2-3 小时）

### 高级开发者路径
1. 深入研究 UI 框架（Win32, Direct2D）（2-3 小时）
2. 实现完整视图类（4-6 小时）
3. 实现自动化引擎或 Agent 系统（6-8 小时）
4. 性能优化和调整（4-6 小时）

---

## 📈 编译和构建

### 第一次编译
```bash
cd cherry-studio-cpp-clean
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=<vcpkg_path>/scripts/buildsystems/vcpkg.cmake -G "Visual Studio 17 2022"
cmake --build . --config Release
```

### 增量编译
```bash
cd cherry-studio-cpp-clean/build
cmake --build . --config Release
```

### 清理
```bash
rm -rf cherry-studio-cpp-clean/build
```

### 运行测试
```bash
cd cherry-studio-cpp-clean/build
ctest --output-on-failure
```

---

## 🔗 快速链接表

| 需要 | 文件位置 |
|------|---------|
| 了解项目整体 | README.md |
| 快速开始编译 | QUICK_START.md |
| 查看完成进度 | PROJECT_STATUS.md |
| 完整功能规格 | CherryStudio_CPP_Spec_v3_Ultimate.txt |
| 快速查找代码 | 此文件 (INDEX.md) |
| 日志系统 | src/infrastructure/Logger.h |
| 配置管理 | src/infrastructure/Config.h |
| 事件系统 | src/infrastructure/EventBus.h |
| LLM 调用 | src/services/llm/LLMService.h |
| 对话管理 | src/modules/chat/ChatManager.h |
| 知识库 RAG | src/modules/knowledgebase/KnowledgeBaseManager.h |
| 应用入口 | src/main.cpp |
| 编译配置 | CMakeLists.txt |
| 依赖配置 | vcpkg.json |

---

## ⭐ 重点关注的文件

优先级排序（从高到低）：

1. **CMakeLists.txt** - 需要编译的项目
2. **src/infrastructure/Logger.h** - 输出日志
3. **src/infrastructure/EventBus.h** - 模块通信
4. **src/services/llm/ILLMProvider.h** - LLM 接口
5. **src/services/llm/LLMService.h** - LLM 调用
6. **src/modules/chat/ChatManager.h** - 对话管理
7. **src/Application.cpp** - 应用初始化
8. **src/main.cpp** - 程序入口

---

**最后更新**：2026 年 3 月 9 日  
**项目状态**：架构完成，框架就位，准备开发

祝你编码愉快！🎉
