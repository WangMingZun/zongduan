# Cherry Studio C++ - 全智能桌面自动化系统

一个完整的 C++ 重构版 Cherry Studio AI 桌面应用，基于原版 Cherry Studio v1.7.24 功能集进行重构。

## 项目特性

- **高性能**: C++20 实现，启动时间 < 1.5s，空闲内存 < 80MB
- **全功能**: 支持原版所有功能并扩展新能力
- **安全**: AES-256-GCM 全链路加密，sqlcipher 数据库加密
- **跨平台**: 基于 Windows 原生 API (Win32 + Direct2D)

## 架构层次

1. **表现层**: Win32 + Direct2D + DirectWrite 原生渲染
2. **应用逻辑层**: 业务模块 (对话、助手、知识库等)
3. **服务层**: 技术能力封装 (LLM、OCR、屏幕捕获等)
4. **基础设施层**: 跨模块支撑 (数据库、日志、配置等)

## 功能模块

- 多模型对话 (支持 300+ 模型)
- 助手市场 (300+ 预设助手)
- 知识库 RAG 系统
- AI 绘画
- 翻译功能
- 快捷助手悬浮窗
- MCP 完整支持
- Agent 系统
- 桌面自动化引擎
- 任务调度系统

## 构建要求

- MSVC 2022 (v143)
- CMake 3.26+
- vcpkg
- Windows 10 1903+ x64 / Windows 11 x64

## 构建步骤

1. 安装 vcpkg 并集成到 MSBuild
2. 配置项目使用 vcpkg
3. 运行: `cmake -B build -S .`
4. 构建: `cmake --build build --config Release`

## 依赖管理

使用 vcpkg 管理所有第三方依赖库。

## 许可证

[根据原项目许可证填写]