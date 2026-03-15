#include "WindowService.h"
#include "infrastructure/Logger.h"
#include <tlhelp32.h>  // For process enumeration
#include <psapi.h>     // For process utilities

#pragma comment(lib, "psapi.lib")

namespace cs {

// Structure to pass data to window enumeration callback
struct WindowSearchData {
    std::wstring searchTitle;
    std::wstring searchClass;
    std::vector<HWND> foundWindows;
    DWORD targetProcessId;
};

class WindowService::Impl {
public:
    // Static callback for window enumeration
    static BOOL CALLBACK EnumWindowsCallback(HWND hwnd, LPARAM lParam) {
        WindowSearchData* data = reinterpret_cast<WindowSearchData*>(lParam);
        
        // Check if window is visible
        if (!IsWindowVisible(hwnd)) {
            return TRUE;  // Continue enumeration
        }
        
        // Get window title
        std::wstring title = GetWindowTitle(hwnd);
        
        // Get window class
        std::wstring className = GetWindowClass(hwnd);
        
        // Check if this window matches our search criteria
        bool titleMatch = data->searchTitle.empty() || 
                         title.find(data->searchTitle) != std::wstring::npos;
        bool classMatch = data->searchClass.empty() || 
                         className.find(data->searchClass) != std::wstring::npos;
        bool processMatch = data->targetProcessId == 0 || 
                           GetWindowProcessId(hwnd) == data->targetProcessId;
        
        if (titleMatch && classMatch && processMatch) {
            data->foundWindows.push_back(hwnd);
        }
        
        return TRUE;  // Continue enumeration
    }
    
    static std::wstring GetWindowTitle(HWND hwnd) {
        int length = GetWindowTextLengthW(hwnd);
        if (length == 0) return L"";
        
        std::wstring title(length + 1, L'\0');
        GetWindowTextW(hwnd, &title[0], length + 1);
        title.resize(length);  // Remove the null terminator added by resize
        
        return title;
    }
    
    static std::wstring GetWindowClass(HWND hwnd) {
        std::wstring className(256, L'\0');
        int length = GetClassNameW(hwnd, &className[0], 256);
        className.resize(length);
        
        return className;
    }
    
    static DWORD GetWindowProcessId(HWND hwnd) {
        DWORD processId = 0;
        GetWindowThreadProcessId(hwnd, &processId);
        return processId;
    }
};

WindowService::WindowService() : pimpl_(std::make_unique<Impl>()) {}

WindowService::~WindowService() {}

WindowService& WindowService::Instance() {
    static WindowService instance;
    return instance;
}

std::vector<HWND> WindowService::FindWindowsByTitle(const std::wstring& title) {
    CS_LOG_INFO("WindowService", "Finding windows by title: %s", 
               std::string(title.begin(), title.end()).c_str());
    
    WindowSearchData data;
    data.searchTitle = title;
    data.searchClass = L"";
    data.targetProcessId = 0;
    
    EnumWindows(Impl::EnumWindowsCallback, reinterpret_cast<LPARAM>(&data));
    
    return data.foundWindows;
}

std::vector<HWND> WindowService::FindWindowsByClass(const std::wstring& className) {
    CS_LOG_INFO("WindowService", "Finding windows by class: %s", 
               std::string(className.begin(), className.end()).c_str());
    
    WindowSearchData data;
    data.searchTitle = L"";
    data.searchClass = className;
    data.targetProcessId = 0;
    
    EnumWindows(Impl::EnumWindowsCallback, reinterpret_cast<LPARAM>(&data));
    
    return data.foundWindows;
}

std::vector<HWND> WindowService::FindWindowsByTitleAndClass(const std::wstring& title, const std::wstring& className) {
    CS_LOG_INFO("WindowService", "Finding windows by title and class: %s, %s", 
               std::string(title.begin(), title.end()).c_str(),
               std::string(className.begin(), className.end()).c_str());
    
    WindowSearchData data;
    data.searchTitle = title;
    data.searchClass = className;
    data.targetProcessId = 0;
    
    EnumWindows(Impl::EnumWindowsCallback, reinterpret_cast<LPARAM>(&data));
    
    return data.foundWindows;
}

HWND WindowService::FindWindowByProcessId(DWORD processId) {
    CS_LOG_INFO("WindowService", "Finding window by process ID: %u", processId);
    
    WindowSearchData data;
    data.searchTitle = L"";
    data.searchClass = L"";
    data.targetProcessId = processId;
    
    EnumWindows(Impl::EnumWindowsCallback, reinterpret_cast<LPARAM>(&data));
    
    if (!data.foundWindows.empty()) {
        return data.foundWindows[0];  // Return the first match
    }
    
    return nullptr;
}

bool WindowService::ActivateWindow(HWND hwnd) {
    CS_LOG_INFO("WindowService", "Activating window: %p", hwnd);
    
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return false;
    }
    
    // Try to restore if minimized
    if (IsIconic(hwnd)) {
        ShowWindow(hwnd, SW_RESTORE);
    }
    
    // Bring to foreground
    BOOL result = SetForegroundWindow(hwnd);
    return result != FALSE;
}

bool WindowService::CloseWindow(HWND hwnd) {
    CS_LOG_INFO("WindowService", "Closing window: %p", hwnd);
    
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return false;
    }
    
    // Send WM_CLOSE message to the window
    BOOL result = PostMessage(hwnd, WM_CLOSE, 0, 0);
    return result != FALSE;
}

bool WindowService::MinimizeWindow(HWND hwnd) {
    CS_LOG_INFO("WindowService", "Minimizing window: %p", hwnd);
    
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return false;
    }
    
    BOOL result = ShowWindow(hwnd, SW_MINIMIZE);
    return result != FALSE;
}

bool WindowService::MaximizeWindow(HWND hwnd) {
    CS_LOG_INFO("WindowService", "Maximizing window: %p", hwnd);
    
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return false;
    }
    
    BOOL result = ShowWindow(hwnd, SW_MAXIMIZE);
    return result != FALSE;
}

bool WindowService::RestoreWindow(HWND hwnd) {
    CS_LOG_INFO("WindowService", "Restoring window: %p", hwnd);
    
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return false;
    }
    
    BOOL result = ShowWindow(hwnd, SW_RESTORE);
    return result != FALSE;
}

bool WindowService::ResizeWindow(HWND hwnd, int width, int height) {
    CS_LOG_INFO("WindowService", "Resizing window: %p to %dx%d", hwnd, width, height);
    
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return false;
    }
    
    BOOL result = SetWindowPos(hwnd, NULL, 0, 0, width, height, 
                              SWP_NOZORDER | SWP_NOMOVE | SWP_NOACTIVATE);
    return result != FALSE;
}

bool WindowService::MoveWindow(HWND hwnd, int x, int y) {
    CS_LOG_INFO("WindowService", "Moving window: %p to %d,%d", hwnd, x, y);
    
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return false;
    }
    
    BOOL result = SetWindowPos(hwnd, NULL, x, y, 0, 0, 
                              SWP_NOZORDER | SWP_NOSIZE | SWP_NOACTIVATE);
    return result != FALSE;
}

bool WindowService::SetWindowTopmost(HWND hwnd, bool topmost) {
    CS_LOG_INFO("WindowService", "Setting window topmost: %p to %s", hwnd, topmost ? "true" : "false");
    
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return false;
    }
    
    HWND insertAfter = topmost ? HWND_TOPMOST : HWND_NOTOPMOST;
    BOOL result = SetWindowPos(hwnd, insertAfter, 0, 0, 0, 0, 
                              SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    return result != FALSE;
}

WindowInfo WindowService::GetWindowInfo(HWND hwnd) {
    WindowInfo info = {0};
    
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return info;
    }
    
    info.hwnd = hwnd;
    info.title = Impl::GetWindowTitle(hwnd);
    info.className = Impl::GetWindowClass(hwnd);
    info.isVisible = IsWindowVisible(hwnd) ? true : false;
    
    RECT rect;
    if (GetWindowRect(hwnd, &rect)) {
        info.x = rect.left;
        info.y = rect.top;
        info.width = rect.right - rect.left;
        info.height = rect.bottom - rect.top;
    }
    
    info.isMinimized = IsIconic(hwnd) ? true : false;
    info.isMaximized = IsZoomed(hwnd) ? true : false;
    
    return info;
}

std::vector<WindowInfo> WindowService::GetVisibleWindows() {
    CS_LOG_INFO("WindowService", "Getting all visible windows");
    
    WindowSearchData data;
    data.searchTitle = L"";
    data.searchClass = L"";
    data.targetProcessId = 0;
    
    EnumWindows(Impl::EnumWindowsCallback, reinterpret_cast<LPARAM>(&data));
    
    std::vector<WindowInfo> windowInfos;
    for (HWND hwnd : data.foundWindows) {
        windowInfos.push_back(GetWindowInfo(hwnd));
    }
    
    return windowInfos;
}

HWND WindowService::GetForegroundWindow() {
    CS_LOG_INFO("WindowService", "Getting foreground window");
    
    HWND hwnd = ::GetForegroundWindow();
    return hwnd;
}

bool WindowService::IsWindowVisible(HWND hwnd) {
    if (!IsWindowValid(hwnd)) {
        return false;
    }
    
    BOOL result = IsWindowVisible(hwnd);
    return result != FALSE;
}

bool WindowService::IsWindowValid(HWND hwnd) {
    if (!hwnd) {
        return false;
    }
    
    BOOL result = IsWindow(hwnd);
    return result != FALSE;
}

bool WindowService::TerminateProcessById(DWORD processId) {
    CS_LOG_INFO("WindowService", "Terminating process by ID: %u", processId);
    
    // Open the process
    HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, processId);
    if (!hProcess) {
        CS_LOG_ERROR("WindowService", "Failed to open process: %u", processId);
        return false;
    }
    
    // Terminate the process
    BOOL result = TerminateProcess(hProcess, 1);
    CloseHandle(hProcess);
    
    return result != FALSE;
}

bool WindowService::TerminateProcessByWindow(HWND hwnd) {
    CS_LOG_INFO("WindowService", "Terminating process by window: %p", hwnd);
    
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return false;
    }
    
    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);
    
    if (processId == 0) {
        CS_LOG_ERROR("WindowService", "Failed to get process ID for window");
        return false;
    }
    
    return TerminateProcessById(processId);
}

DWORD WindowService::GetProcessIdByWindow(HWND hwnd) {
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return 0;
    }
    
    DWORD processId = 0;
    GetWindowThreadProcessId(hwnd, &processId);
    
    return processId;
}

std::wstring WindowService::GetWindowText(HWND hwnd) {
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return L"";
    }
    
    return Impl::GetWindowTitle(hwnd);
}

std::wstring WindowService::GetWindowClass(HWND hwnd) {
    if (!IsWindowValid(hwnd)) {
        CS_LOG_ERROR("WindowService", "Invalid window handle");
        return L"";
    }
    
    return Impl::GetWindowClass(hwnd);
}

} // namespace cs