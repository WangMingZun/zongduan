#include "Button.h"
#include "Renderer.h"
#include "Theme.h"

namespace cs {

Button::Button() : UIControl(), brush_(nullptr) {
    // Set default colors based on theme
    UpdateColors();
}

Button::~Button() {
    if (brush_) {
        brush_->Release();
    }
}

void Button::SetClickCallback(ClickCallback callback) {
    click_callback_ = std::move(callback);
}

void Button::SetBackgroundColor(D2D1_COLOR_F color) {
    bg_color_ = color;
}

void Button::SetTextColor(D2D1_COLOR_F color) {
    text_color_ = color;
}

void Button::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!IsVisible()) return;
    
    // Get theme colors if not explicitly set
    if (bg_color_.r == 0 && bg_color_.g == 0 && bg_color_.b == 0 && bg_color_.a == 0) {
        UpdateColors();
    }
    
    // Create brush if needed
    if (!brush_) {
        renderTarget->CreateSolidColorBrush(bg_color_, &brush_);
    } else {
        brush_->SetColor(bg_color_);
    }
    
    // Draw button background
    D2D1_RECT_F rect = D2D1::RectF(static_cast<FLOAT>(GetX()), static_cast<FLOAT>(GetY()),
                                   static_cast<FLOAT>(GetX() + GetWidth()), 
                                   static_cast<FLOAT>(GetY() + GetHeight()));
    
    renderTarget->FillRectangle(&rect, brush_);
    
    // Draw button border
    D2D1_COLOR_F borderColor = Theme::Instance().GetColors().border;
    ID2D1SolidColorBrush* borderBrush = nullptr;
    renderTarget->CreateSolidColorBrush(borderColor, &borderBrush);
    if (borderBrush) {
        renderTarget->DrawRectangle(&rect, borderBrush, 1.0f);
        borderBrush->Release();
    }
    
    // Draw text
    if (!GetText().empty()) {
        IDWriteTextFormat* textFormat = nullptr;
        Renderer::Instance().GetDWriteFactory()->CreateTextFormat(
            L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
            DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
            14.0f, L"en-US", &textFormat
        );
        
        if (textFormat) {
            ID2D1SolidColorBrush* textBrush = nullptr;
            renderTarget->CreateSolidColorBrush(text_color_, &textBrush);
            if (textBrush) {
                // Center the text
                D2D1_RECT_F textRect = rect;
                textRect.left += 10;  // Add some padding
                textRect.right -= 10;
                
                renderTarget->DrawTextW(
                    GetText().c_str(), 
                    static_cast<UINT32>(GetText().length()),
                    textFormat,
                    textRect,
                    textBrush
                );
                
                textBrush->Release();
            }
            textFormat->Release();
        }
    }
}

bool Button::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_LBUTTONDOWN:
        {
            int xPos = GET_X_LPARAM(lParam);
            int yPos = GET_Y_LPARAM(lParam);
            
            if (xPos >= GetX() && xPos <= GetX() + GetWidth() &&
                yPos >= GetY() && yPos <= GetY() + GetHeight()) {
                SetState(ControlState::Pressed);
                
                // Capture mouse to receive WM_LBUTTONUP even if cursor moves outside control
                // For this to work, we need a parent window handle which would be passed in a real implementation
                return true;
            }
            break;
        }
        case WM_LBUTTONUP:
        {
            if (GetState() == ControlState::Pressed) {
                int xPos = GET_X_LPARAM(lParam);
                int yPos = GET_Y_LPARAM(lParam);
                
                if (xPos >= GetX() && xPos <= GetX() + GetWidth() &&
                    yPos >= GetY() && yPos <= GetY() + GetHeight()) {
                    // Button was clicked
                    if (click_callback_) {
                        click_callback_();
                    }
                }
                SetState(ControlState::Normal);
                return true;
            }
            break;
        }
        case WM_MOUSEMOVE:
        {
            int xPos = GET_X_LPARAM(lParam);
            int yPos = GET_Y_LPARAM(lParam);
            
            bool isOver = (xPos >= GetX() && xPos <= GetX() + GetWidth() &&
                          yPos >= GetY() && yPos <= GetY() + GetHeight());
            
            if (isOver && IsEnabled()) {
                if (GetState() != ControlState::Pressed) {
                    SetState(ControlState::Hover);
                }
            } else {
                if (GetState() != ControlState::Pressed) {
                    SetState(ControlState::Normal);
                }
            }
            break;
        }
    }
    
    return UIControl::HandleMessage(msg, wParam, lParam);
}

void Button::UpdateColors() {
    const auto& themeColors = Theme::Instance().GetColors();
    
    switch (GetState()) {
        case ControlState::Normal:
            bg_color_ = themeColors.button_normal;
            break;
        case ControlState::Hover:
            bg_color_ = themeColors.button_hover;
            break;
        case ControlState::Pressed:
            bg_color_ = themeColors.button_pressed;
            break;
        case ControlState::Disabled:
            bg_color_ = D2D1::ColorF(0.7f, 0.7f, 0.7f, 1.0f);
            break;
    }
    
    text_color_ = themeColors.text_primary;
}

} // namespace cs