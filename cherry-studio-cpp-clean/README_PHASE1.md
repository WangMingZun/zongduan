# Cherry Studio C++ 重构·全智能桌面自动化系统

## 项目状态

🚧 **Phase 1: 基础设施层构建中**

## 项目简介

基于 Cherry Studio v1.7.24 的 C++ 原生重构项目，实现全面超越原版的性能和功能。

### 核心特性

- 🚀 **高性能**: 启动 <1.5s, 空闲内存 <80MB
- 🔒 **高安全**: AES-256-GCM 全链路加密
- 🤖 **桌面自动化**: 可视化节点式流程编排
- 🌐 **300+ 模型**: 支持 20+ AI 服务提供商
- 📦 **完整功能**: 100% 覆盖 Cherry Studio 全部功能

## 技术栈

- **语言**: C++20
- **编译器**: MSVC 2022 (v143)
- **UI**: Win32 + Direct2D 1.1 + DirectWrite
- **网络**: WinHTTP
- **加密**: Windows CNG (BCrypt)
- **数据库**: SQLite 3.45+ + sqlcipher + sqlite-vec
- **OCR**: Windows.Media.Ocr + Tesseract + PaddleOCR

## 开发阶段

| Phase | 内容 | 状态 |
|-------|------|------|
| 1 | infrastructure/ + CMake + vcpkg | 🚧 进行中 |
| 2 | services/http + crypto | ⏳ 待开始 |
| 3 | services/llm (Provider 框架) | ⏳ 待开始 |
| 4 | services/embed + VectorStore + DocumentIngester | ⏳ 待开始 |
| 5 | RAG Engine + RerankService | ⏳ 待开始 |
| 6 | Chat + Assistant + Model + Prompt 管理 | ⏳ 待开始 |
| 7 | Agent 系统（Executor + ApiServer + CallTracer） | ⏳ 待开始 |
| 8 | MCP 完整支持（传输 + 内置插件） | ⏳ 待开始 |
| 9 | Notes + GlobalSearch + FileManager | ⏳ 待开始 |
| 10 | ImageGen + Paint + WebSearch | ⏳ 待开始 |
| 11 | Backup(9 种) + Export(9 种) | ⏳ 待开始 |
| 12 | OCR + Screen + Input + Window 服务 | ⏳ 待开始 |
| 13 | Automation Engine（55+ 节点类型） | ⏳ 待开始 |
| 14 | Scheduler + AutoUpdater | ⏳ 待开始 |
| 15 | UI 完整实现（Win32+D2D 渲染） | ⏳ 待开始 |
| 16 | 全 Provider + i18n + URL Scheme + 性能优化 | ⏳ 待开始 |

## 快速开始

### 前置要求

- Windows 10 1903+ x64 / Windows 11 x64
- Visual Studio 2022 (v143 toolset)
- CMake 3.26+
- vcpkg

### 安装依赖

```powershell
cd cherry-studio-cpp-clean
vcpkg install
```

### 编译

```powershell
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=[vcpkg-root]/scripts/buildsystems/vcpkg.cmake
cmake --build . --config Release
```

## 项目结构

```
cherry-studio-cpp-clean/
├── src/
│   ├── main.cpp                    # 入口点
│   ├── Application.h/.cpp          # 应用单例
│   ├── infrastructure/             # 基础设施层
│   │   ├── Logger.h/.cpp          # 分级异步日志
│   │   ├── CrashHandler.h/.cpp    # SEH + MiniDump
│   │   ├── Database.h/.cpp        # SQLite+sqlcipher RAII
│   │   ├── VectorStore.h/.cpp     # sqlite-vec 向量存储
│   │   ├── Config.h/.cpp          # 配置管理器（AES 加密）
│   │   ├── EventBus.h/.cpp        # C++20 事件总线
│   │   ├── Events.h               # 预定义事件类型
│   │   ├── ThreadPool.h/.cpp      # jthread 线程池
│   │   ├── I18n.h/.cpp            # 20+ 语言本地化
│   │   ├── AutoUpdater.h/.cpp     # 自动更新系统
│   │   └── Utils.h/.cpp           # 工具函数
│   ├── services/                   # 服务层
│   │   ├── http/                  # HTTP 客户端
│   │   ├── crypto/                # AES-256-GCM 加密
│   │   ├── llm/                   # LLM Provider 统一接口
│   │   ├── imggen/                # 图像生成
│   │   ├── embed/                 # 向量嵌入
│   │   ├── rerank/                # Reranking
│   │   ├── websearch/             # 联网搜索
│   │   ├── backup/                # 备份（Local/WebDAV/S3）
│   │   ├── export/                # 导出（9 种目标）
│   │   ├── ocr/                   # OCR 三引擎
│   │   ├── screen/                # 屏幕捕获
│   │   ├── input/                 # 输入注入
│   │   └── window/                # 窗口控制
│   ├── modules/                    # 应用逻辑层
│   │   ├── chat/                  # 对话管理
│   │   ├── assistant/             # 助手市场
│   │   ├── agent/                 # Agent 系统
│   │   ├── model/                 # 模型管理
│   │   ├── prompt/                # 提示词模板
│   │   ├── knowledgebase/         # 知识库 RAG
│   │   ├── paint/                 # AI 绘画
│   │   ├── translate/             # 翻译
│   │   ├── notes/                 # 笔记功能
│   │   ├── websearch/             # 联网搜索管理
│   │   ├── mcp/                   # MCP 管理
│   │   ├── codetools/             # CLI Agent
│   │   ├── filemgr/               # 文件管理
│   │   ├── globsearch/            # 全局搜索
│   │   ├── export/                # 导出管理
│   │   ├── automation/            # 桌面自动化
│   │   └── scheduler/             # 任务调度
│   └── ui/                         # 表现层
│       ├── UIFramework.h/.cpp     # Win32 工厂
│       ├── MainWindow.h/.cpp      # 主窗口
│       ├── Renderer.h/.cpp        # D2D 渲染
│       ├── Theme.h/.cpp           # 主题系统
│       ├── controls/              # UI 控件
│       ├── views/                 # 视图
│       └── dialogs/               # 对话框
├── resources/                      # 资源文件
│   ├── models.json                # 300+ 模型预设
│   ├── assistants.json            # 300+ 助手预设
│   ├── i18n/                      # 20+ 语言
│   └── icons/                     # 图标
├── tests/                          # 单元测试
├── CMakeLists.txt                  # CMake 配置
└── vcpkg.json                      # vcpkg 依赖
```

## 文档

- [项目设计说明书](../CherryStudio_CPP_Spec_v3_Ultimate.txt)
- [构建说明](BUILD_INSTRUCTIONS.txt)
- [使用指南](USAGE_GUIDE.md)

## 功能覆盖

✅ **已实现**：基础设施框架、CMake 配置、vcpkg 依赖
⏳ **计划中**：按 Phase 顺序逐步实现全部 200+ 功能

### 完整功能清单

详见设计说明书第零章（A-R 大类 + X 系列超越功能）

## 许可证

本项目遵循与原版相同的开源协议。

---

**CS-CPP-ARCH-003 | v3.0 | Phase 1 实施中**

**最后更新**: 2026-03-11
