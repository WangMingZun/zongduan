#include "UIControl.h"

namespace cs {

UIControl::UIControl() 
    : x_(0), y_(0), width_(100), height_(30), 
      visible_(true), enabled_(true), state_(ControlState::Normal) {
}

UIControl::~UIControl() {
}

void UIControl::SetPosition(int x, int y) {
    x_ = x;
    y_ = y;
}

void UIControl::SetSize(int width, int height) {
    width_ = width;
    height_ = height;
}

void UIControl::SetBounds(int x, int y, int width, int height) {
    x_ = x;
    y_ = y;
    width_ = width;
    height_ = height;
}

int UIControl::GetX() const {
    return x_;
}

int UIControl::GetY() const {
    return y_;
}

int UIControl::GetWidth() const {
    return width_;
}

int UIControl::GetHeight() const {
    return height_;
}

void UIControl::SetVisible(bool visible) {
    visible_ = visible;
}

bool UIControl::IsVisible() const {
    return visible_;
}

void UIControl::SetEnabled(bool enabled) {
    enabled_ = enabled;
    if (!enabled) {
        state_ = ControlState::Disabled;
    }
}

bool UIControl::IsEnabled() const {
    return enabled_;
}

void UIControl::SetState(ControlState state) {
    if (enabled_) {
        state_ = state;
    }
}

ControlState UIControl::GetState() const {
    return state_;
}

void UIControl::Render(ID2D1HwndRenderTarget* renderTarget) {
    // Base implementation - derived classes should override
}

bool UIControl::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    // Base implementation - derived classes should override
    return false;
}

std::wstring UIControl::GetText() const {
    return text_;
}

void UIControl::SetText(const std::wstring& text) {
    text_ = text;
}

} // namespace cs