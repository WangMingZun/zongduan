# Cherry Studio C++ - 使用指南

## 项目概述

Cherry Studio C++ 是一个完整的 C++ 重构版 Cherry Studio AI 桌面应用，基于原版 Cherry Studio v1.7.24 功能集进行重构，并增加了桌面自动化等高级功能。

### 主要特性
- **高性能**: C++20 实现，启动时间 < 1.5s，空闲内存 < 80MB
- **全功能**: 支持 300+ AI 模型，覆盖 20+ 服务商
- **安全**: AES-256-GCM 全链路加密，sqlcipher 数据库加密
- **跨平台**: 基于 Windows 原生 API (Win32 + Direct2D)
- **桌面自动化**: 55+ 节点类型的可视化流程编排引擎
- **AI 功能**: 知识库 RAG、Agent 系统、MCP 插件系统、OCR 识别

## 系统要求

- Windows 10 1903+ x64 或 Windows 11 x64
- MSVC 2022 (v143) 工具集
- CMake 3.26+
- 至少 4GB RAM（推荐 8GB+）
- 2GB 可用磁盘空间

## 安装方法

### 方法一：使用预构建安装包

1. 从发布页面下载 `CherryStudioCpp-Setup.exe`
2. 以管理员权限运行安装程序
3. 按照安装向导完成安装
4. 启动应用程序

### 方法二：从源码构建

1. 确保已安装 Visual Studio 2022 和 CMake
2. 克隆项目仓库：
   ```
   git clone <repository-url>
   cd cherry-studio-cpp
   ```
3. 安装 vcpkg 并集成到构建系统：
   ```
   git clone https://github.com/Microsoft/vcpkg.git
   cd vcpkg
   .\bootstrap-vcpkg.bat
   .\vcpkg integrate install
   ```
4. 配置并构建项目：
   ```
   mkdir build
   cd build
   cmake .. -DCMAKE_TOOLCHAIN_FILE="<path-to-vcpkg>/scripts/buildsystems/vcpkg.cmake" -G "Visual Studio 17 2022" -A x64
   cmake --build . --config Release
   ```

## 主要功能

### AI 对话
- 支持 300+ 模型，包括 OpenAI、Anthropic、Google、Azure、DeepSeek、通义千问等
- 一问多答：同时向多个模型提问并对比结果
- 消息编辑和重新生成
- 推理模型 Thinking Block 折叠显示
- 代码块编辑功能

### 助手系统
- 300+ 预设助手，涵盖编程、写作、翻译、教育等领域
- 自定义助手创建和管理
- AI 优化 Prompt 功能

### 知识库 RAG
- 支持 PDF、DOCX、PPTX、XLSX、TXT、MD 等多种文档格式
- Sitemap 批量导入功能
- 向量检索和 Reranking 重排序
- 实时检索测试

### 桌面自动化
- 55+ 节点类型的可视化流程编排
- 鼠标、键盘、窗口控制
- 屏幕 OCR 识别和图像元素定位
- 任务调度系统

### Agent 系统
- 独立 Agent 系统，支持持久化 session
- 内置 REST API Server
- 工具调用循环和调用链追踪
- AskUserQuestion 工具

### 其他功能
- AI 绘画（DALL-E、Stable Diffusion 等）
- 独立翻译面板
- 快捷助手悬浮窗（全局热键）
- MCP 完整支持
- 20+ 语言本地化
- cherrystudio:// 深度链接
- 数据备份（本地/WebDAV/S3）

## 配置指南

### 模型配置
1. 进入"设置" → "模型服务"
2. 添加/编辑 Provider，输入 API Key
3. 可配置多 API Key 轮询以避免速率限制
4. 一键获取模型列表

### 知识库配置
1. 进入"知识库" → "新建知识库"
2. 选择嵌入模型
3. 配置分块参数
4. 添加文档或 URL

### 桌面自动化
1. 进入"自动化" → "新建流程"
2. 从节点面板拖拽节点到画布
3. 连接节点建立执行流程
4. 配置节点参数并运行

## 安全特性

- 所有敏感数据（API Key、对话内容）使用 AES-256-GCM 加密存储
- sqlcipher 数据库加密
- 内存安全：API Key 使用完 100ms 内清零
- 本地优先：默认数据存储在 %APPDATA%，不主动上传用户数据

## 故障排除

### 构建问题
- 确保 vcpkg 工具链文件路径正确
- 检查所有依赖是否正确安装
- 参考 COMPILATION_GUIDE.md 获得详细构建说明

### 运行时问题
- 检查 Windows 版本是否满足要求
- 确保 Visual C++ Redistributable 已安装
- 查看日志文件获取详细错误信息

## 性能指标

- 冷启动时间: < 1.5 秒
- 空闲 RAM: < 80 MB
- 流式 TTFT: < 500ms
- OCR 识别延迟: < 200ms
- 向量检索延迟: < 50ms

## 更新日志

Cherry Studio C++ 项目实现了 Cherry Studio v1.7.24 的全部功能，并增加了以下超越原版的特性：
1. 桌面自动化引擎（55+节点类型）
2. 可视化节点式流程编排
3. 任务调度系统
4. AES-256-GCM 全链路加密
5. 启动时间 <1.5s，空闲内存 <80MB
6. 屏幕 OCR 内容识别 + 图像元素定位
7. DXGI 高性能屏幕捕获（<2ms）
8. 无 Electron 沙箱：完整 Win32 系统 API 访问

## 技术支持

如需技术支持或报告问题，请：
1. 查看项目文档
2. 提交 GitHub Issues
3. 参考社区论坛