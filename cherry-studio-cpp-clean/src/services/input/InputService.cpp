#include "InputService.h"
#include "infrastructure/Logger.h"
#include <thread>
#include <chrono>
#include <codecvt>
#include <locale>

namespace cs {

class InputService::Impl {
public:
    // Helper to convert MouseButton enum to Win32 mouse event flags
    DWORD GetMouseDownFlag(MouseButton button) {
        switch (button) {
            case MouseButton::Left:   return MOUSEEVENTF_LEFTDOWN;
            case MouseButton::Right:  return MOUSEEVENTF_RIGHTDOWN;
            case MouseButton::Middle: return MOUSEEVENTF_MIDDLEDOWN;
            case MouseButton::X1:     return MOUSEEVENTF_XDOWN;
            case MouseButton::X2:     return MOUSEEVENTF_XDOWN;
            default:                  return MOUSEEVENTF_LEFTDOWN;
        }
    }
    
    DWORD GetMouseUpFlag(MouseButton button) {
        switch (button) {
            case MouseButton::Left:   return MOUSEEVENTF_LEFTUP;
            case MouseButton::Right:  return MOUSEEVENTF_RIGHTUP;
            case MouseButton::Middle: return MOUSEEVENTF_MIDDLEUP;
            case MouseButton::X1:     return MOUSEEVENTF_XUP;
            case MouseButton::X2:     return MOUSEEVENTF_XUP;
            default:                  return MOUSEEVENTF_LEFTUP;
        }
    }
    
    DWORD GetMouseButtonData(MouseButton button) {
        switch (button) {
            case MouseButton::X1:     return XBUTTON1;
            case MouseButton::X2:     return XBUTTON2;
            default:                  return 0;
        }
    }
    
    // Helper to convert KeyModifier enum to virtual key code
    WORD GetVkCodeForKey(KeyModifier modifier) {
        switch (modifier) {
            case KeyModifier::Ctrl:  return VK_CONTROL;
            case KeyModifier::Shift: return VK_SHIFT;
            case KeyModifier::Alt:   return VK_MENU;
            case KeyModifier::Win:   return VK_LWIN;
            default:                 return 0;
        }
    }
};

InputService::InputService() : pimpl_(std::make_unique<Impl>()) {}

InputService::~InputService() {}

InputService& InputService::Instance() {
    static InputService instance;
    return instance;
}

bool InputService::MoveMouse(int x, int y) {
    CS_LOG_INFO("InputService", "Moving mouse to: %d, %d", x, y);
    
    // Use SendInput to move the mouse
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dx = x;
    input.mi.dy = y;
    input.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
    input.mi.time = 0;
    input.mi.dwExtraInfo = 0;
    
    UINT result = SendInput(1, &input, sizeof(INPUT));
    return result == 1;
}

bool InputService::MoveMouseRelative(int dx, int dy) {
    CS_LOG_INFO("InputService", "Moving mouse relative: %d, %d", dx, dy);
    
    // Use SendInput to move the mouse relative to current position
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dx = dx;
    input.mi.dy = dy;
    input.mi.dwFlags = MOUSEEVENTF_MOVE;
    input.mi.time = 0;
    input.mi.dwExtraInfo = 0;
    
    UINT result = SendInput(1, &input, sizeof(INPUT));
    return result == 1;
}

bool InputService::Click(MouseButton button) {
    CS_LOG_INFO("InputService", "Clicking mouse button");
    
    // Get the appropriate flags
    DWORD downFlag = pimpl_->GetMouseDownFlag(button);
    DWORD upFlag = pimpl_->GetMouseUpFlag(button);
    DWORD data = (button == MouseButton::X1 || button == MouseButton::X2) ? 
                 pimpl_->GetMouseButtonData(button) : 0;
    
    // Mouse down
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dx = 0;
    input.mi.dy = 0;
    input.mi.dwFlags = downFlag;
    input.mi.mouseData = data;
    input.mi.time = 0;
    input.mi.dwExtraInfo = 0;
    
    if (SendInput(1, &input, sizeof(INPUT)) != 1) {
        return false;
    }
    
    // Small delay between down and up
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    
    // Mouse up
    input.mi.dwFlags = upFlag;
    input.mi.mouseData = data;
    
    UINT result = SendInput(1, &input, sizeof(INPUT));
    return result == 1;
}

bool InputService::DoubleClick(MouseButton button) {
    CS_LOG_INFO("InputService", "Double clicking mouse button");
    
    bool firstClick = Click(button);
    if (!firstClick) return false;
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    bool secondClick = Click(button);
    return secondClick;
}

bool InputService::MouseDown(MouseButton button) {
    CS_LOG_INFO("InputService", "Mouse button down");
    
    DWORD flag = pimpl_->GetMouseDownFlag(button);
    DWORD data = (button == MouseButton::X1 || button == MouseButton::X2) ? 
                 pimpl_->GetMouseButtonData(button) : 0;
    
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dx = 0;
    input.mi.dy = 0;
    input.mi.dwFlags = flag;
    input.mi.mouseData = data;
    input.mi.time = 0;
    input.mi.dwExtraInfo = 0;
    
    UINT result = SendInput(1, &input, sizeof(INPUT));
    return result == 1;
}

bool InputService::MouseUp(MouseButton button) {
    CS_LOG_INFO("InputService", "Mouse button up");
    
    DWORD flag = pimpl_->GetMouseUpFlag(button);
    DWORD data = (button == MouseButton::X1 || button == MouseButton::X2) ? 
                 pimpl_->GetMouseButtonData(button) : 0;
    
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dx = 0;
    input.mi.dy = 0;
    input.mi.dwFlags = flag;
    input.mi.mouseData = data;
    input.mi.time = 0;
    input.mi.dwExtraInfo = 0;
    
    UINT result = SendInput(1, &input, sizeof(INPUT));
    return result == 1;
}

bool InputService::Scroll(int delta, bool isHorizontal) {
    CS_LOG_INFO("InputService", "Scrolling: %d, horizontal: %s", delta, isHorizontal ? "true" : "false");
    
    INPUT input = {0};
    input.type = INPUT_MOUSE;
    input.mi.dx = 0;
    input.mi.dy = 0;
    input.mi.dwFlags = isHorizontal ? MOUSEEVENTF_HWHEEL : MOUSEEVENTF_WHEEL;
    input.mi.mouseData = delta;
    input.mi.time = 0;
    input.mi.dwExtraInfo = 0;
    
    UINT result = SendInput(1, &input, sizeof(INPUT));
    return result == 1;
}

bool InputService::DragMouse(int startX, int startY, int endX, int endY) {
    CS_LOG_INFO("InputService", "Dragging mouse from (%d, %d) to (%d, %d)", startX, startY, endX, endY);
    
    // Move to start position
    if (!MoveMouse(startX, startY)) {
        return false;
    }
    
    // Press and hold left mouse button
    if (!MouseDown(MouseButton::Left)) {
        return false;
    }
    
    // Small delay
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    
    // Move to end position (while holding mouse button)
    if (!MoveMouse(endX, endY)) {
        MouseUp(MouseButton::Left);
        return false;
    }
    
    // Release mouse button
    bool result = MouseUp(MouseButton::Left);
    return result;
}

MousePosition InputService::GetMousePosition() {
    POINT pt;
    if (GetCursorPos(&pt)) {
        return {pt.x, pt.y};
    }
    return {0, 0};  // Return default if failed
}

bool InputService::PressKey(WORD vkCode) {
    CS_LOG_INFO("InputService", "Pressing key: %d", vkCode);
    
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vkCode;
    input.ki.wScan = 0;
    input.ki.dwFlags = 0;  // Key down
    input.ki.time = 0;
    input.ki.dwExtraInfo = 0;
    
    UINT result = SendInput(1, &input, sizeof(INPUT));
    return result == 1;
}

bool InputService::ReleaseKey(WORD vkCode) {
    CS_LOG_INFO("InputService", "Releasing key: %d", vkCode);
    
    INPUT input = {0};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = vkCode;
    input.ki.wScan = 0;
    input.ki.dwFlags = KEYEVENTF_KEYUP;
    input.ki.time = 0;
    input.ki.dwExtraInfo = 0;
    
    UINT result = SendInput(1, &input, sizeof(INPUT));
    return result == 1;
}

bool InputService::ClickKey(WORD vkCode) {
    CS_LOG_INFO("InputService", "Clicking key: %d", vkCode);
    
    bool press = PressKey(vkCode);
    if (!press) return false;
    
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    
    bool release = ReleaseKey(vkCode);
    return release;
}

bool InputService::TypeText(const std::wstring& text) {
    CS_LOG_INFO("InputService", "Typing text (wide): length %zu", text.length());
    
    for (wchar_t ch : text) {
        // Convert character to virtual key code if possible
        // For simplicity, we'll use Unicode input
        INPUT input = {0};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = 0;
        input.ki.wScan = ch;
        input.ki.dwFlags = KEYEVENTF_UNICODE;
        input.ki.time = 0;
        input.ki.dwExtraInfo = 0;
        
        // Key down
        if (SendInput(1, &input, sizeof(INPUT)) != 1) {
            return false;
        }
        
        // Key up
        input.ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
        if (SendInput(1, &input, sizeof(INPUT)) != 1) {
            return false;
        }
        
        // Small delay between characters
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    return true;
}

bool InputService::TypeText(const std::string& text) {
    CS_LOG_INFO("InputService", "Typing text (narrow): length %zu", text.length());
    
    // Convert std::string to std::wstring
    std::wstring wideText;
    try {
        std::wstring_convert<std::codecvt_utf8<wchar_t>> converter;
        wideText = converter.from_bytes(text);
    } catch (const std::exception&) {
        CS_LOG_ERROR("InputService", "Failed to convert string to wide string");
        return false;
    }
    
    return TypeText(wideText);
}

bool InputService::KeyCombo(const std::vector<WORD>& keys) {
    CS_LOG_INFO("InputService", "Executing key combo with %zu keys", keys.size());
    
    // Press all keys
    std::vector<INPUT> inputs;
    inputs.reserve(keys.size());
    
    for (WORD vkCode : keys) {
        INPUT input = {0};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = vkCode;
        input.ki.wScan = 0;
        input.ki.dwFlags = 0;  // Key down
        input.ki.time = 0;
        input.ki.dwExtraInfo = 0;
        
        inputs.push_back(input);
    }
    
    if (SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT)) != inputs.size()) {
        return false;
    }
    
    // Small delay
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    
    // Release all keys in reverse order
    for (int i = static_cast<int>(keys.size()) - 1; i >= 0; --i) {
        inputs[i].ki.dwFlags = KEYEVENTF_KEYUP;
    }
    
    UINT result = SendInput(static_cast<UINT>(inputs.size()), inputs.data(), sizeof(INPUT));
    return result == inputs.size();
}

bool InputService::SetModifier(KeyModifier modifier, bool state) {
    CS_LOG_INFO("InputService", "Setting modifier key: %d, state: %s", 
               static_cast<int>(modifier), state ? "true" : "false");
    
    WORD vkCode = pimpl_->GetVkCodeForKey(modifier);
    if (vkCode == 0) return false;
    
    if (state) {
        return PressKey(vkCode);
    } else {
        return ReleaseKey(vkCode);
    }
}

bool InputService::IsModifierPressed(KeyModifier modifier) {
    CS_LOG_INFO("InputService", "Checking if modifier key is pressed: %d", static_cast<int>(modifier));
    
    WORD vkCode = pimpl_->GetVkCodeForKey(modifier);
    if (vkCode == 0) return false;
    
    SHORT state = GetAsyncKeyState(vkCode);
    return (state & 0x8000) != 0;  // Check if high-order bit is set (key is down)
}

bool InputService::Wait(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
    return true;
}

bool InputService::WaitForCondition(std::function<bool()> condition, int timeoutMs) {
    CS_LOG_INFO("InputService", "Waiting for condition with timeout: %d ms", timeoutMs);
    
    auto start = std::chrono::high_resolution_clock::now();
    auto timeout = std::chrono::milliseconds(timeoutMs);
    
    while (true) {
        if (condition()) {
            return true;
        }
        
        auto now = std::chrono::high_resolution_clock::now();
        if (now - start >= timeout) {
            CS_LOG_WARN("InputService", "WaitForCondition timed out");
            return false;
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

} // namespace cs