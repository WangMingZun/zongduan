#pragma once

#include <windows.h>
#include <string>

namespace cs {

enum class QuickAction {
    Ask,
    Translate,
    Summarize,
    Explain
};

class QuickAssistant {
public:
    static QuickAssistant& Instance();
    
    bool Initialize();
    void Show();
    void Hide();
    void Toggle();
    
    bool IsVisible() const;
    HWND GetWindowHandle() const;
    
    void SetGlobalHotkey(UINT fsModifiers, UINT vk);
    
    ~QuickAssistant();

private:
    QuickAssistant();
    HWND hwnd_;
    bool visible_;
    bool global_hook_active_;
    
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    static HHOOK keyboard_hook_;
    static HWND main_hwnd_;
    
    static LRESULT CALLBACK KeyboardHookProc(int nCode, WPARAM wParam, LPARAM lParam);
};

} // namespace cs