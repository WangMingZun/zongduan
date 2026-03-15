#pragma once

#include <windows.h>
#include <string>
#include <vector>
#include <memory>
#include <functional>

namespace cs {

struct WindowInfo {
    HWND hwnd;
    std::wstring title;
    std::wstring className;
    bool isVisible;
    int x, y, width, height;
    bool isMinimized;
    bool isMaximized;
};

class WindowService {
public:
    static WindowService& Instance();

    // Window search methods
    std::vector<HWND> FindWindowsByTitle(const std::wstring& title);
    std::vector<HWND> FindWindowsByClass(const std::wstring& className);
    std::vector<HWND> FindWindowsByTitleAndClass(const std::wstring& title, const std::wstring& className);
    HWND FindWindowByProcessId(DWORD processId);
    
    // Window operation methods
    bool ActivateWindow(HWND hwnd);
    bool CloseWindow(HWND hwnd);
    bool MinimizeWindow(HWND hwnd);
    bool MaximizeWindow(HWND hwnd);
    bool RestoreWindow(HWND hwnd);
    bool ResizeWindow(HWND hwnd, int width, int height);
    bool MoveWindow(HWND hwnd, int x, int y);
    bool SetWindowTopmost(HWND hwnd, bool topmost = true);
    
    // Window information methods
    WindowInfo GetWindowInfo(HWND hwnd);
    std::vector<WindowInfo> GetVisibleWindows();
    HWND GetForegroundWindow();
    bool IsWindowVisible(HWND hwnd);
    bool IsWindowValid(HWND hwnd);
    
    // Process methods
    bool TerminateProcessById(DWORD processId);
    bool TerminateProcessByWindow(HWND hwnd);
    DWORD GetProcessIdByWindow(HWND hwnd);
    
    // Utility methods
    std::wstring GetWindowText(HWND hwnd);
    std::wstring GetWindowClass(HWND hwnd);
    
    ~WindowService();

private:
    WindowService();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs