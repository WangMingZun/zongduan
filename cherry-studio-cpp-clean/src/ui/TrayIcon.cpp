#include "TrayIcon.h"
#include "infrastructure/Logger.h"

namespace cs {

TrayIcon::TrayIcon() : visible_(false) {
    ZeroMemory(&nid_, sizeof(nid_));
}

TrayIcon::~TrayIcon() {
    if (visible_) {
        Shell_NotifyIconW(NIM_DELETE, &nid_);
    }
}

TrayIcon& TrayIcon::Instance() {
    static TrayIcon instance;
    return instance;
}

bool TrayIcon::Initialize(HWND parentWnd, UINT callbackMsg) {
    CS_LOG_INFO("TrayIcon", "Initializing system tray icon");

    nid_.cbSize = sizeof(NOTIFYICONDATAW);
    nid_.hWnd = parentWnd;
    nid_.uID = 1001; // Tray icon ID
    nid_.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP | NIF_SHOWTIP;
    nid_.uCallbackMessage = callbackMsg;
    nid_.hIcon = LoadIconW(nullptr, IDI_APPLICATION); // Default icon for now
    
    wcscpy_s(nid_.szTip, L"Cherry Studio C++");

    // Add the icon to the system tray
    BOOL result = Shell_NotifyIconW(NIM_ADD, &nid_);
    if (!result) {
        CS_LOG_ERROR("TrayIcon", "Failed to add tray icon");
        return false;
    }

    CS_LOG_INFO("TrayIcon", "System tray icon initialized successfully");
    visible_ = true;
    return true;
}

void TrayIcon::Show() {
    if (!visible_) {
        Shell_NotifyIconW(NIM_ADD, &nid_);
        visible_ = true;
        CS_LOG_INFO("TrayIcon", "Tray icon shown");
    }
}

void TrayIcon::Hide() {
    if (visible_) {
        Shell_NotifyIconW(NIM_DELETE, &nid_);
        visible_ = false;
        CS_LOG_INFO("TrayIcon", "Tray icon hidden");
    }
}

void TrayIcon::UpdateTooltip(const std::wstring& tooltip) {
    if (tooltip.length() < 128) { // szTip is limited to 128 characters
        wcscpy_s(nid_.szTip, tooltip.c_str());
        if (visible_) {
            Shell_NotifyIconW(NIM_MODIFY, &nid_);
        }
    }
    CS_LOG_DEBUG("TrayIcon", "Tray tooltip updated");
}

void TrayIcon::SetIcon(HICON hIcon) {
    nid_.hIcon = hIcon;
    if (visible_) {
        Shell_NotifyIconW(NIM_MODIFY, &nid_);
    }
    CS_LOG_DEBUG("TrayIcon", "Tray icon updated");
}

bool TrayIcon::IsVisible() const {
    return visible_;
}

LRESULT CALLBACK TrayIcon::TrayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    // Handle tray icon messages
    if (msg == WM_USER + 1) { // Our callback message
        switch (LOWORD(lParam)) {
            case WM_LBUTTONUP:
                // Left click on tray icon - restore the window
                ShowWindowAsync(hwnd, SW_RESTORE);
                SetForegroundWindow(hwnd);
                return 0;
            case WM_RBUTTONUP:
                // Right click - show context menu
                {
                    POINT pt;
                    GetCursorPos(&pt);
                    HMENU hMenu = CreatePopupMenu();
                    if (hMenu) {
                        AppendMenuW(hMenu, MF_STRING, 1001, L"Open");
                        AppendMenuW(hMenu, MF_STRING, 1002, L"Exit");
                        
                        SetForegroundWindow(hwnd);
                        int cmd = TrackPopupMenu(hMenu, 
                                                 TPM_RIGHTBUTTON | TPM_NONOTIFY | TPM_RETURNCMD,
                                                 pt.x, pt.y, 0, hwnd, nullptr);
                        PostMessageW(hwnd, WM_COMMAND, cmd, 0);
                        
                        DestroyMenu(hMenu);
                    }
                    return 0;
                }
        }
    }
    return 0;
}

} // namespace cs