#include "BasicControls.h"
#include <d2d1_1helper.h>

namespace cs {

// Avatar implementation
Avatar::Avatar() : diameter_(32), bitmap_(nullptr) {
    text_brush_ = nullptr;
    bg_brush_ = nullptr;
}

Avatar::~Avatar() {
    if (bitmap_) bitmap_->Release();
    if (text_brush_) text_brush_->Release();
    if (bg_brush_) bg_brush_->Release();
}

void Avatar::SetImage(const std::wstring& imagePath) {
    image_path_ = imagePath;
    // In a real implementation, load the image here
}

void Avatar::SetText(const std::wstring& text) {
    text_ = text;
}

void Avatar::SetSize(int diameter) {
    diameter_ = diameter;
    width_ = diameter;
    height_ = diameter;
}

void Avatar::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!renderTarget) return;
    
    D2D1_POINT_2F center = D2D1::Point2F(x_ + width_/2.0f, y_ + height_/2.0f);
    float radius = diameter_/2.0f;
    
    // Create brush if needed
    if (!bg_brush_) {
        renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::SteelBlue), &bg_brush_);
    }
    
    // Draw circular background
    D2D1_ELLIPSE ellipse = D2D1::Ellipse(center, radius, radius);
    renderTarget->FillEllipse(ellipse, bg_brush_);
    
    // If image is set, draw it; otherwise draw text
    if (!image_path_.empty() && bitmap_) {
        D2D1_RECT_F destRect = D2D1::RectF(x_, y_, x_ + width_, y_ + height_);
        renderTarget->DrawBitmap(bitmap_, destRect);
    } else if (!text_.empty()) {
        // Draw text in the center
        if (!text_brush_) {
            renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::White), &text_brush_);
        }
        
        IDWriteTextFormat* textFormat;
        // In a real implementation, get the text format from the renderer
        // For now, we'll skip text rendering since we don't have access to text format
    }
}

bool Avatar::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    return UIControl::HandleMessage(msg, wParam, lParam);
}

// Tag implementation
Tag::Tag() : text_brush_(nullptr), bg_brush_(nullptr), geometry_(nullptr) {
    text_color_ = D2D1::ColorF(D2D1::ColorF::White);
    bg_color_ = D2D1::ColorF(D2D1::ColorF::Blue);
}

Tag::~Tag() {
    if (text_brush_) text_brush_->Release();
    if (bg_brush_) bg_brush_->Release();
    if (geometry_) geometry_->Release();
}

void Tag::SetText(const std::wstring& text) {
    text_ = text;
}

void Tag::SetColor(D2D1_COLOR_F color) {
    text_color_ = color;
}

void Tag::SetBackgroundColor(D2D1_COLOR_F color) {
    bg_color_ = color;
}

void Tag::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!renderTarget) return;
    
    // Create brushes if needed
    if (!bg_brush_) {
        renderTarget->CreateSolidColorBrush(bg_color_, &bg_brush_);
    } else {
        bg_brush_->SetColor(bg_color_);
    }
    
    if (!text_brush_) {
        renderTarget->CreateSolidColorBrush(text_color_, &text_brush_);
    } else {
        text_brush_->SetColor(text_color_);
    }
    
    // Draw rounded rectangle
    D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
        D2D1::RectF(x_, y_, x_ + width_, y_ + height_),
        4.0f,  // corner radius
        4.0f
    );
    
    renderTarget->FillRoundedRectangle(roundedRect, bg_brush_);
    
    // Draw text in the center
    // In a real implementation, we would use text format to draw text
}

bool Tag::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    return UIControl::HandleMessage(msg, wParam, lParam);
}

// Toggle implementation
Toggle::Toggle() : checked_(false), toggle_callback_(nullptr), 
                   bg_brush_(nullptr), thumb_brush_(nullptr), track_brush_(nullptr) {
}

Toggle::~Toggle() {
    if (bg_brush_) bg_brush_->Release();
    if (thumb_brush_) thumb_brush_->Release();
    if (track_brush_) track_brush_->Release();
}

void Toggle::SetChecked(bool checked) {
    if (checked_ != checked) {
        checked_ = checked;
        if (toggle_callback_) {
            toggle_callback_(checked);
        }
    }
}

bool Toggle::IsChecked() const {
    return checked_;
}

void Toggle::SetToggleChangedCallback(ToggleChangedCallback callback) {
    toggle_callback_ = callback;
}

void Toggle::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!renderTarget) return;
    
    float centerY = y_ + height_/2.0f;
    float trackHeight = 20.0f;
    float trackWidth = 40.0f;
    float thumbRadius = 8.0f;
    
    float trackX = x_ + (width_ - trackWidth)/2.0f;
    float trackY = centerY - trackHeight/2.0f;
    
    // Create brushes if needed
    if (!track_brush_) {
        renderTarget->CreateSolidColorBrush(
            checked_ ? D2D1::ColorF(D2D1::ColorF::Green) : D2D1::ColorF(D2D1::ColorF::LightGray),
            &track_brush_
        );
    } else {
        track_brush_->SetColor(
            checked_ ? D2D1::ColorF(D2D1::ColorF::Green) : D2D1::ColorF(D2D1::ColorF::LightGray)
        );
    }
    
    if (!thumb_brush_) {
        renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::White), &thumb_brush_);
    }
    
    // Draw track
    D2D1_ROUNDED_RECT trackRect = D2D1::RoundedRect(
        D2D1::RectF(trackX, trackY, trackX + trackWidth, trackY + trackHeight),
        trackHeight/2.0f, trackHeight/2.0f
    );
    renderTarget->FillRoundedRectangle(trackRect, track_brush_);
    
    // Draw thumb
    float thumbX = trackX + (checked_ ? (trackWidth - thumbRadius*2) : 0) + thumbRadius;
    D2D1_ELLIPSE thumbEllipse = D2D1::Ellipse(
        D2D1::Point2F(thumbX, centerY),
        thumbRadius, thumbRadius
    );
    renderTarget->FillEllipse(thumbEllipse, thumb_brush_);
}

bool Toggle::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_LBUTTONDOWN) {
        int mouseX = LOWORD(lParam);
        int mouseY = HIWORD(lParam);
        
        if (mouseX >= x_ && mouseX < x_ + width_ && 
            mouseY >= y_ && mouseY < y_ + height_) {
            SetChecked(!checked_);
            return true;
        }
    }
    return UIControl::HandleMessage(msg, wParam, lParam);
}

// Slider implementation
Slider::Slider() : value_(0.5f), min_value_(0.0f), max_value_(1.0f), 
                   is_dragging_(false), value_callback_(nullptr),
                   track_brush_(nullptr), thumb_brush_(nullptr) {
}

Slider::~Slider() {
    if (track_brush_) track_brush_->Release();
    if (thumb_brush_) thumb_brush_->Release();
}

void Slider::SetValue(float value) {
    value = std::max(min_value_, std::min(max_value_, value));
    if (value_ != value) {
        value_ = value;
        if (value_callback_) {
            value_callback_(value_);
        }
    }
}

float Slider::GetValue() const {
    return value_;
}

void Slider::SetRange(float min, float max) {
    min_value_ = min;
    max_value_ = max;
    SetValue(value_); // Reclamp current value
}

void Slider::SetValueChangedCallback(ValueChangedCallback callback) {
    value_callback_ = callback;
}

void Slider::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!renderTarget) return;
    
    float centerY = y_ + height_/2.0f;
    float trackHeight = 4.0f;
    float thumbRadius = 10.0f;
    
    float trackX = x_ + thumbRadius;
    float trackY = centerY - trackHeight/2.0f;
    float trackWidth = width_ - 2*thumbRadius;
    
    // Create brushes if needed
    if (!track_brush_) {
        renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::LightGray), &track_brush_);
    }
    
    if (!thumb_brush_) {
        renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Blue), &thumb_brush_);
    }
    
    // Draw track
    D2D1_RECT_F trackRect = D2D1::RectF(trackX, trackY, trackX + trackWidth, trackY + trackHeight);
    renderTarget->FillRectangle(trackRect, track_brush_);
    
    // Draw filled portion of track
    float filledWidth = trackWidth * ((value_ - min_value_) / (max_value_ - min_value_));
    D2D1_RECT_F filledRect = D2D1::RectF(trackX, trackY, trackX + filledWidth, trackY + trackHeight);
    renderTarget->FillRectangle(filledRect, thumb_brush_);
    
    // Draw thumb
    float thumbX = trackX + filledWidth;
    D2D1_ELLIPSE thumbEllipse = D2D1::Ellipse(
        D2D1::Point2F(thumbX, centerY),
        thumbRadius, thumbRadius
    );
    renderTarget->FillEllipse(thumbEllipse, thumb_brush_);
}

bool Slider::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    int mouseX = LOWORD(lParam);
    int mouseY = HIWORD(lParam);
    
    float centerY = y_ + height_/2.0f;
    float thumbRadius = 10.0f;
    
    switch (msg) {
        case WM_LBUTTONDOWN:
            if (mouseX >= x_ && mouseX < x_ + width_ && 
                mouseY >= centerY - thumbRadius && mouseY < centerY + thumbRadius) {
                is_dragging_ = true;
                // Calculate new value based on mouse position
                float trackX = x_ + thumbRadius;
                float trackWidth = width_ - 2*thumbRadius;
                float relativeX = std::max(0.0f, std::min(trackWidth, (float)(mouseX - trackX)));
                float newValue = min_value_ + (max_value_ - min_value_) * (relativeX / trackWidth);
                SetValue(newValue);
                return true;
            }
            break;
            
        case WM_MOUSEMOVE:
            if (is_dragging_) {
                float trackX = x_ + thumbRadius;
                float trackWidth = width_ - 2*thumbRadius;
                float relativeX = std::max(0.0f, std::min(trackWidth, (float)(mouseX - trackX)));
                float newValue = min_value_ + (max_value_ - min_value_) * (relativeX / trackWidth);
                SetValue(newValue);
                return true;
            }
            break;
            
        case WM_LBUTTONUP:
            if (is_dragging_) {
                is_dragging_ = false;
                return true;
            }
            break;
    }
    
    return UIControl::HandleMessage(msg, wParam, lParam);
}

} // namespace cs