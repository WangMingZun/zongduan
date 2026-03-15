#include "TextInput.h"
#include "Renderer.h"
#include "Theme.h"

namespace cs {

TextInput::TextInput() 
    : UIControl(), multiline_(false), read_only_(false), has_focus_(false),
      background_brush_(nullptr), border_brush_(nullptr), 
      text_brush_(nullptr), placeholder_brush_(nullptr) {
}

TextInput::~TextInput() {
    if (background_brush_) background_brush_->Release();
    if (border_brush_) border_brush_->Release();
    if (text_brush_) text_brush_->Release();
    if (placeholder_brush_) placeholder_brush_->Release();
}

void TextInput::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!IsVisible()) return;
    
    UpdateBrushes(renderTarget);
    
    // Draw background
    D2D1_RECT_F rect = D2D1::RectF(static_cast<FLOAT>(GetX()), static_cast<FLOAT>(GetY()),
                                   static_cast<FLOAT>(GetX() + GetWidth()), 
                                   static_cast<FLOAT>(GetY() + GetHeight()));
    
    renderTarget->FillRectangle(&rect, background_brush_);
    
    // Draw border
    renderTarget->DrawRectangle(&rect, border_brush_, 1.0f);
    
    // Draw text or placeholder
    IDWriteTextFormat* textFormat = nullptr;
    Renderer::Instance().GetDWriteFactory()->CreateTextFormat(
        L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
        14.0f, L"en-US", &textFormat
    );
    
    if (textFormat) {
        D2D1_RECT_F textRect = rect;
        textRect.left += 5;   // Add padding
        textRect.right -= 5;
        textRect.top += 3;
        textRect.bottom -= 3;
        
        ID2D1SolidColorBrush* useBrush = text_brush_;
        const std::wstring* displayText = &GetText();
        
        // Show placeholder if text is empty and control doesn't have focus
        if (GetText().empty() && !has_focus_ && !placeholder_text_.empty()) {
            displayText = &placeholder_text_;
            useBrush = placeholder_brush_;
        }
        
        renderTarget->DrawTextW(
            displayText->c_str(), 
            static_cast<UINT32>(displayText->length()),
            textFormat,
            textRect,
            useBrush
        );
        
        textFormat->Release();
    }
}

bool TextInput::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_LBUTTONDOWN:
        {
            int xPos = GET_X_LPARAM(lParam);
            int yPos = GET_Y_LPARAM(lParam);
            
            if (xPos >= GetX() && xPos <= GetX() + GetWidth() &&
                yPos >= GetY() && yPos <= GetY() + GetHeight()) {
                has_focus_ = true;
                // In a real implementation, we would set focus to this control
                return true;
            }
            break;
        }
        case WM_KEYDOWN:
            if (!read_only_ && has_focus_) {
                // In a real implementation, we would handle keyboard input
                // This is a simplified version
                if (wParam == VK_BACK) {
                    // Handle backspace
                    std::wstring currentText = GetText();
                    if (!currentText.empty()) {
                        currentText.pop_back();
                        SetText(currentText);
                    }
                    return true;
                }
                // Add other key handling as needed
            }
            break;
        case WM_CHAR:
            if (!read_only_ && has_focus_) {
                // Handle character input
                if (wParam >= 32 && wParam <= 126) { // Printable ASCII characters
                    std::wstring currentText = GetText();
                    currentText += static_cast<wchar_t>(wParam);
                    SetText(currentText);
                    return true;
                }
            }
            break;
        case WM_KILLFOCUS:
            has_focus_ = false;
            break;
    }
    
    return UIControl::HandleMessage(msg, wParam, lParam);
}

void TextInput::SetPlaceholderText(const std::wstring& placeholder) {
    placeholder_text_ = placeholder;
}

std::wstring TextInput::GetPlaceholderText() const {
    return placeholder_text_;
}

void TextInput::SetMultiline(bool multiline) {
    multiline_ = multiline;
}

bool TextInput::IsMultiline() const {
    return multiline_;
}

void TextInput::SetReadOnly(bool readOnly) {
    read_only_ = readOnly;
}

bool TextInput::IsReadOnly() const {
    return read_only_;
}

void TextInput::UpdateBrushes(ID2D1HwndRenderTarget* renderTarget) {
    const auto& themeColors = Theme::Instance().GetColors();
    
    // Update background brush
    if (background_brush_) {
        background_brush_->Release();
    }
    renderTarget->CreateSolidColorBrush(themeColors.panel_bg, &background_brush_);
    
    // Update border brush
    if (border_brush_) {
        border_brush_->Release();
    }
    renderTarget->CreateSolidColorBrush(themeColors.border, &border_brush_);
    
    // Update text brush
    if (text_brush_) {
        text_brush_->Release();
    }
    renderTarget->CreateSolidColorBrush(themeColors.text_primary, &text_brush_);
    
    // Update placeholder brush (usually lighter color)
    if (placeholder_brush_) {
        placeholder_brush_->Release();
    }
    D2D1_COLOR_F placeholderColor = themeColors.text_secondary;
    placeholderColor.a = 0.6f; // Make it more transparent
    renderTarget->CreateSolidColorBrush(placeholderColor, &placeholder_brush_);
}

} // namespace cs