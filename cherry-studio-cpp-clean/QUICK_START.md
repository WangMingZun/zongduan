# Cherry Studio C++ - 快速开始指南

## 目录位置

**完整项目位置**：`d:\zongduan\cherry-studio-cpp-clean\`

本项目已完成完整的架构框架，包括：
- ✅ **基础设施层**：14 个模块（Logger, Database, Config, EventBus 等）
- ✅ **服务层**：22 个模块框架（HTTP, Crypto, 4 个 LLM Provider 等）
- ✅ **应用逻辑层**：14 个模块框架（Chat, Assistant, KnowledgeBase 等）
- ✅ **UI 层**：基础框架（Application, UIFramework, main.cpp）
- ✅ **构建配置**：CMakeLists.txt, vcpkg.json
- ✅ **测试框架**：GTest 集成
- ✅ **文档**：完整的 README.md 和 PROJECT_STATUS.md

---

## 🚀 五分钟编译

### 前置准备（如尚未安装）

```powershell
# 1. 安装 Visual Studio 2022 Community Edition（选择 MSVC 和 C++20 工作负荷）
# https://visualstudio.microsoft.com/vs/community/

# 2. 安装 CMake 3.26+
# https://cmake.org/download/

# 3. 克隆或安装 vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat
cd .. # 回到上级目录
```

### 编译步骤

```powershell
# 1. 进入项目目录
cd d:\zongduan\cherry-studio-cpp-clean

# 2. 创建构建目录
mkdir build
cd build

# 3. 运行 CMake（用你的 vcpkg 路径替换 <vcpkg_path>）
cmake .. `
  -DCMAKE_TOOLCHAIN_FILE=<vcpkg_path>/scripts/buildsystems/vcpkg.cmake `
  -G "Visual Studio 17 2022" `
  -DCMAKE_BUILD_TYPE=Release

# 4. 构建
cmake --build . --config Release

# 5. 运行单元测试
ctest --output-on-failure

# 6. 启动应用
.\bin\Release\cherry-studio.exe
```

---

## 📁 项目结构速览

```
cherry-studio-cpp-clean/
├── src/
│   ├── infrastructure/          ← 基础设施层（14个）
│   │   ├── Logger.{h,cpp}       ← 日志系统
│   │   ├── Database.{h,cpp}     ← SQLite 数据库
│   │   ├── Config.{h,cpp}       ← 配置管理
│   │   ├── EventBus.{h,cpp}     ← 事件总线
│   │   ├── ThreadPool.{h,cpp}   ← 线程池
│   │   ├── Utils.{h,cpp}        ← 工具函数
│   │   ├── I18n.{h,cpp}         ← 国际化
│   │   ├── CrashHandler.{h,cpp} ← 崩溃处理
│   │   ├── AutoUpdater.{h,cpp}  ← 自动更新
│   │   ├── VectorStore.{h,cpp}  ← 向量存储
│   │   └── ...
│   │
│   ├── services/                ← 服务层（22个）
│   │   ├── http/HttpClient      ← HTTP 客户端
│   │   ├── crypto/              ← 加密服务
│   │   ├── llm/                 ← LLM 多 Provider
│   │   │   ├── ILLMProvider.h        ← 统一接口
│   │   │   ├── LLMService            ← 调度器
│   │   │   ├── OpenAIProvider        ← GPT-4/o1
│   │   │   ├── AnthropicProvider     ← Claude
│   │   │   ├── GeminiProvider        ← Gemini
│   │   │   └── AzureProvider         ← Azure OpenAI
│   │   ├── embed/, imggen/, ocr/    ← 其他服务（框架）
│   │   └── ...
│   │
│   ├── modules/                ← 应用逻辑层（14个）
│   │   ├── chat/              ← 对话管理
│   │   ├── assistant/         ← 助手管理
│   │   ├── knowledgebase/     ← 知识库 RAG
│   │   ├── model/             ← 模型管理
│   │   ├── agent/             ← Agent 系统
│   │   ├── automation/        ← 自动化引擎
│   │   ├── scheduler/         ← 任务调度
│   │   └── ...
│   │
│   ├── ui/                   ← UI 表现层
│   │   ├── UIFramework        ← Win32 框架
│   │   ├── MainWindow         ← 主窗口
│   │   └── ...（待补充）
│   │
│   ├── Application.{h,cpp}   ← 主应用程序
│   └── main.cpp              ← 程序入口
│
├── resources/
│   ├── models.json            ← 300+ 模型预设
│   └── i18n.json              ← 国际化字符串
│
├── tests/                     ← 单元测试
│   ├── test_logger.cpp
│   ├── test_database.cpp
│   ├── test_llm.cpp
│   └── CMakeLists.txt
│
├── CMakeLists.txt             ← 构建配置
├── vcpkg.json                 ← 包管理
├── README.md                  ← 完整文档
├── PROJECT_STATUS.md          ← 项目状态报告
└── QUICK_START.md             ← 本文件
```

---

## 🔨 立即开始编码

### 最快的开始方式：运行示例应用

应用启动时会自动：
1. 初始化日志系统
2. 加载配置
3. 初始化数据库
4. 初始化线程池
5. 加载国际化资源
6. 启动自动更新检查

查看日志输出确认各系统启动：
```
[2026-03-09 10:30:45] [INFO] [Application] Initializing Cherry Studio...
[2026-03-09 10:30:45] [INFO] [Logger] Logger initialized
[2026-03-09 10:30:45] [INFO] [Database] Database initialized at: ...
...
```

### 添加第一个功能（示例：新的 LLM Provider）

```cpp
// 1. 创建新文件 src/services/llm/MyProviderProvider.h
#pragma once
#include "ILLMProvider.h"

class MyProviderProvider : public ILLMProvider {
public:
    bool Authenticate(const std::string& api_key) override;
    LLMResponse Call(const LLMRequest& request) override;
    std::vector<std::string> ListModels() override;
private:
    std::string api_key_;
};

// 2. 实现 src/services/llm/MyProviderProvider.cpp
bool MyProviderProvider::Authenticate(const std::string& api_key) {
    api_key_ = api_key;
    CS_LOG_INFO("MyProviderProvider", "Auth successful");
    return true;
}

LLMResponse MyProviderProvider::Call(const LLMRequest& request) {
    // 在这里调用你的 Provider API
    return {"response from my provider"};
}

std::vector<std::string> MyProviderProvider::ListModels() {
    return {"model1", "model2", "model3"};
}

// 3. 在 Application::Initialize() 中注册
auto provider = std::make_unique<MyProviderProvider>();
provider->Authenticate("api-key");
LLMService::Instance().RegisterProvider("myprovider", std::move(provider));

// 4. 更新 CMakeLists.txt 添加新文件
set(SERVICES_SOURCES
    ...
    src/services/llm/MyProviderProvider.cpp
    src/services/llm/MyProviderProvider.h
    ...
)

// 5. 重新编译
cmake --build . --config Release
```

---

## 🎯 常见任务

### 任务 1：添加日志输出

```cpp
#include "infrastructure/Logger.h"

CS_LOG_DEBUG("MyCategory", "Debug message");
CS_LOG_INFO("MyCategory", "Info message");
CS_LOG_WARN("MyCategory", "Warning message");
CS_LOG_ERROR("MyCategory", "Error message");
CS_LOG_FATAL("MyCategory", "Fatal message");
```

### 任务 2：访问配置

```cpp
#include "infrastructure/Config.h"

// 读取配置
std::string api_key = Config::Instance().Get<std::string>("openai_api_key", "");
int max_tokens = Config::Instance().Get<int>("max_tokens", 2048);

// 设置配置
Config::Instance().Set("openai_api_key", "sk-...");
Config::Instance().Set("max_tokens", 4096);
// 自动保存到文件
```

### 任务 3：发送 HTTP 请求

```cpp
#include "services/http/HttpClient.h"

auto response = HttpClient::Instance().Get("https://api.example.com/endpoint");
if (response.status_code == 200) {
    CS_LOG_INFO("HTTP", "Response: " + response.body);
}
```

### 任务 4：发布/订阅事件

```cpp
#include "infrastructure/EventBus.h"
#include "infrastructure/Events.h"

// 订阅事件
EventBus::Instance().Subscribe<MessageStreamChunkEvent>([](const auto& event) {
    CS_LOG_INFO("Chat", "Chunk: " + event.delta);
});

// 发布事件
MessageStreamChunkEvent event;
event.conv_id = 1;
event.msg_id = 1;
event.delta = "Hello";
EventBus::Instance().Publish(event);
```

### 任务 5：创建对话

```cpp
#include "modules/chat/ChatManager.h"

// 创建对话
int64_t conv_id = ChatManager::Instance().CreateConversation("New Chat", assistant_id);

// 添加消息
int64_t msg_id = ChatManager::Instance().AddMessage(conv_id, "user", "Hello world");

// 获取对话
auto conv = ChatManager::Instance().GetConversation(conv_id);
```

---

## 📖 关键文档位置

| 文档 | 位置 | 内容 |
|------|------|------|
| **完整规格** | `CherryStudio_CPP_Spec_v3_Ultimate.txt` | 原始的完整功能规格（100+ 项） |
| **项目文档** | `cherry-studio-cpp-clean/README.md` | 编译、API、开发指南 |
| **项目状态** | `cherry-studio-cpp-clean/PROJECT_STATUS.md` | 已完成部分、待办清单 |
| **本文件** | `cherry-studio-cpp-clean/QUICK_START.md` | 快速开始指南 |

---

## 💡 设计原则

### 1. 单例模式
所有全局服务使用单例：
```cpp
Logger::Instance()
Database::Instance()
Config::Instance()
LLMService::Instance()
```

### 2. RAII
所有资源都使用 RAII 和智能指针：
```cpp
std::unique_ptr<ImplType> pimpl_;
std::lock_guard<std::mutex> lock(mutex_);
```

### 3. 异步优先
所有 I/O 操作在线程池异步完成：
```cpp
ThreadPool::Instance().SubmitIO([]() {
    // HTTP 请求、文件操作等
});
```

### 4. 层级分离
严格的层级单向依赖：
```
UI 层 ↓
应用逻辑层 ↓
服务层 ↓
基础设施层
```

---

## 🧪 运行测试

```powershell
# 编译后，运行所有测试
cd build
ctest --output-on-failure

# 或运行特定测试
ctest -R LoggerTest --output-on-failure
ctest -R LLMTest --output-on-failure
```

---

## 🔗 重要组件速查

### Logger 初始化
```cpp
Logger::Instance().SetLogLevel(LogLevel::INFO);
Logger::Instance().SetLogFile(Utils::GetLogsDir() + "\\app.log");
```

### Database 初始化
```cpp
Database::Instance().Initialize(Utils::GetDataDir() + "\\cs_main.db");
```

### ThreadPool 初始化
```cpp
ThreadPool::Instance().Initialize(8, 4);  // IO 线程数, CPU 线程数
```

### LLMService 使用
```cpp
// 注册 Provider
auto provider = std::make_unique<OpenAIProvider>();
provider->Authenticate("sk-...");
LLMService::Instance().RegisterProvider("openai", std::move(provider));

// 发送请求
LLMRequest req;
req.model_id = "gpt-4";
req.messages.push_back({"user", "Hello"});
LLMResponse resp = LLMService::Instance().Call("openai", req);
```

---

## ❓ 常见问题

**Q: 项目文件太多了，从哪里开始？**  
A: 从 `src/main.cpp` 开始，看程序如何初始化。然后查看 `src/Application.cpp` 看核心初始化链。

**Q: 如何添加新的模块？**  
A: 在对应的层级目录创建新文件夹，定义接口 (`.h`)，实现 (`.cpp`)，在 CMakeLists.txt 中添加。

**Q: 如何调试？**  
A: VS 2022 中直接按 F5 启动调试。日志输出会在控制台显示。

**Q: 我只想用其中某些功能？**  
A: 项目采用模块化设计，各模块相互独立。可以选择性地使用。

**Q: 文档在哪？**  
A: 主要文档见 README.md, PROJECT_STATUS.md, 以及本文件。代码中有注释说明。

---

## 🎉 你已准备好开始了！

现在你可以：
1. ✅ 编译项目
2. ✅ 查看日志输出
3. ✅ 运行单元测试
4. ✅ 开始添加功能

祝你开发愉快！

---

**有问题？**
- 查看 `PROJECT_STATUS.md` 了解项目状态
- 查看 `README.md` 了解完整 API
- 查看源代码中的注释和类文档
- 查看 `CherryStudio_CPP_Spec_v3_Ultimate.txt` 了解完整功能需求
