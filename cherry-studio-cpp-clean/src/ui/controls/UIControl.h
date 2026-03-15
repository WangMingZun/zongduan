#pragma once

#include <windows.h>
#include <d2d1_1.h>
#include <string>
#include <memory>

namespace cs {

enum class ControlState {
    Normal,
    Hover,
    Pressed,
    Disabled
};

class UIControl {
public:
    UIControl();
    virtual ~UIControl();
    
    virtual void SetPosition(int x, int y);
    virtual void SetSize(int width, int height);
    virtual void SetBounds(int x, int y, int width, int height);
    
    virtual int GetX() const;
    virtual int GetY() const;
    virtual int GetWidth() const;
    virtual int GetHeight() const;
    
    virtual void SetVisible(bool visible);
    virtual bool IsVisible() const;
    
    virtual void SetEnabled(bool enabled);
    virtual bool IsEnabled() const;
    
    virtual void SetState(ControlState state);
    virtual ControlState GetState() const;
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget);
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam);
    
    virtual std::wstring GetText() const;
    virtual void SetText(const std::wstring& text);
    
protected:
    int x_, y_;
    int width_, height_;
    bool visible_;
    bool enabled_;
    ControlState state_;
    std::wstring text_;
};

} // namespace cs