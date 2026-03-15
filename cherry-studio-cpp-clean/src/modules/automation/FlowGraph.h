#pragma once

#include <string>
#include <memory>
#include <vector>
#include <map>
#undef map

namespace cs {

enum class NodeType {
    // 控制流
    Start, End, Comment, Condition, Loop, WaitDelay, SubFlow, TryCatch,
    Breakpoint,                           // 调试断点

    // 鼠标（9个）
    MouseMove, MouseClick, MouseDoubleClick, MouseRightClick,
    MouseDown, MouseUp, MouseScroll, MouseDrag, MouseRightDrag,

    // 键盘（4个）
    KeyPress, KeyCombo, TypeString, TypeStringClipboard,

    // 屏幕识别（9个）
    Screenshot, CaptureRegion, OcrRegion, OcrFullScreen,
    FindElement, WaitForElement, WaitForText, WaitForElementGone,
    DescribeScreen,                        // 截图→vision 模型描述

    // 窗口进程（10个）
    ActivateWindow, CloseWindow, MinimizeWindow, MaximizeWindow,
    ResizeWindow, MoveWindow, FindWindow, StartProcess, KillProcess,
    WaitForProcess, SetWindowTopmost,

    // AI 增强（3个）
    LLMCall, OcrToVariable, AiDecision,   // AiDecision: LLM 判断条件（返回 true/false）

    // 剪贴板（3个）
    ClipboardRead, ClipboardWrite, ClipboardClear,

    // 文件系统（6个）
    FileRead, FileWrite, FileDelete, FileCopy, FolderCreate, FolderList,

    // 系统（4个）
    Notification, PlaySound, RunShellCommand, SetEnvironmentVariable,

    // 变量（4个）
    SetVariable, IncrementVariable, StringFormat, RegexExtract,

    // 数据处理（4个）
    JsonParse, JsonFormat, ListGet, ListAppend,

    // 网络（2个）
    HttpRequest, WebhookWait,
};

struct FlowNode {
    std::string id;
    NodeType type;
    std::string name;
    std::string description;
    std::map<std::string, std::string> parameters;  // Node-specific parameters
    std::vector<std::string> input_ports;   // Input connections
    std::vector<std::string> output_ports;  // Output connections
    int x = 0, y = 0;  // Position in the flow editor
    bool is_breakpoint = false;
};

struct FlowConnection {
    std::string id;
    std::string source_node_id;
    std::string source_port;
    std::string target_node_id;
    std::string target_port;
};

class FlowGraph {
public:
    FlowGraph();
    ~FlowGraph();

    void AddNode(const FlowNode& node);
    void RemoveNode(const std::string& nodeId);
    void AddConnection(const FlowConnection& connection);
    void RemoveConnection(const std::string& connectionId);
    
    std::vector<FlowNode> GetNodes() const;
    std::vector<FlowConnection> GetConnections() const;
    
    void Clear();
    bool Validate() const;  // Validates the flow for cycles, etc.
    
    // Serialization
    std::string Serialize() const;
    bool Deserialize(const std::string& json);

private:
    std::vector<FlowNode> nodes_;
    std::vector<FlowConnection> connections_;
};

} // namespace cs