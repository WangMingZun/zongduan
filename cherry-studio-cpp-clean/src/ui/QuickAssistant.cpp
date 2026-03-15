#include "QuickAssistant.h"
#include "infrastructure/Logger.h"
#include <vector>

namespace cs {

HHOOK QuickAssistant::keyboard_hook_ = nullptr;
HWND QuickAssistant::main_hwnd_ = nullptr;

QuickAssistant::QuickAssistant() : hwnd_(nullptr), visible_(false), global_hook_active_(false) {}

QuickAssistant::~QuickAssistant() {
    if (global_hook_active_) {
        UnhookWindowsHookEx(keyboard_hook_);
        global_hook_active_ = false;
    }
    
    if (hwnd_) {
        DestroyWindow(hwnd_);
    }
}

QuickAssistant& QuickAssistant::Instance() {
    static QuickAssistant instance;
    return instance;
}

bool QuickAssistant::Initialize() {
    CS_LOG_INFO("QuickAssistant", "Initializing quick assistant");

    // Register window class
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = QuickAssistant::WndProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"CherryStudioQuickAssistant";

    ATOM classAtom = RegisterClassExW(&wc);
    if (!classAtom) {
        CS_LOG_ERROR("QuickAssistant", "Failed to register quick assistant window class");
        return false;
    }

    // Create window
    hwnd_ = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        L"CherryStudioQuickAssistant",
        L"Quick Assistant",
        WS_POPUP | WS_THICKFRAME,
        CW_USEDEFAULT, CW_USEDEFAULT,
        400, 300,
        nullptr, nullptr, GetModuleHandleW(nullptr), nullptr
    );

    if (!hwnd_) {
        CS_LOG_ERROR("QuickAssistant", "Failed to create quick assistant window");
        return false;
    }

    // Set window handle user data
    SetWindowLongPtrW(hwnd_, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));

    CS_LOG_INFO("QuickAssistant", "Quick assistant initialized successfully");
    return true;
}

void QuickAssistant::Show() {
    if (hwnd_ && !visible_) {
        ShowWindowAsync(hwnd_, SW_SHOW);
        UpdateWindow(hwnd_);
        visible_ = true;
        
        // Get selected text from clipboard
        if (OpenClipboard(hwnd_)) {
            HANDLE hData = GetClipboardData(CF_UNICODETEXT);
            if (hData) {
                wchar_t* pText = static_cast<wchar_t*>(GlobalLock(hData));
                if (pText) {
                    // TODO: Process the selected text
                    GlobalUnlock(hData);
                }
            }
            CloseClipboard();
        }
        
        CS_LOG_INFO("QuickAssistant", "Quick assistant shown");
    }
}

void QuickAssistant::Hide() {
    if (hwnd_ && visible_) {
        ShowWindowAsync(hwnd_, SW_HIDE);
        visible_ = false;
        CS_LOG_INFO("QuickAssistant", "Quick assistant hidden");
    }
}

void QuickAssistant::Toggle() {
    if (visible_) {
        Hide();
    } else {
        Show();
    }
}

bool QuickAssistant::IsVisible() const {
    return visible_;
}

HWND QuickAssistant::GetWindowHandle() const {
    return hwnd_;
}

void QuickAssistant::SetGlobalHotkey(UINT fsModifiers, UINT vk) {
    // Set up global keyboard hook for the hotkey
    if (global_hook_active_) {
        UnhookWindowsHookEx(keyboard_hook_);
    }
    
    keyboard_hook_ = SetWindowsHookExW(
        WH_KEYBOARD_LL,
        QuickAssistant::KeyboardHookProc,
        GetModuleHandleW(nullptr),
        0
    );
    
    if (keyboard_hook_) {
        global_hook_active_ = true;
        CS_LOG_INFO("QuickAssistant", "Global hotkey hook installed");
    } else {
        CS_LOG_ERROR("QuickAssistant", "Failed to install global hotkey hook");
    }
}

LRESULT CALLBACK QuickAssistant::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    QuickAssistant* pQA = reinterpret_cast<QuickAssistant*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    
    switch (msg) {
        case WM_CREATE:
            // Initialize UI components here
            break;
            
        case WM_PAINT:
            {
                PAINTSTRUCT ps;
                HDC hdc = BeginPaint(hwnd, &ps);
                
                // Simple UI rendering
                RECT rect;
                GetClientRect(hwnd, &rect);
                
                // Fill background
                HBRUSH hBrush = CreateSolidBrush(RGB(240, 240, 240));
                FillRect(hdc, &rect, hBrush);
                DeleteObject(hBrush);
                
                // Draw placeholder text
                SetBkMode(hdc, TRANSPARENT);
                DrawTextW(hdc, L"Quick Assistant - Select text and press hotkey to activate", -1, &rect, 
                         DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                
                EndPaint(hwnd, &ps);
            }
            return 0;
            
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                pQA->Hide();
                return 0;
            }
            break;
            
        case WM_KILLFOCUS:
            // Hide when focus is lost
            pQA->Hide();
            return 0;
    }
    
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK QuickAssistant::KeyboardHookProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode >= 0) {
        if (wParam == WM_KEYDOWN) {
            KBDLLHOOKSTRUCT* pKbd = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
            
            // Check for Ctrl+E (default hotkey for quick assistant)
            if (pKbd->vkCode == 'E' && (GetAsyncKeyState(VK_CONTROL) & 0x8000)) {
                // Toggle quick assistant
                QuickAssistant::Instance().Toggle();
                return 1; // Block the key
            }
        }
    }
    
    return CallNextHookEx(keyboard_hook_, nCode, wParam, lParam);
}

} // namespace cs