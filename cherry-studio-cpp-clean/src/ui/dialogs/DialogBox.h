#pragma once

#include <windows.h>
#include <string>
#include <functional>

namespace cs {

enum class DialogType {
    Info,
    Warning,
    Error,
    Question,
    Custom
};

class DialogBox {
public:
    using DialogCallback = std::function<void(int result)>; // result: 0=Cancel/No, 1=OK/Yes
    
    static int ShowMessage(const std::wstring& title, const std::wstring& message, DialogType type = DialogType::Info);
    static int ShowQuestion(const std::wstring& title, const std::wstring& message);
    static void ShowAsync(const std::wstring& title, const std::wstring& message, 
                         DialogType type, DialogCallback callback = nullptr);
    
    static HWND CreateModalDialog(const std::wstring& title, const std::wstring& message, 
                                 const std::wstring& btn1 = L"OK", 
                                 const std::wstring& btn2 = L"", 
                                 DialogCallback callback = nullptr);
    
private:
    static LRESULT CALLBACK DialogProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
};

} // namespace cs