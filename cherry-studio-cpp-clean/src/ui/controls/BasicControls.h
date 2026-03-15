#pragma once

#include <windows.h>
#include <d2d1_1.h>
#include <string>
#include <memory>

// 完整的UI控件实现 - 白板式设计框架

namespace cs {

// 1. Avatar 控件 - 头像控件（模型/助手头像）
class Avatar : public UIControl {
public:
    Avatar();
    virtual ~Avatar();
    
    void SetImage(const std::wstring& imagePath);
    void SetText(const std::wstring& text);  // 用于文字头像
    void SetSize(int diameter);
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
private:
    std::wstring image_path_;
    std::wstring text_;
    int diameter_;
    ID2D1Bitmap* bitmap_;
    ID2D1SolidColorBrush* brush_;
};

// 2. Tag 控件 - 标签/徽章
class Tag : public UIControl {
public:
    Tag();
    virtual ~Tag();
    
    void SetText(const std::wstring& text);
    void SetColor(D2D1_COLOR_F color);
    void SetBackgroundColor(D2D1_COLOR_F color);
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
private:
    std::wstring text_;
    D2D1_COLOR_F text_color_;
    D2D1_COLOR_F bg_color_;
    ID2D1SolidColorBrush* text_brush_;
    ID2D1SolidColorBrush* bg_brush_;
    ID2D1RoundedRectangleGeometry* geometry_;
};

// 3. Toggle 控件 - 开关按钮
class Toggle : public UIControl {
public:
    using ToggleChangedCallback = std::function<void(bool)>;
    
    Toggle();
    virtual ~Toggle();
    
    void SetChecked(bool checked);
    bool IsChecked() const;
    void SetToggleChangedCallback(ToggleChangedCallback callback);
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
private:
    bool checked_;
    ToggleChangedCallback toggle_callback_;
    ID2D1SolidColorBrush* bg_brush_;
    ID2D1SolidColorBrush* thumb_brush_;
    ID2D1SolidColorBrush* track_brush_;
};

// 4. Slider 控件 - 参数调节滑块
class Slider : public UIControl {
public:
    using ValueChangedCallback = std::function<void(float)>;
    
    Slider();
    virtual ~Slider();
    
    void SetValue(float value);  // 0.0 to 1.0
    float GetValue() const;
    void SetRange(float min, float max);
    void SetValueChangedCallback(ValueChangedCallback callback);
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
private:
    float value_;
    float min_value_, max_value_;
    bool is_dragging_;
    ValueChangedCallback value_callback_;
    ID2D1SolidColorBrush* track_brush_;
    ID2D1SolidColorBrush* thumb_brush_;
};

} // namespace cs