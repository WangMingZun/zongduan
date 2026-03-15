#include "UIFramework.h"
#include "UIWhiteboard.h"
#include "../infrastructure/Utils.h"
#include <windows.h>
#include <iostream>

namespace cscpp {

MainWindow::MainWindow() = default;
MainWindow::~MainWindow() = default;

std::unique_ptr<MainWindow> MainWindow::s_instance = nullptr;
std::once_flag MainWindow::s_onceFlag;

MainWindow& MainWindow::Instance() {
    std::call_once(s_onceFlag, []() {
        s_instance = std::unique_ptr<MainWindow>(new MainWindow());
    });
    return *s_instance;
}

bool MainWindow::Initialize() {
    if (m_initialized) {
        return true;
    }

    const wchar_t CLASS_NAME[] = L"CherryStudioCppMainWindow";
    
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    
    RegisterClassW(&wc);
    
    m_hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Cherry Studio C++",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1200, 800,
        nullptr,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );
    
    if (!m_hwnd) {
        std::wcout << L"Failed to create main window" << std::endl;
        return false;
    }
    
    // Initialize the UI whiteboard
    auto& whiteboard = cs::UIWhiteboard::Instance();
    if (!whiteboard.Initialize()) {
        std::wcout << L"Failed to initialize UI whiteboard" << std::endl;
        return false;
    }
    
    m_initialized = true;
    return true;
}

void MainWindow::Show() {
    if (m_hwnd) {
        ShowWindow(m_hwnd, SW_SHOW);
        UpdateWindow(m_hwnd);
    }
}

void MainWindow::Hide() {
    if (m_hwnd) {
        ShowWindow(m_hwnd, SW_HIDE);
    }
}

void MainWindow::Close() {
    if (m_hwnd) {
        DestroyWindow(m_hwnd);
        m_hwnd = nullptr;
        m_initialized = false;
    }
}

HWND MainWindow::GetHwnd() const {
    return m_hwnd;
}

LRESULT CALLBACK MainWindow::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
            
        case WM_PAINT:
        {
            // Render the UI whiteboard
            auto& whiteboard = cs::UIWhiteboard::Instance();
            whiteboard.Render();
            ValidateRect(hwnd, nullptr);
            return 0;
        }
        
        case WM_COMMAND:
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_MOUSEMOVE:
        case WM_MOUSEWHEEL:
        case WM_CHAR:
        case WM_KEYDOWN:
        case WM_KEYUP:
        {
            // Handle UI messages
            auto& whiteboard = cs::UIWhiteboard::Instance();
            if (whiteboard.HandleMessage(msg, wParam, lParam)) {
                return 0;
            }
            break;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

} // namespace cscpp