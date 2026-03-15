#pragma once

#include <windows.h>
#include <d2d1_1.h>
#include <string>
#include <memory>
#include <functional>
#include "UIControl.h"

// 终端和渲染控件定义

namespace cs {

// 11. Terminal 控件 - VT100 终端控件（ConPTY）
class Terminal : public UIControl {
public:
    using OutputCallback = std::function<void(const std::wstring&)>;
    using InputCallback = std::function<std::wstring()>;
    
    Terminal();
    virtual ~Terminal();
    
    void SetPrompt(const std::wstring& prompt);
    void SetOutputCallback(OutputCallback callback);
    void SetInputCallback(InputCallback callback);
    
    void WriteOutput(const std::wstring& text);
    void WriteError(const std::wstring& text);
    void Clear();
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
private:
    std::wstring prompt_;
    std::vector<std::pair<std::wstring, int>> lines_;  // text + type (0=normal, 1=error, 2=prompt)
    
    OutputCallback output_callback_;
    InputCallback input_callback_;
    
    ID2D1SolidColorBrush* bg_brush_;
    ID2D1SolidColorBrush* text_brush_;
    ID2D1SolidColorBrush* error_brush_;
    ID2D1SolidColorBrush* prompt_brush_;
    
    float line_height_;
    int max_lines_;
    int scroll_offset_;
    
    std::wstring input_buffer_;
    bool input_mode_;
    
    void RenderLines(ID2D1HwndRenderTarget* rt, float x, float y, float width);
    void ProcessInput();
};

// 12. MermaidRenderer 控件 - Mermaid 图表渲染
class MermaidRenderer {
public:
    static MermaidRenderer& Instance();
    
    // Render mermaid diagram to bitmap
    ID2D1Bitmap* RenderDiagram(ID2D1HwndRenderTarget* renderTarget, 
                              const std::wstring& mermaidCode, 
                              int width, int height);
    
    // Parse mermaid code and return error if any
    bool ValidateSyntax(const std::wstring& mermaidCode, std::wstring& error);
    
private:
    MermaidRenderer();
    ~MermaidRenderer();
    
    // Would integrate with a JavaScript engine or external library for actual rendering
    // For now, this is a placeholder that returns a placeholder image
};

// 13. LatexRenderer 控件 - LaTeX/KaTeX 公式渲染
class LatexRenderer {
public:
    static LatexRenderer& Instance();
    
    // Render LaTeX formula to bitmap
    ID2D1Bitmap* RenderFormula(ID2D1HwndRenderTarget* renderTarget, 
                              const std::wstring& latexCode, 
                              float fontSize = 16.0f);
    
    // Validate LaTeX syntax
    bool ValidateSyntax(const std::wstring& latexCode, std::wstring& error);
    
private:
    LatexRenderer();
    ~LatexRenderer();
    
    // Would integrate with a LaTeX rendering library
    // For now, this is a placeholder
};

// 14. MarkdownRenderer 完整实现
class MarkdownRenderer : public UIControl {
public:
    static MarkdownRenderer& Instance();
    
    void Render(ID2D1HwndRenderTarget* renderTarget, const std::wstring& markdown, 
                float x, float y, float width);
    std::vector<MarkdownElement> Parse(const std::wstring& markdown);
    
    void SetThemeColors(const D2D1_COLOR_F& textColor, const D2D1_COLOR_F& codeBgColor);
    
    // UIControl interface
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
private:
    MarkdownRenderer();
    ~MarkdownRenderer();
    
    D2D1_COLOR_F text_color_;
    D2D1_COLOR_F code_bg_color_;
    D2D1_COLOR_F link_color_;
    D2D1_COLOR_F quote_color_;
    
    // Brushes
    ID2D1SolidColorBrush* text_brush_;
    ID2D1SolidColorBrush* code_bg_brush_;
    ID2D1SolidColorBrush* link_brush_;
    ID2D1SolidColorBrush* quote_brush_;
    ID2D1SolidColorBrush* heading_brushes_[6];  // For H1-H6
    
    void RenderElement(ID2D1HwndRenderTarget* rt, const MarkdownElement& element, 
                      float& x, float& y, float width, float& currentHeight);
    void RenderText(ID2D1HwndRenderTarget* rt, const std::wstring& text, 
                   float x, float y, D2D1_COLOR_F color = {});
    void RenderCodeBlock(ID2D1HwndRenderTarget* rt, const std::wstring& code, 
                        float x, float y, float width);
    void RenderHeading(ID2D1HwndRenderTarget* rt, const std::wstring& text, 
                      int level, float x, float y);
    void RenderList(ID2D1HwndRenderTarget* rt, const std::vector<MarkdownElement>& items,
                   float x, float& y, float width, bool ordered);
    void RenderLink(ID2D1HwndRenderTarget* rt, const std::wstring& text, 
                   const std::wstring& url, float x, float y);
    void RenderImage(ID2D1HwndRenderTarget* rt, const std::wstring& alt, 
                    const std::wstring& src, float x, float y);
    void RenderTable(ID2D1HwndRenderTarget* rt, const MarkdownElement& table,
                    float x, float& y, float width);
    void RenderMathInline(ID2D1HwndRenderTarget* rt, const std::wstring& math,
                         float x, float y);
    void RenderMathBlock(ID2D1HwndRenderTarget* rt, const std::wstring& math,
                        float x, float& y, float width);
};

} // namespace cs