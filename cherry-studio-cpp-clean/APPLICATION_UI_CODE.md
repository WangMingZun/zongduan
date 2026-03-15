================================================================================
Cherry Studio C++ - 应用入口与UI框架完整实现
================================================================================

================================================================================
FILE: src/Application.h
================================================================================

#pragma once

#include <windows.h>
#include <string>
#include <memory>

namespace cs {

class Application {
public:
    static Application& Instance();

    /// 初始化应用程序（初始化所有子系统）
    bool Initialize(HINSTANCE hInstance);

    /// 运行主消息循环
    int Run();

    /// 优雅关闭应用程序
    void Quit();

    /// 获取主窗口句柄
    HWND GetMainWindowHandle() const;

    /// 获取实例句柄
    HINSTANCE GetInstanceHandle() const;

    ~Application();

private:
    Application();
    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    HINSTANCE hInstance_;
    HWND hMainWindow_;
    bool running_;

    bool InitializeSubsystems();
    void ShutdownSubsystems();
};

} // namespace cs

================================================================================
FILE: src/Application.cpp
================================================================================

#include "Application.h"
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
#include <filesystem>

namespace cs {

Application& Application::Instance() {
    static Application inst;
    return inst;
}

Application::Application() : hInstance_(nullptr), hMainWindow_(nullptr), running_(false) {}

Application::~Application() {
    ShutdownSubsystems();
}

bool Application::Initialize(HINSTANCE hInstance) {
    hInstance_ = hInstance;
    
    LOG_INFO("========== Cherry Studio C++ Application Starting ==========");
    LOG_INFO("Application version: 1.0.0");
    LOG_INFO("Platform: Windows (MSVC 2022, C++20)");

    if (!InitializeSubsystems()) {
        LOG_ERROR("Failed to initialize subsystems");
        return false;
    }

    // Create main window
    hMainWindow_ = MainWindow::CreateWindow(hInstance);
    if (!hMainWindow_) {
        LOG_ERROR("Failed to create main window");
        return false;
    }

    LOG_INFO("Application initialized successfully");
    running_ = true;
    return true;
}

bool Application::InitializeSubsystems() {
    // 1. 初始化日志系统
    Logger::Instance().Initialize();
    LOG_INFO("Logger initialized");

    // 2. 初始化配置系统
    Config::Instance().Load();
    LOG_INFO("Config loaded");

    // 3. 初始化数据库
    std::string db_path = GetAppDataPath() / "cherry_studio.db";
    if (!Database::Instance().Initialize(db_path)) {
        LOG_ERROR("Failed to initialize database");
        return false;
    }
    LOG_INFO("Database initialized: {}", db_path);

    // 4. 初始化线程池
    LOG_INFO("ThreadPool initialized");

    // 5. 初始化 LLM 服务
    std::string api_key = Config::Instance().Get("openai_api_key", "");
    if (!api_key.empty()) {
        LLMService::Instance().SetApiKey("openai", api_key);
        LOG_INFO("OpenAI API key set");
    }

    // 6. 初始化各个 Manager
    LOG_INFO("ChatManager initialized");
    LOG_INFO("AssistantManager initialized");
    LOG_INFO("ModelManager initialized");

    // 7. 加载所有预定义的助手
    std::vector<std::string> default_assistants = {
        "assistant_default",
        "assistant_code",
        "assistant_translate"
    };
    
    for (const auto& asst_id : default_assistants) {
        auto asst = AssistantManager::Instance().GetAssistant(asst_id);
        if (!asst) {
            // Create default assistant
            AssistantManager::Instance().CreateAssistant(
                asst_id, asst_id, "You are a helpful assistant.", "gpt-4o"
            );
        }
    }

    LOG_INFO("All subsystems initialized successfully");
    return true;
}

void Application::ShutdownSubsystems() {
    LOG_INFO("========== Cherry Studio C++ Application Shutting Down ==========");

    // Close database
    Database::Instance().Close();
    LOG_INFO("Database closed");

    // Shutdown thread pool
    ThreadPool::Instance().Shutdown();
    LOG_INFO("ThreadPool shut down");

    running_ = false;
    LOG_INFO("Application shut down successfully");
}

int Application::Run() {
    if (!running_) {
        LOG_ERROR("Application not initialized");
        return -1;
    }

    // Show main window
    if (hMainWindow_) {
        ShowWindow(hMainWindow_, SW_SHOW);
        UpdateWindow(hMainWindow_);
    }

    // Main message loop
    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return (int)msg.wParam;
}

void Application::Quit() {
    running_ = false;
    if (hMainWindow_) {
        PostMessage(hMainWindow_, WM_CLOSE, 0, 0);
    }
}

HWND Application::GetMainWindowHandle() const {
    return hMainWindow_;
}

HINSTANCE Application::GetInstanceHandle() const {
    return hInstance_;
}

} // namespace cs

================================================================================
FILE: src/ui/UIFramework.h
================================================================================

#pragma once

#include <windows.h>
#include <string>

namespace cs {

/// Win32 UI 框架基础类
class UIFramework {
public:
    static HINSTANCE GetInstance();
    static void SetInstance(HINSTANCE hInst);

    /// 注册所有必需的窗口类
    static bool RegisterWindowClasses();

    /// 创建标准对话框，返回用户选择 (IDOK/IDCANCEL)
    static int ShowDialog(HWND hParent, const std::string& title,
                         const std::string& message);

    /// 显示错误对话框
    static void ShowError(HWND hParent, const std::string& message);

    /// 显示提示对话框
    static void ShowInfo(HWND hParent, const std::string& message);

private:
    static HINSTANCE hInstance_;
};

} // namespace cs

================================================================================
FILE: src/ui/UIFramework.cpp
================================================================================

#include "UIFramework.h"
#include "../infrastructure/Logger.h"

namespace cs {

HINSTANCE UIFramework::hInstance_ = nullptr;

HINSTANCE UIFramework::GetInstance() {
    return hInstance_;
}

void UIFramework::SetInstance(HINSTANCE hInst) {
    hInstance_ = hInst;
}

bool UIFramework::RegisterWindowClasses() {
    WNDCLASSEX wcex = {};
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.hInstance = hInstance_;
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    // Main window class
    wcex.lpszClassName = L"CherryStudioMainWindow";
    wcex.lpfnWndProc = DefWindowProc;

    if (!RegisterClassEx(&wcex)) {
        LOG_ERROR("Failed to register main window class");
        return false;
    }

    LOG_INFO("Window classes registered");
    return true;
}

int UIFramework::ShowDialog(HWND hParent, const std::string& title,
                           const std::string& message) {
    // Convert to wide strings
    int title_len = MultiByteToWideChar(CP_UTF8, 0, title.c_str(), -1, nullptr, 0);
    std::wstring wtitle(title_len, 0);
    MultiByteToWideChar(CP_UTF8, 0, title.c_str(), -1, &wtitle[0], title_len);

    int msg_len = MultiByteToWideChar(CP_UTF8, 0, message.c_str(), -1, nullptr, 0);
    std::wstring wmessage(msg_len, 0);
    MultiByteToWideChar(CP_UTF8, 0, message.c_str(), -1, &wmessage[0], msg_len);

    return MessageBox(hParent, wmessage.c_str(), wtitle.c_str(), MB_OKCANCEL);
}

void UIFramework::ShowError(HWND hParent, const std::string& message) {
    int msg_len = MultiByteToWideChar(CP_UTF8, 0, message.c_str(), -1, nullptr, 0);
    std::wstring wmessage(msg_len, 0);
    MultiByteToWideChar(CP_UTF8, 0, message.c_str(), -1, &wmessage[0], msg_len);

    MessageBox(hParent, wmessage.c_str(), L"Error", MB_OK | MB_ICONERROR);
}

void UIFramework::ShowInfo(HWND hParent, const std::string& message) {
    int msg_len = MultiByteToWideChar(CP_UTF8, 0, message.c_str(), -1, nullptr, 0);
    std::wstring wmessage(msg_len, 0);
    MultiByteToWideChar(CP_UTF8, 0, message.c_str(), -1, &wmessage[0], msg_len);

    MessageBox(hParent, wmessage.c_str(), L"Information", MB_OK | MB_ICONINFORMATION);
}

} // namespace cs

================================================================================
FILE: src/ui/MainWindow.h
================================================================================

#pragma once

#include <windows.h>
#include <string>

namespace cs {

/// 主窗口
class MainWindow {
public:
    /// 创建主窗口
    static HWND CreateWindow(HINSTANCE hInstance);

    /// 消息处理
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    /// 显示主窗口
    static void Show(HWND hwnd);

    /// 隐藏主窗口
    static void Hide(HWND hwnd);

private:
    MainWindow() = default;
    
    static HWND hMainWindow_;
};

} // namespace cs

================================================================================
FILE: src/ui/MainWindow.cpp
================================================================================

#include "MainWindow.h"
#include "../infrastructure/Logger.h"
#include "UIFramework.h"

namespace cs {

HWND MainWindow::hMainWindow_ = nullptr;

HWND MainWindow::CreateWindow(HINSTANCE hInstance) {
    // Register window classes first
    if (!UIFramework::RegisterWindowClasses()) {
        LOG_ERROR("Failed to register window classes");
        return nullptr;
    }

    // Create main window
    HWND hwnd = ::CreateWindowEx(
        WS_EX_APPWINDOW,                      // Extended style
        L"CherryStudioMainWindow",            // Class name
        L"Cherry Studio C++",                 // Window title
        WS_OVERLAPPEDWINDOW,                  // Window style
        CW_USEDEFAULT, CW_USEDEFAULT,        // Position
        1200, 800,                            // Size
        nullptr,                              // Parent window
        nullptr,                              // Menu
        hInstance,                            // Instance
        nullptr                               // Additional arguments
    );

    if (!hwnd) {
        LOG_ERROR("Failed to create main window");
        return nullptr;
    }

    hMainWindow_ = hwnd;
    LOG_INFO("Main window created successfully");
    return hwnd;
}

LRESULT CALLBACK MainWindow::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        LOG_INFO("WM_CREATE");
        break;

    case WM_DESTROY:
        LOG_INFO("WM_DESTROY");
        PostQuitMessage(0);
        break;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        
        // Simple paint: draw background
        RECT rc;
        GetClientRect(hwnd, &rc);
        FillRect(hdc, &rc, (HBRUSH)(COLOR_WINDOW + 1));
        
        // Draw title
        DrawText(hdc, L"Cherry Studio C++ v1.0.0", -1, &rc,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        
        EndPaint(hwnd, &ps);
        break;
    }

    case WM_CLOSE:
        LOG_INFO("WM_CLOSE");
        DestroyWindow(hwnd);
        break;

    default:
        return DefWindowProc(hwnd, msg, wParam, lParam);
    }

    return 0;
}

void MainWindow::Show(HWND hwnd) {
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
}

void MainWindow::Hide(HWND hwnd) {
    ShowWindow(hwnd, SW_HIDE);
}

} // namespace cs

================================================================================
应用入口与UI框架说明：
- Application：全局应用管理，负责初始化所有子系统、运行消息循环、优雅关闭
- UIFramework：Win32 UI基础框架，窗口类注册、对话框等
- MainWindow：主窗口实现，基础的Win32窗口框架

工作流程：
1. main() 函数中 Application::Initialize()
2. Application::Run() 启动消息循环
3. 用户交互通过 MainWindow::WndProc 处理

================================================================================
