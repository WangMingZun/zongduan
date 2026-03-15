#include "AdvancedControls.h"
#include <d2d1_1helper.h>
#include <vector>

namespace cs {

// CodeHighlight implementation
CodeHighlight::CodeHighlight() : show_line_numbers_(true), editable_(false), 
                                foldable_(true), folded_(false), copy_callback_(nullptr),
                                bg_brush_(nullptr), line_number_brush_(nullptr),
                                keyword_brush_(nullptr), string_brush_(nullptr),
                                comment_brush_(nullptr), number_brush_(nullptr),
                                normal_brush_(nullptr), line_height_(18.0f) {
}

CodeHighlight::~CodeHighlight() {
    if (bg_brush_) bg_brush_->Release();
    if (line_number_brush_) line_number_brush_->Release();
    if (keyword_brush_) keyword_brush_->Release();
    if (string_brush_) string_brush_->Release();
    if (comment_brush_) comment_brush_->Release();
    if (number_brush_) number_brush_->Release();
    if (normal_brush_) normal_brush_->Release();
}

void CodeHighlight::SetCode(const std::wstring& code) {
    code_ = code;
    // Split code into lines
    lines_.clear();
    std::wstring currentLine;
    for (wchar_t c : code) {
        if (c == L'\n') {
            lines_.push_back(currentLine);
            currentLine.clear();
        } else {
            currentLine += c;
        }
    }
    if (!currentLine.empty()) {
        lines_.push_back(currentLine);
    }
    
    SyntaxHighlight();
}

void CodeHighlight::SetLanguage(const std::wstring& language) {
    language_ = language;
}

void CodeHighlight::SetShowLineNumbers(bool show) {
    show_line_numbers_ = show;
}

void CodeHighlight::SetEditable(bool editable) {
    editable_ = editable;
}

void CodeHighlight::SetFoldable(bool foldable) {
    foldable_ = foldable;
}

void CodeHighlight::SetCopyCallback(CopyCallback callback) {
    copy_callback_ = callback;
}

std::wstring CodeHighlight::GetCode() const {
    return code_;
}

void CodeHighlight::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!renderTarget) return;
    
    // Create brushes if needed
    if (!bg_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.09f, 0.09f, 0.09f, 1.0f), &bg_brush_);
    if (!line_number_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.5f, 0.5f, 0.5f, 1.0f), &line_number_brush_);
    if (!keyword_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.7f, 0.7f, 0.9f, 1.0f), &keyword_brush_);
    if (!string_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.7f, 0.9f, 0.7f, 1.0f), &string_brush_);
    if (!comment_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.4f, 0.6f, 0.4f, 1.0f), &comment_brush_);
    if (!number_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.9f, 0.7f, 0.7f, 1.0f), &number_brush_);
    if (!normal_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(1.0f, 1.0f, 1.0f, 1.0f), &normal_brush_);
    
    // Draw background
    D2D1_RECT_F rect = D2D1::RectF(x_, y_, x_ + width_, y_ + height_);
    renderTarget->FillRectangle(rect, bg_brush_);
    
    if (folded_) {
        RenderFoldButton(renderTarget, x_, y_);
        return;
    }
    
    float currentY = y_ + 5.0f;
    float lineNumWidth = show_line_numbers_ ? 40.0f : 0.0f;
    
    if (show_line_numbers_) {
        RenderLineNumbers(renderTarget, x_, currentY);
    }
    
    RenderCode(renderTarget, x_ + lineNumWidth, currentY);
    RenderFoldButton(renderTarget, x_ + width_ - 20, y_);
}

bool CodeHighlight::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_LBUTTONDOWN) {
        int mouseX = LOWORD(lParam);
        int mouseY = HIWORD(lParam);
        
        // Check if clicked on fold button (top-right corner)
        if (foldable_ && mouseX >= x_ + width_ - 20 && mouseX < x_ + width_ &&
            mouseY >= y_ && mouseY < y_ + 20) {
            folded_ = !folded_;
            return true;
        }
        
        // Check if clicked on copy button (would be implemented)
        if (mouseX >= x_ + width_ - 40 && mouseX < x_ + width_ - 20 &&
            mouseY >= y_ && mouseY < y_ + 20) {
            if (copy_callback_) {
                copy_callback_(code_);
            }
            return true;
        }
    }
    return UIControl::HandleMessage(msg, wParam, lParam);
}

void CodeHighlight::SyntaxHighlight() {
    // In a real implementation, this would parse the code and apply syntax highlighting
    // For now, we'll just keep the code as-is
}

void CodeHighlight::RenderLineNumbers(ID2D1HwndRenderTarget* rt, float x, float y) {
    // Render line numbers
    for (size_t i = 0; i < lines_.size(); ++i) {
        float lineY = y + i * line_height_;
        // In a real implementation, draw the line number text
    }
}

void CodeHighlight::RenderCode(ID2D1HwndRenderTarget* rt, float x, float y) {
    // Render code lines with syntax highlighting
    for (size_t i = 0; i < lines_.size(); ++i) {
        float lineY = y + i * line_height_;
        // In a real implementation, draw the syntax-highlighted code
    }
}

void CodeHighlight::RenderFoldButton(ID2D1HwndRenderTarget* rt, float x, float y) {
    if (!foldable_) return;
    
    // Draw a simple fold/unfold indicator
    ID2D1SolidColorBrush* brush;
    rt->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Gray), &brush);
    
    D2D1_RECT_F rect = D2D1::RectF(x, y, x + 15, y + 15);
    rt->DrawRectangle(rect, brush);
    
    // Draw fold/unfold symbol
    D2D1_POINT_2F points[] = {
        D2D1::Point2F(x + 4, y + 7),
        D2D1::Point2F(x + 11, y + 7),
        D2D1::Point2F(x + 7.5f, y + 11)
    };
    
    rt->DrawLine(points[0], points[1], brush);
    rt->DrawLine(points[1], points[2], brush);
    rt->DrawLine(points[2], points[0], brush);
    
    brush->Release();
}

// TreeView implementation
TreeView::TreeView() : selection_callback_(nullptr), bg_brush_(nullptr),
                      text_brush_(nullptr), selected_brush_(nullptr),
                      item_height_(24.0f), indent_size_(20.0f) {
}

TreeView::~TreeView() {
    if (bg_brush_) bg_brush_->Release();
    if (text_brush_) text_brush_->Release();
    if (selected_brush_) selected_brush_->Release();
}

void TreeView::AddItem(std::unique_ptr<TreeItem> item) {
    root_items_.push_back(std::move(item));
}

void TreeView::ClearItems() {
    root_items_.clear();
}

void TreeView::SetItemSelectedListener(ItemSelectedCallback callback) {
    selection_callback_ = callback;
}

void TreeView::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!renderTarget) return;
    
    // Create brushes if needed
    if (!bg_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::White), &bg_brush_);
    if (!text_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Black), &text_brush_);
    if (!selected_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::LightBlue), &selected_brush_);
    
    // Draw background
    D2D1_RECT_F rect = D2D1::RectF(x_, y_, x_ + width_, y_ + height_);
    renderTarget->FillRectangle(rect, bg_brush_);
    
    float currentY = y_;
    for (auto& item : root_items_) {
        RenderItem(renderTarget, item.get(), currentY, 0.0f);
    }
}

bool TreeView::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_LBUTTONDOWN) {
        int mouseX = LOWORD(lParam);
        int mouseY = HIWORD(lParam);
        
        TreeItem* item = FindItemUnderPoint(mouseX, mouseY);
        if (item && selection_callback_) {
            selection_callback_(item->id);
            item->selected = true;
            return true;
        }
    }
    return UIControl::HandleMessage(msg, wParam, lParam);
}

void TreeView::RenderItem(ID2D1HwndRenderTarget* rt, TreeItem* item, float& y, float indent) {
    if (y > this->y_ + height_) return; // Out of view
    
    // Draw background if selected
    if (item->selected) {
        D2D1_RECT_F bgRect = D2D1::RectF(x_ + indent, y, x_ + width_, y + item_height_);
        rt->FillRectangle(bgRect, selected_brush_);
    }
    
    // Draw item text
    float textX = x_ + indent + 10.0f;
    float textY = y + 5.0f;
    // In a real implementation, draw text
    
    y += item_height_;
    
    // Draw children if expanded
    if (item->expanded) {
        for (auto& child : item->children) {
            RenderItem(rt, child.get(), y, indent + indent_size_);
        }
    }
}

TreeView::TreeItem* TreeView::FindItemUnderPoint(int x, int y) {
    // In a real implementation, find the item at the given coordinates
    // This is a simplified version
    return nullptr;
}

// TabView implementation
TabView::TabView() : selected_index_(-1), tab_changed_callback_(nullptr),
                    tab_header_bg_brush_(nullptr), tab_header_selected_brush_(nullptr),
                    tab_header_text_brush_(nullptr), tab_content_bg_brush_(nullptr),
                    tab_header_height_(30.0f) {
}

TabView::~TabView() {
    if (tab_header_bg_brush_) tab_header_bg_brush_->Release();
    if (tab_header_selected_brush_) tab_header_selected_brush_->Release();
    if (tab_header_text_brush_) tab_header_text_brush_->Release();
    if (tab_content_bg_brush_) tab_content_bg_brush_->Release();
}

void TabView::AddTab(std::unique_ptr<TabItem> tab) {
    tabs_.push_back(std::move(tab));
    if (selected_index_ < 0) {
        selected_index_ = 0;
    }
}

void TabView::RemoveTab(const std::wstring& tabId) {
    auto it = std::find_if(tabs_.begin(), tabs_.end(),
        [&tabId](const std::unique_ptr<TabItem>& item) {
            return item->id == tabId;
        });
    
    if (it != tabs_.end()) {
        int index = std::distance(tabs_.begin(), it);
        tabs_.erase(it);
        
        if (selected_index_ == index) {
            selected_index_ = std::max(0, index - 1);
        } else if (selected_index_ > index) {
            selected_index_--;
        }
    }
}

void TabView::SelectTab(int index) {
    if (index >= 0 && index < static_cast<int>(tabs_.size())) {
        selected_index_ = index;
        if (tab_changed_callback_) {
            tab_changed_callback_(index);
        }
    }
}

void TabView::SelectTab(const std::wstring& tabId) {
    for (size_t i = 0; i < tabs_.size(); ++i) {
        if (tabs_[i]->id == tabId) {
            SelectTab(static_cast<int>(i));
            return;
        }
    }
}

int TabView::GetSelectedIndex() const {
    return selected_index_;
}

void TabView::SetTabChangedCallback(TabChangedCallback callback) {
    tab_changed_callback_ = callback;
}

void TabView::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!renderTarget) return;
    
    // Create brushes if needed
    if (!tab_header_bg_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::LightGray), &tab_header_bg_brush_);
    if (!tab_header_selected_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::White), &tab_header_selected_brush_);
    if (!tab_header_text_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Black), &tab_header_text_brush_);
    if (!tab_content_bg_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::WhiteSmoke), &tab_content_bg_brush_);
    
    // Draw tab headers
    RenderTabHeaders(renderTarget);
    
    // Draw tab content
    RenderTabContent(renderTarget);
}

bool TabView::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_LBUTTONDOWN) {
        int mouseX = LOWORD(lParam);
        int mouseY = HIWORD(lParam);
        
        // Check if click is on tab headers
        if (mouseY >= y_ && mouseY < y_ + tab_header_height_) {
            float currentX = x_;
            for (size_t i = 0; i < tabs_.size(); ++i) {
                float tabWidth = 100.0f; // Simplified tab width
                if (mouseX >= currentX && mouseX < currentX + tabWidth) {
                    SelectTab(static_cast<int>(i));
                    return true;
                }
                currentX += tabWidth;
            }
        }
    }
    return UIControl::HandleMessage(msg, wParam, lParam);
}

void TabView::RenderTabHeaders(ID2D1HwndRenderTarget* rt) {
    float currentX = x_;
    for (size_t i = 0; i < tabs_.size(); ++i) {
        float tabWidth = 100.0f; // Simplified tab width
        D2D1_RECT_F headerRect = D2D1::RectF(currentX, y_, currentX + tabWidth, y_ + tab_header_height_);
        
        if (static_cast<int>(i) == selected_index_) {
            rt->FillRectangle(headerRect, tab_header_selected_brush_);
        } else {
            rt->FillRectangle(headerRect, tab_header_bg_brush_);
        }
        
        rt->DrawRectangle(headerRect, tab_header_text_brush_);
        
        currentX += tabWidth;
    }
}

void TabView::RenderTabContent(ID2D1HwndRenderTarget* rt) {
    if (selected_index_ >= 0 && selected_index_ < static_cast<int>(tabs_.size())) {
        // Draw content area background
        D2D1_RECT_F contentRect = D2D1::RectF(x_, y_ + tab_header_height_, 
                                             x_ + width_, y_ + height_);
        rt->FillRectangle(contentRect, tab_content_bg_brush_);
        
        // Render the selected tab's content
        auto& selectedTab = tabs_[selected_index_];
        if (selectedTab->content) {
            selectedTab->content->SetPosition(x_, y_ + tab_header_height_);
            selectedTab->content->SetSize(width_, height_ - tab_header_height_);
            selectedTab->content->Render(rt);
        }
    }
}

} // namespace cs