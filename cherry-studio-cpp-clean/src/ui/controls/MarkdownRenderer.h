#pragma once

#include <windows.h>
#include <d2d1_1.h>
#include <string>
#include <vector>

namespace cs {

struct MarkdownElement {
    enum Type {
        Text,
        Heading1, Heading2, Heading3, Heading4, Heading5, Heading6,
        Bold, Italic, Code, CodeBlock,
        List, ListItem,
        Quote,
        HorizontalRule,
        Link,
        Image,
        Table,
        MathInline, MathBlock
    };
    
    Type type;
    std::wstring content;
    std::vector<MarkdownElement> children;
    int level; // For headings
};

class MarkdownRenderer {
public:
    static MarkdownRenderer& Instance();
    
    void Render(ID2D1HwndRenderTarget* renderTarget, const std::wstring& markdown, 
                float x, float y, float width);
    std::vector<MarkdownElement> Parse(const std::wstring& markdown);
    
    void SetThemeColors(const D2D1_COLOR_F& textColor, const D2D1_COLOR_F& codeBgColor);
    
private:
    MarkdownRenderer();
    ~MarkdownRenderer();
    
    D2D1_COLOR_F text_color_;
    D2D1_COLOR_F code_bg_color_;
    D2D1_COLOR_F link_color_;
    D2D1_COLOR_F quote_color_;
    
    void RenderElement(ID2D1HwndRenderTarget* rt, const MarkdownElement& element, 
                      float& x, float& y, float width, float& currentHeight);
    void RenderText(ID2D1HwndRenderTarget* rt, const std::wstring& text, 
                   float x, float y, D2D1_COLOR_F color = {});
    void RenderCodeBlock(ID2D1HwndRenderTarget* rt, const std::wstring& code, 
                        float x, float y, float width);
    void RenderHeading(ID2D1HwndRenderTarget* rt, const std::wstring& text, 
                      int level, float x, float y);
};

} // namespace cs