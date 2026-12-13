# Cherry Studio C++

Cherry Studio（AI 桌面应用）的 C++20 原生重写：把 Electron + React 换成 Win32 + Direct2D / DirectWrite，功能集照原版 v1.7.24 逐项搬过来，目标是把启动时间和常驻内存压下来。

仓里除了代码，还留着这个工程沉淀下来的调研报告和三篇论文草稿。

## 仓库地图

| 路径 | 是什么 |
| --- | --- |
| `cherry-studio-cpp-clean/` | C++ 源码本体，263 个源文件分四层：`infrastructure` 48 / `services` 72 / `modules` 92 / `ui` 45，另含 `tests/`、CMake 与 vcpkg 配置、安装包脚本 |
| `CherryStudio_CPP_外界调研补充报告.txt` | 原版功能集与外部竞品调研 |
| `论文1_面向桌面自动化的多模态大模型调度系统.txt` | 论文草稿 |
| `论文2_基于语义缓存的大模型API成本优化.txt` | 论文草稿 |
| `论文3_MCP协议的扩展设计面向桌面自动化.txt` | 论文草稿 |
| `工程策册/` | 功能规格（Spec v3 Ultimate）、施工要求、施工记录、工程参考知识库 |

## 想看代码，按这个顺序

1. `cherry-studio-cpp-clean/QUICK_START.md` — 五分钟把它编出来
2. `cherry-studio-cpp-clean/README.md` — 项目说明与架构分层
3. `cherry-studio-cpp-clean/INDEX.md` — 文件与代码位置导航
4. `cherry-studio-cpp-clean/PROJECT_STATUS.md` — 逐模块完成度

## 构建

- MSVC 2022（v143）/ C++20，编译选项 `/W4 /WX /permissive-`
- CMake 3.26+，依赖走 vcpkg（见 `cherry-studio-cpp-clean/vcpkg.json`）
- Windows 10 1903+ x64 或 Windows 11 x64

## 读代码之前先知道

- 最后一次代码提交是 2026-03-15，之后没有再动。
- 基础设施层和服务层相对完整，UI 层与部分业务模块仍是框架状态。`PROJECT_STATUS.md` 按模块标了「完全」和「框架」两档，别把后者读成可用。
- 子项目根目录还留着 82 份 PHASE1~17 的过程报告，是当时的施工记录，按日期读比按文件名读省事。

## 许可

MIT，见 `LICENSE`。
