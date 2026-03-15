#pragma once

#include <windows.h>
#include <string>

namespace cs {

class TrayIcon {
public:
    static TrayIcon& Instance();
    
    bool Initialize(HWND parentWnd, UINT callbackMsg);
    void Show();
    void Hide();
    void UpdateTooltip(const std::wstring& tooltip);
    void SetIcon(HICON hIcon);
    
    bool IsVisible() const;
    
    ~TrayIcon();

private:
    TrayIcon();
    NOTIFYICONDATAW nid_;
    bool visible_;
    
    static LRESULT CALLBACK TrayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
};

} // namespace cs