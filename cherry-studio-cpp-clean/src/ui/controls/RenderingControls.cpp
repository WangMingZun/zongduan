#include "RenderingControls.h"
#include <d2d1_1helper.h>

namespace cs {

// Terminal implementation
Terminal::Terminal() : prompt_(L"> "), output_callback_(nullptr), input_callback_(nullptr),
                      bg_brush_(nullptr), text_brush_(nullptr), error_brush_(nullptr),
                      prompt_brush_(nullptr), line_height_(18.0f), max_lines_(1000),
                      scroll_offset_(0), input_mode_(false) {
}

Terminal::~Terminal() {
    if (bg_brush_) bg_brush_->Release();
    if (text_brush_) text_brush_->Release();
    if (error_brush_) error_brush_->Release();
    if (prompt_brush_) prompt_brush_->Release();
}

void Terminal::SetPrompt(const std::wstring& prompt) {
    prompt_ = prompt;
}

void Terminal::SetOutputCallback(OutputCallback callback) {
    output_callback_ = callback;
}

void Terminal::SetInputCallback(InputCallback callback) {
    input_callback_ = callback;
}

void Terminal::WriteOutput(const std::wstring& text) {
    // Add normal text line
    lines_.push_back(std::make_pair(text, 0)); // 0 = normal text
    
    // Limit the number of lines
    while (static_cast<int>(lines_.size()) > max_lines_) {
        lines_.erase(lines_.begin());
    }
}

void Terminal::WriteError(const std::wstring& text) {
    // Add error text line
    lines_.push_back(std::make_pair(text, 1)); // 1 = error text
    
    // Limit the number of lines
    while (static_cast<int>(lines_.size()) > max_lines_) {
        lines_.erase(lines_.begin());
    }
}

void Terminal::Clear() {
    lines_.clear();
    input_buffer_.clear();
}

void Terminal::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!renderTarget) return;
    
    // Create brushes if needed
    if (!bg_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Black), &bg_brush_);
    if (!text_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::White), &text_brush_);
    if (!error_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Red), &error_brush_);
    if (!prompt_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::GreenYellow), &prompt_brush_);
    
    // Draw background
    D2D1_RECT_F rect = D2D1::RectF(x_, y_, x_ + width_, y_ + height_);
    renderTarget->FillRectangle(rect, bg_brush_);
    
    // Render lines
    RenderLines(renderTarget, x_ + 5, y_ + 5, width_ - 10);
}

bool Terminal::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CHAR:
            if (input_mode_) {
                wchar_t ch = static_cast<wchar_t>(wParam);
                if (ch == L'\r') { // Enter key
                    ProcessInput();
                } else if (ch == L'\b') { // Backspace
                    if (!input_buffer_.empty()) {
                        input_buffer_.pop_back();
                    }
                } else if (ch >= 32 && ch <= 126) { // Printable characters
                    input_buffer_ += ch;
                }
                return true;
            }
            break;
            
        case WM_KEYDOWN:
            if (wParam == VK_UP) {
                // Handle up arrow for command history
                return true;
            } else if (wParam == VK_DOWN) {
                // Handle down arrow for command history
                return true;
            }
            break;
    }
    return UIControl::HandleMessage(msg, wParam, lParam);
}

void Terminal::RenderLines(ID2D1HwndRenderTarget* rt, float x, float y, float width) {
    float currentY = y;
    int visibleLines = static_cast<int>(height_ / line_height_);
    int startIndex = std::max(0, static_cast<int>(lines_.size()) - visibleLines - scroll_offset_);
    
    for (int i = startIndex; i < static_cast<int>(lines_.size()) && currentY < y_ + height_; ++i) {
        if (i >= 0) {
            auto& line = lines_[i];
            ID2D1SolidColorBrush* brush = nullptr;
            
            switch (line.second) { // line type
                case 0: // Normal text
                    brush = text_brush_;
                    break;
                case 1: // Error text
                    brush = error_brush_;
                    break;
                case 2: // Prompt
                    brush = prompt_brush_;
                    break;
                default:
                    brush = text_brush_;
                    break;
            }
            
            // In a real implementation, draw the text line
            // rt->DrawTextW(line.first.c_str(), line.first.length(), textFormat, 
            //               D2D1::RectF(x, currentY, x + width, currentY + line_height_), brush);
            
            currentY += line_height_;
        }
    }
    
    // Draw input line if in input mode
    if (input_mode_) {
        std::wstring inputLine = prompt_ + input_buffer_ + L"_"; // Cursor
        // In a real implementation, draw input line
    }
}

void Terminal::ProcessInput() {
    if (input_callback_) {
        std::wstring result = input_callback_();
        WriteOutput(result);
    } else {
        // Echo the input back
        WriteOutput(prompt_ + input_buffer_);
    }
    
    input_buffer_.clear();
}

// MermaidRenderer implementation
MermaidRenderer::MermaidRenderer() {
}

MermaidRenderer::~MermaidRenderer() {
}

MermaidRenderer& MermaidRenderer::Instance() {
    static MermaidRenderer instance;
    return instance;
}

ID2D1Bitmap* MermaidRenderer::RenderDiagram(ID2D1HwndRenderTarget* renderTarget, 
                                           const std::wstring& mermaidCode, 
                                           int width, int height) {
    // In a real implementation, this would parse the mermaid code and generate a diagram
    // For now, return a placeholder
    
    // Create a simple placeholder bitmap
    ID2D1Bitmap* placeholder = nullptr;
    D2D1_SIZE_U size = D2D1::SizeU(width, height);
    
    renderTarget->CreateBitmap(
        size,
        nullptr,  // No initial data
        0,        // 0 pitch for default
        D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)),
        &placeholder
    );
    
    if (placeholder) {
        // Fill with a light gray color as placeholder
        ID2D1SolidColorBrush* brush;
        renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::LightGray), &brush);
        
        placeholder->CopyFromRenderTarget(
            D2D1::Point2U(0, 0),
            renderTarget,
            D2D1::RectU(0, 0, width, height)
        );
        
        brush->Release();
    }
    
    return placeholder;
}

bool MermaidRenderer::ValidateSyntax(const std::wstring& mermaidCode, std::wstring& error) {
    // In a real implementation, this would validate the mermaid syntax
    // For now, just check if it's not empty
    if (mermaidCode.empty()) {
        error = L"Mermaid code is empty";
        return false;
    }
    return true;
}

// LatexRenderer implementation
LatexRenderer::LatexRenderer() {
}

LatexRenderer::~LatexRenderer() {
}

LatexRenderer& LatexRenderer::Instance() {
    static LatexRenderer instance;
    return instance;
}

ID2D1Bitmap* LatexRenderer::RenderFormula(ID2D1HwndRenderTarget* renderTarget, 
                                         const std::wstring& latexCode, 
                                         float fontSize) {
    // In a real implementation, this would render LaTeX to a bitmap
    // For now, return a placeholder
    
    // Create a simple placeholder bitmap
    ID2D1Bitmap* placeholder = nullptr;
    D2D1_SIZE_U size = D2D1::SizeU(200, 50); // Placeholder size
    
    renderTarget->CreateBitmap(
        size,
        nullptr,  // No initial data
        0,        // 0 pitch for default
        D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED)),
        &placeholder
    );
    
    if (placeholder) {
        // Fill with a light yellow color as placeholder for LaTeX
        ID2D1SolidColorBrush* brush;
        renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::LightYellow), &brush);
        
        placeholder->CopyFromRenderTarget(
            D2D1::Point2U(0, 0),
            renderTarget,
            D2D1::RectU(0, 0, 200, 50)
        );
        
        brush->Release();
    }
    
    return placeholder;
}

bool LatexRenderer::ValidateSyntax(const std::wstring& latexCode, std::wstring& error) {
    // In a real implementation, this would validate the LaTeX syntax
    // For now, just check if it's not empty
    if (latexCode.empty()) {
        error = L"LaTeX code is empty";
        return false;
    }
    return true;
}

// MarkdownRenderer implementation
MarkdownRenderer::MarkdownRenderer() : text_brush_(nullptr), code_bg_brush_(nullptr),
                                      link_brush_(nullptr), quote_brush_(nullptr) {
    text_color_ = D2D1::ColorF(D2D1::ColorF::Black);
    code_bg_color_ = D2D1::ColorF(0.95f, 0.95f, 0.95f, 1.0f); // Light gray
    link_color_ = D2D1::ColorF(D2D1::ColorF::Blue);
    quote_color_ = D2D1::ColorF(D2D1::ColorF::DarkGreen);
}

MarkdownRenderer::~MarkdownRenderer() {
    if (text_brush_) text_brush_->Release();
    if (code_bg_brush_) code_bg_brush_->Release();
    if (link_brush_) link_brush_->Release();
    if (quote_brush_) quote_brush_->Release();
    
    for (int i = 0; i < 6; ++i) {
        if (heading_brushes_[i]) heading_brushes_[i]->Release();
    }
}

MarkdownRenderer& MarkdownRenderer::Instance() {
    static MarkdownRenderer instance;
    return instance;
}

void MarkdownRenderer::SetThemeColors(const D2D1_COLOR_F& textColor, const D2D1_COLOR_F& codeBgColor) {
    text_color_ = textColor;
    code_bg_color_ = codeBgColor;
}

void MarkdownRenderer::Render(ID2D1HwndRenderTarget* renderTarget, const std::wstring& markdown, 
                             float x, float y, float width) {
    auto elements = Parse(markdown);
    
    float currentX = x;
    float currentY = y;
    float currentHeight = 0;
    
    for (const auto& element : elements) {
        RenderElement(renderTarget, element, currentX, currentY, width, currentHeight);
    }
}

std::vector<MarkdownElement> MarkdownRenderer::Parse(const std::wstring& markdown) {
    std::vector<MarkdownElement> elements;
    
    // In a real implementation, this would parse markdown into elements
    // For now, create a simple text element
    if (!markdown.empty()) {
        MarkdownElement elem;
        elem.type = MarkdownElement::Text;
        elem.content = markdown;
        elements.push_back(elem);
    }
    
    return elements;
}

void MarkdownRenderer::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!renderTarget) return;
    
    // Create brushes if needed
    if (!text_brush_) renderTarget->CreateSolidColorBrush(text_color_, &text_brush_);
    if (!code_bg_brush_) renderTarget->CreateSolidColorBrush(code_bg_color_, &code_bg_brush_);
    if (!link_brush_) renderTarget->CreateSolidColorBrush(link_color_, &link_brush_);
    if (!quote_brush_) renderTarget->CreateSolidColorBrush(quote_color_, &quote_brush_);
    
    // Render the markdown content
    Render(renderTarget, text_, x_, y_, width_);
}

bool MarkdownRenderer::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    return UIControl::HandleMessage(msg, wParam, lParam);
}

void MarkdownRenderer::RenderElement(ID2D1HwndRenderTarget* rt, const MarkdownElement& element, 
                                    float& x, float& y, float width, float& currentHeight) {
    switch (element.type) {
        case MarkdownElement::Text:
            RenderText(rt, element.content, x, y);
            break;
        case MarkdownElement::CodeBlock:
            RenderCodeBlock(rt, element.content, x, y, width);
            break;
        case MarkdownElement::Heading1:
        case MarkdownElement::Heading2:
        case MarkdownElement::Heading3:
        case MarkdownElement::Heading4:
        case MarkdownElement::Heading5:
        case MarkdownElement::Heading6:
            RenderHeading(rt, element.content, 
                         static_cast<int>(element.type) - static_cast<int>(MarkdownElement::Heading1) + 1, 
                         x, y);
            break;
        default:
            RenderText(rt, element.content, x, y);
            break;
    }
}

void MarkdownRenderer::RenderText(ID2D1HwndRenderTarget* rt, const std::wstring& text, 
                                 float x, float y, D2D1_COLOR_F color) {
    // In a real implementation, draw the text
    // For now, this is a placeholder
}

void MarkdownRenderer::RenderCodeBlock(ID2D1HwndRenderTarget* rt, const std::wstring& code, 
                                      float x, float y, float width) {
    // Draw code block background
    D2D1_RECT_F bgRect = D2D1::RectF(x, y, x + width, y + 100); // Placeholder height
    rt->FillRectangle(bgRect, code_bg_brush_);
    
    // In a real implementation, draw the code content with syntax highlighting
}

void MarkdownRenderer::RenderHeading(ID2D1HwndRenderTarget* rt, const std::wstring& text, 
                                    int level, float x, float y) {
    // Get/create heading brush based on level
    ID2D1SolidColorBrush* headingBrush = heading_brushes_[level-1];
    if (!headingBrush) {
        D2D1::ColorF colors[] = {
            D2D1::ColorF(D2D1::ColorF::Black),      // H1
            D2D1::ColorF(D2D1::ColorF::DarkBlue),   // H2
            D2D1::ColorF(D2D1::ColorF::DarkGreen),  // H3
            D2D1::ColorF(D2D1::ColorF::DarkRed),    // H4
            D2D1::ColorF(D2D1::ColorF::Purple),     // H5
            D2D1::ColorF(D2D1::ColorF::Orange)      // H6
        };
        
        if (level >= 1 && level <= 6) {
            rt->CreateSolidColorBrush(colors[level-1], &headingBrush);
            heading_brushes_[level-1] = headingBrush;
        } else {
            headingBrush = text_brush_; // fallback
        }
    }
    
    // In a real implementation, draw the heading text with appropriate size/styling
}

void MarkdownRenderer::RenderList(ID2D1HwndRenderTarget* rt, const std::vector<MarkdownElement>& items,
                                 float x, float& y, float width, bool ordered) {
    // In a real implementation, render list items
    for (const auto& item : items) {
        // Draw bullet or number
        float itemX = x + 20.0f; // Indent for bullet
        RenderElement(rt, item, itemX, y, width - 20.0f, y); // Render item content
        y += 20.0f; // Space between items
    }
}

void MarkdownRenderer::RenderLink(ID2D1HwndRenderTarget* rt, const std::wstring& text, 
                                 const std::wstring& url, float x, float y) {
    // In a real implementation, render link with underline
    RenderText(rt, text, x, y);
}

void MarkdownRenderer::RenderImage(ID2D1HwndRenderTarget* rt, const std::wstring& alt, 
                                  const std::wstring& src, float x, float y) {
    // In a real implementation, render image
    // For now, draw placeholder rectangle
    D2D1_RECT_F rect = D2D1::RectF(x, y, x + 100, y + 100); // Placeholder size
    rt->DrawRectangle(rect, text_brush_);
}

void MarkdownRenderer::RenderTable(ID2D1HwndRenderTarget* rt, const MarkdownElement& table,
                                  float x, float& y, float width) {
    // In a real implementation, render markdown table
    // For now, this is a placeholder
}

void MarkdownRenderer::RenderMathInline(ID2D1HwndRenderTarget* rt, const std::wstring& math,
                                       float x, float y) {
    // Render inline math using LatexRenderer
    auto& latexRenderer = LatexRenderer::Instance();
    auto bitmap = latexRenderer.RenderFormula(rt, math, 14.0f);
    if (bitmap) {
        D2D1_SIZE_U size = bitmap->GetPixelSize();
        D2D1_RECT_F destRect = D2D1::RectF(x, y, x + size.width, y + size.height);
        rt->DrawBitmap(bitmap, destRect);
        bitmap->Release();
    }
}

void MarkdownRenderer::RenderMathBlock(ID2D1HwndRenderTarget* rt, const std::wstring& math,
                                      float x, float& y, float width) {
    // Render block math using LatexRenderer
    auto& latexRenderer = LatexRenderer::Instance();
    auto bitmap = latexRenderer.RenderFormula(rt, math, 16.0f);
    if (bitmap) {
        D2D1_SIZE_U size = bitmap->GetPixelSize();
        D2D1_RECT_F destRect = D2D1::RectF(x, y, x + std::min(static_cast<float>(size.width), width), 
                                          y + size.height);
        rt->DrawBitmap(bitmap, destRect);
        bitmap->Release();
        y += size.height; // Move y position down
    }
}

} // namespace cs
