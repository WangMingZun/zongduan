================================================================================
💾 Cherry Studio C++ - 代码复制与快速集成指南
================================================================================

## 📋 代码已生成，现在需要做什么？

所有的完整代码已经生成在以下文档中。按照本指南，将代码复制到对应的文件中，
然后即可编译运行！

================================================================================
## 🔄 代码复制流程

### 第 1 步：检查现有文件

以下文件已在 Visual Studio 中创建，但可能只有框架代码：

```
src/infrastructure/
  ├─ Database.h ✅ (已更新)
  ├─ Database.cpp ✅ (已更新)
  ├─ Utils.h ✅ (保留，框架完整)
  ├─ Utils.cpp ⬜ (需要生成)
  ├─ Config.h ⬜ (已有框架)
  ├─ Config.cpp ⬜ (已有框架)
  ├─ EventBus.h ✅ (保留，框架完整)
  ├─ Events.h ✅ (保留，框架完整)
  └─ Logger.h, ThreadPool.h, CrashHandler.h, AutoUpdater.h (已有，保留)

src/services/
  ├─ http/
  │   ├─ HttpClient.h (已有框架)
  │   └─ HttpClient.cpp (已有框架)
  ├─ crypto/
  │   ├─ CryptoService.h (已有框架)
  │   └─ CryptoService.cpp (需要补充)
  └─ llm/
      ├─ ILLMProvider.h (需要创建)
      ├─ LLMService.h (需要创建)
      ├─ LLMService.cpp (需要创建)
      ├─ OpenAIProvider.h (需要创建)
      └─ OpenAIProvider.cpp (需要创建)

src/modules/
  ├─ chat/
  │   ├─ ChatManager.h (已有框架)
  │   └─ ChatManager.cpp (已有框架)
  ├─ assistant/
  │   ├─ AssistantManager.h (已有框架)
  │   └─ AssistantManager.cpp (已有框架)
  └─ model/
      ├─ ModelManager.h (已有框架)
      └─ ModelManager.cpp (已有框架)

src/
  ├─ Application.h (已有框架)
  ├─ Application.cpp (已有框架)
  └─ main.cpp (已有框架)

src/ui/
  ├─ UIFramework.h (已有框架)
  ├─ UIFramework.cpp (已有框架)
  ├─ MainWindow.h (已有框架)
  └─ MainWindow.cpp (已有框架)
```

### 第 2 步：从文档复制代码

根据以下对应关系，从文档中复制代码到文件中：

| 代码来源文档 | 复制到 | 文件 |
|---|---|---|
| PROJECT_SUMMARY.md | 阅读 | (参考文档) |
| INFRASTRUCTURE_COMPLETE_CODE.md | ✅ 已复制 | Database.h/cpp |
| LLM_SERVICE_CODE.md | 📋 待复制 | 见下面 |
| MANAGERS_CODE.md | 📋 待复制 | 见下面 |
| APPLICATION_UI_CODE.md | 📋 待复制 | 见下面 |
| COMPILATION_GUIDE.md | 阅读 | (编译指南) |

#### 来自 LLM_SERVICE_CODE.md 的代码

**复制到 src/services/llm/ILLMProvider.h**:
```
文档中的: "FILE: src/services/llm/ILLMProvider.h" 部分
→ 复制到: src/services/llm/ILLMProvider.h
说明：定义了 Message, LLMRequest, ILLMProvider 接口
```

**复制到 src/services/llm/OpenAIProvider.h**:
```
文档中的: "FILE: src/services/llm/OpenAIProvider.h" 部分
→ 复制到: src/services/llm/OpenAIProvider.h
说明：OpenAI 实现的头文件
```

**复制到 src/services/llm/OpenAIProvider.cpp**:
```
文档中的: "FILE: src/services/llm/OpenAIProvider.cpp" 部分
→ 复制到: src/services/llm/OpenAIProvider.cpp
说明：OpenAI API 的完整实现
```

**复制到 src/services/llm/LLMService.h**:
```
文档中的: "FILE: src/services/llm/LLMService.h" 部分
→ 复制到: src/services/llm/LLMService.h
说明：LLM 服务入口，多 Provider 支持
```

**复制到 src/services/llm/LLMService.cpp**:
```
文档中的: "FILE: src/services/llm/LLMService.cpp" 部分
→ 复制到: src/services/llm/LLMService.cpp
说明：LLMService 的完整实现
```

#### 来自 MANAGERS_CODE.md 的代码

**复制到 src/modules/chat/ChatManager.h**:
```
文档中的: "FILE: src/modules/chat/ChatManager.h" 部分
→ 复制到: src/modules/chat/ChatManager.h
```

**复制到 src/modules/chat/ChatManager.cpp**:
```
文档中的: "FILE: src/modules/chat/ChatManager.cpp" 部分
→ 复制到: src/modules/chat/ChatManager.cpp
```

**复制到 src/modules/assistant/AssistantManager.h**:
```
文档中的: "FILE: src/modules/assistant/AssistantManager.h" 部分
→ 复制到: src/modules/assistant/AssistantManager.h
```

**复制到 src/modules/assistant/AssistantManager.cpp**:
```
文档中的: "FILE: src/modules/assistant/AssistantManager.cpp" 部分
→ 复制到: src/modules/assistant/AssistantManager.cpp
```

**复制到 src/modules/model/ModelManager.h**:
```
文档中的: "FILE: src/modules/model/ModelManager.h" 部分
→ 复制到: src/modules/model/ModelManager.h
```

**复制到 src/modules/model/ModelManager.cpp**:
```
文档中的: "FILE: src/modules/model/ModelManager.cpp" 部分
→ 复制到: src/modules/model/ModelManager.cpp
```

#### 来自 APPLICATION_UI_CODE.md 的代码

**复制到 src/Application.h**:
```
文档中的: "FILE: src/Application.h" 部分
→ 复制到: src/Application.h
```

**复制到 src/Application.cpp**:
```
文档中的: "FILE: src/Application.cpp" 部分
→ 复制到: src/Application.cpp
```

**复制到 src/ui/UIFramework.h**:
```
文档中的: "FILE: src/ui/UIFramework.h" 部分
→ 复制到: src/ui/UIFramework.h
```

**复制到 src/ui/UIFramework.cpp**:
```
文档中的: "FILE: src/ui/UIFramework.cpp" 部分
→ 复制到: src/ui/UIFramework.cpp
```

**复制到 src/ui/MainWindow.h**:
```
文档中的: "FILE: src/ui/MainWindow.h" 部分
→ 复制到: src/ui/MainWindow.h
```

**复制到 src/ui/MainWindow.cpp**:
```
文档中的: "FILE: src/ui/MainWindow.cpp" 部分
→ 复制到: src/ui/MainWindow.cpp
```

### 第 3 步：验证包含关系

确保所有 #include 指令正确。关键包含关系：

```cpp
// Application.cpp 需要包含：
#include "infrastructure/Logger.h"
#include "infrastructure/Database.h"
#include "infrastructure/Config.h"
#include "infrastructure/EventBus.h"
#include "infrastructure/ThreadPool.h"
#include "ui/MainWindow.h"
#include "services/llm/LLMService.h"
#include "modules/chat/ChatManager.h"
#include "modules/assistant/AssistantManager.h"
#include "modules/model/ModelManager.h"

// ChatManager.cpp 需要包含：
#include "infrastructure/Database.h"
#include "infrastructure/Logger.h"
#include "services/llm/LLMService.h"

// LLMService.cpp 需要包含：
#include "OpenAIProvider.h"
#include "infrastructure/Logger.h"

// OpenAIProvider.cpp 需要包含：
#include "services/http/HttpClient.h"
#include "infrastructure/Logger.h"
#include <nlohmann/json.hpp>
```

### 第 4 步：编译前检查清单

- ✅ 所有 .h 文件已创建
- ✅ 所有 .cpp 文件已创建
- ✅ #include 路径正确
- ✅ 命名空间一致（都在 namespace cs）
- ✅ 没有循环包含（circular includes）
- ✅ Database 初始化代码已添加到 Application.cpp

### 第 5 步：编译

```powershell
# 方式 1: Visual Studio IDE
File → Open Folder → 选择项目文件夹
Build → Build All (Ctrl+Shift+B)

# 方式 2: 命令行
cmake -B build -G "Visual Studio 17 2022"
cmake --build build --config Release
```

### 第 6 步：运行与测试

```powershell
# 运行生成的可执行文件
.\build\Release\CherryStudio.exe

# 或在 Visual Studio 中调试
Debug → Start Debugging (F5)
```

================================================================================
## 🔍 代码复制详细说明

### 📖 如何从 Markdown 文档中有效地复制代码

1. **定位代码块**
   - 查找 `=== FILE: ... ===` 或 `FILE: ...` 标记
   - 或查找 ````cpp``` 代码块

2. **选择完整代码**
   - 从第一行选到最后一行（不包括文件标记）
   - 确保包含所有 includes 和实现细节

3. **覆盖原有文件**
   - 在 VS Code 或 Visual Studio 中打开对应的 .h/.cpp 文件
   - Ctrl+A 全选，然后粘贴新代码
   - 保存文件

4. **验证格式**
   - 检查缩进是否正确（如有自动格式化，可忽略）
   - 检查是否有红色波浪线（编译错误）
   - 检查 IntelliSense 是否能识别符号

### ⚠️ 常见复制问题

**问题 1: 代码中有特殊标记（===FI LE: ...===）**
- 解决：只复制代码块，不复制标记行

**问题 2: 代码块之间有说明文字**
- 解决：跳过说明文字，只复制代码

**问题 3: 推荐的代码格式与文档不完全一致**
- 解决：代码逻辑正确即可，格式可通过 IDE 自动化工具调整

**问题 4: 某些文件的代码分散在多个部分**
- 解决：按照文件标记，找到完整的代码块，一次性复制

================================================================================
## 📊 复制进度追踪表

| 文件 | 来源文档 | 状态 | 备注 |
|---|---|---|---|
| Database.h | INFRASTRUCTURE_COMPLETE_CODE.md | ✅ 已复制 | 已更新 |
| Database.cpp | INFRASTRUCTURE_COMPLETE_CODE.md | ✅ 已复制 | 已更新 |
| Utils.h | 保留现有 | ✅ 保留 | 框架完整 |
| Utils.cpp | 待补充 | ⬜ 待做 | 日后补充 |
| ILLMProvider.h | LLM_SERVICE_CODE.md | 待复制 | 👈 现在开始 |
| OpenAIProvider.h | LLM_SERVICE_CODE.md | 待复制 | |
| OpenAIProvider.cpp | LLM_SERVICE_CODE.md | 待复制 | |
| LLMService.h | LLM_SERVICE_CODE.md | 待复制 | |
| LLMService.cpp | LLM_SERVICE_CODE.md | 待复制 | |
| ChatManager.h | MANAGERS_CODE.md | 待复制 | |
| ChatManager.cpp | MANAGERS_CODE.md | 待复制 | |
| AssistantManager.h | MANAGERS_CODE.md | 待复制 | |
| AssistantManager.cpp | MANAGERS_CODE.md | 待复制 | |
| ModelManager.h | MANAGERS_CODE.md | 待复制 | |
| ModelManager.cpp | MANAGERS_CODE.md | 待复制 | |
| Application.h | APPLICATION_UI_CODE.md | 待复制 | |
| Application.cpp | APPLICATION_UI_CODE.md | 待复制 | |
| UIFramework.h | APPLICATION_UI_CODE.md | 待复制 | |
| UIFramework.cpp | APPLICATION_UI_CODE.md | 待复制 | |
| MainWindow.h | APPLICATION_UI_CODE.md | 待复制 | |
| MainWindow.cpp | APPLICATION_UI_CODE.md | 待复制 | |

================================================================================
## 🎯 快速开始：5 分钟编译

**假设你已经下载了所有代码文档，现在要快速编译：**

1. **打开每个文档**（按优先级）：
   - LLM_SERVICE_CODE.md
   - MANAGERS_CODE.md
   - APPLICATION_UI_CODE.md

2. **按文件顺序复制代码**（建议使用 Ctrl+C 和 Ctrl+V）：
   - 打开源文档的 FILE 部分
   - 在 VS 中打开对应的 .h/.cpp 文件
   - 全选后粘贴（Ctrl+A, Ctrl+V）
   - 保存（Ctrl+S）

3. **编译**：
   ```
   Ctrl+Shift+B (Build Solution)
   ```

4. **修复编译错误**（如有）：
   - 检查 #include 路径
   - 确保所有文件都已复制
   - 检查 nlohmann-json 和 sqlite3.lib 是否已链接

5. **运行**：
   ```
   Ctrl+F5 (Run Without Debugging)
   ```

================================================================================
现在就开始复制代码，15 分钟内你将拥有一个完全可编译的 Cherry Studio C++！
================================================================================
