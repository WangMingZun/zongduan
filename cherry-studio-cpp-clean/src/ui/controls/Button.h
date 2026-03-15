#pragma once

#include "UIControl.h"
#include <functional>

namespace cs {

class Button : public UIControl {
public:
    using ClickCallback = std::function<void()>;
    
    Button();
    virtual ~Button();
    
    void SetClickCallback(ClickCallback callback);
    void SetBackgroundColor(D2D1_COLOR_F color);
    void SetTextColor(D2D1_COLOR_F color);
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
private:
    ClickCallback click_callback_;
    D2D1_COLOR_F bg_color_;
    D2D1_COLOR_F text_color_;
    ID2D1SolidColorBrush* brush_;
    
    void UpdateColors();
};

} // namespace cs