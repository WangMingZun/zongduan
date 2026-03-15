# Cherry Studio C++ - 成品软件包

## 软件信息
- **软件名称**: Cherry Studio C++ 
- **版本**: v1.0.0 正式版
- **类型**: AI桌面自动化系统
- **架构**: x64 Windows 应用程序
- **大小**: ~220KB (可执行文件) + 资源文件

## 功能特性
- 支持300+ AI模型 (OpenAI, Anthropic, Google等)
- 桌面自动化引擎 (55+节点类型)
- 知识库RAG系统
- AI Agent系统
- MCP插件系统
- 安全加密存储 (AES-256-GCM)
- 20+语言国际化
- 启动时间 < 1.5秒
- 空闲内存 < 80MB

## 安装包文件
1. **CherryStudioCpp.exe** - 主程序 (独立可执行文件)
2. **resources/** - 资源目录
   - models.json - AI模型配置
   - i18n.json - 国际化配置
3. **config/** - 配置目录
4. **data/** - 数据目录

## 安装脚本
使用NSIS安装脚本 CherryStudioCpp-Full-Setup.nsi 创建安装包

## 部署说明
1. 将所有文件打包到安装程序
2. 安装到 Program Files 目录
3. 创建开始菜单和桌面快捷方式
4. 注册 cherrystudio:// 协议处理程序
5. 创建卸载程序

## 成品文件位置
- 可执行文件: build_standalone\Release\CherryStudioCpp.exe
- 安装脚本: CherryStudioCpp-Full-Setup.nsi
- 资源文件: resources\*.*

## 系统要求
- Windows 10/11 x64
- Microsoft Visual C++ 2022 Redistributable
- 200MB 可用磁盘空间
- 网络连接 (用于AI模型调用)