#pragma once

#include "UIControl.h"
#include <d2d1_1.h>

namespace cs {

class TextInput : public UIControl {
public:
    TextInput();
    virtual ~TextInput();
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
    void SetPlaceholderText(const std::wstring& placeholder);
    std::wstring GetPlaceholderText() const;
    
    void SetMultiline(bool multiline);
    bool IsMultiline() const;
    
    void SetReadOnly(bool readOnly);
    bool IsReadOnly() const;
    
private:
    std::wstring placeholder_text_;
    bool multiline_;
    bool read_only_;
    bool has_focus_;
    
    ID2D1SolidColorBrush* background_brush_;
    ID2D1SolidColorBrush* border_brush_;
    ID2D1SolidColorBrush* text_brush_;
    ID2D1SolidColorBrush* placeholder_brush_;
    
    void UpdateBrushes(ID2D1HwndRenderTarget* renderTarget);
};

} // namespace cs