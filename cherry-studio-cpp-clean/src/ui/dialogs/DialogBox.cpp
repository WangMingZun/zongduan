#include "DialogBox.h"
#include "../Theme.h"
#include "infrastructure/Logger.h"
#include <thread>

namespace cs {

int DialogBox::ShowMessage(const std::wstring& title, const std::wstring& message, DialogType type) {
    MessageBoxW(nullptr, message.c_str(), title.c_str(), MB_OK | MB_SETFOREGROUND);
    return 1; // OK was pressed
}

int DialogBox::ShowQuestion(const std::wstring& title, const std::wstring& message) {
    int result = MessageBoxW(nullptr, message.c_str(), title.c_str(), MB_YESNO | MB_SETFOREGROUND);
    return (result == IDYES) ? 1 : 0;
}

void DialogBox::ShowAsync(const std::wstring& title, const std::wstring& message, 
                         DialogType type, DialogCallback callback) {
    // Run the dialog in a separate thread to avoid blocking the UI
    std::thread([title, message, type, callback]() {
        int result = ShowMessage(title, message, type);
        if (callback) {
            callback(result);
        }
    }).detach();
}

HWND DialogBox::CreateModalDialog(const std::wstring& title, const std::wstring& message, 
                                 const std::wstring& btn1, 
                                 const std::wstring& btn2, 
                                 DialogCallback callback) {
    // This is a simplified implementation using Windows MessageBox
    // A full implementation would create a custom dialog window
    
    UINT type = MB_OK;
    if (!btn2.empty()) {
        type = MB_YESNO; // For now, assuming btn2 is "Yes/No" style
    }
    
    int result = MessageBoxW(nullptr, message.c_str(), title.c_str(), type | MB_SETFOREGROUND);
    
    int callbackResult = (result == IDYES || result == IDOK) ? 1 : 0;
    if (callback) {
        callback(callbackResult);
    }
    
    return nullptr; // Since we're using MessageBox, there's no HWND to return
}

LRESULT CALLBACK DialogBox::DialogProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            // Initialize the dialog
            break;
        case WM_COMMAND:
            // Handle button clicks
            if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL) {
                EndDialog(hwnd, LOWORD(wParam));
                return TRUE;
            }
            break;
        case WM_CLOSE:
            EndDialog(hwnd, IDCANCEL);
            return TRUE;
    }
    
    return FALSE;
}

} // namespace cs