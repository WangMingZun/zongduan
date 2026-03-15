#pragma once

#include <windows.h>
#include <string>
#include <vector>
#include <memory>

namespace cs {

struct MousePosition {
    int x = 0;
    int y = 0;
};

enum class MouseButton {
    Left,
    Right,
    Middle,
    X1,
    X2
};

enum class KeyModifier {
    None = 0,
    Ctrl = 1,
    Shift = 2,
    Alt = 4,
    Win = 8
};

class InputService {
public:
    static InputService& Instance();

    // Mouse methods
    bool MoveMouse(int x, int y);
    bool MoveMouseRelative(int dx, int dy);
    bool Click(MouseButton button = MouseButton::Left);
    bool DoubleClick(MouseButton button = MouseButton::Left);
    bool MouseDown(MouseButton button = MouseButton::Left);
    bool MouseUp(MouseButton button = MouseButton::Left);
    bool Scroll(int delta, bool isHorizontal = false);
    bool DragMouse(int startX, int startY, int endX, int endY);
    MousePosition GetMousePosition();
    
    // Keyboard methods
    bool PressKey(WORD vkCode);
    bool ReleaseKey(WORD vkCode);
    bool ClickKey(WORD vkCode);
    bool TypeText(const std::wstring& text);
    bool TypeText(const std::string& text);  // Will convert to wide string
    bool KeyCombo(const std::vector<WORD>& keys);
    
    // Modifier key methods
    bool SetModifier(KeyModifier modifier, bool state);
    bool IsModifierPressed(KeyModifier modifier);
    
    // Utility methods
    bool Wait(int milliseconds);
    bool WaitForCondition(std::function<bool()> condition, int timeoutMs = 5000);
    
    ~InputService();

private:
    InputService();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs