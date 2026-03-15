#include "ScrollView.h"
#include "Renderer.h"
#include "Theme.h"

namespace cs {

ScrollView::ScrollView() 
    : UIControl(), scroll_offset_(0), scroll_enabled_(true), 
      show_scrollbar_(true), max_scroll_offset_(0), 
      scrollbar_pos_(0), scrollbar_dragging_(false), scrollbar_drag_start_y_(0), 
      scrollbar_drag_start_offset_(0) {
}

ScrollView::~ScrollView() {
    ClearChildren();
}

void ScrollView::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!IsVisible()) return;
    
    // Calculate visible area
    D2D1_RECT_F clipRect = D2D1::RectF(
        static_cast<FLOAT>(GetX()), 
        static_cast<FLOAT>(GetY()),
        static_cast<FLOAT>(GetX() + GetWidth()), 
        static_cast<FLOAT>(GetY() + GetHeight())
    );
    
    // Apply clipping to render only visible area
    ID2D1Layer* layer = nullptr;
    D2D1_LAYER_PARAMETERS layerParams = {};
    layerParams.contentBounds = clipRect;
    layerParams.geometricMask = nullptr;
    layerParams.maskAntialiasMode = D2D1_ANTIALIAS_MODE_PER_PRIMITIVE;
    layerParams.maskTransform = D2D1::Matrix3x2F::Identity();
    layerParams.opacity = 1.0f;
    layerParams.opacityBrush = nullptr;
    layerParams.layerOptions = D2D1_LAYER_OPTIONS_NONE;
    
    renderTarget->PushLayer(&layerParams, layer);
    
    // Render children with scroll offset applied
    for (auto& child : children_) {
        if (child->IsVisible()) {
            // Temporarily adjust child position for rendering
            int originalY = child->GetY();
            child->SetPosition(child->GetX(), originalY - scroll_offset_);
            child->Render(renderTarget);
            child->SetPosition(child->GetX(), originalY); // Restore original position
        }
    }
    
    renderTarget->PopLayer();
    
    // Render scrollbar if needed
    if (show_scrollbar_ && max_scroll_offset_ > 0) {
        const auto& themeColors = Theme::Instance().GetColors();
        ID2D1SolidColorBrush* brush = nullptr;
        renderTarget->CreateSolidColorBrush(themeColors.border, &brush);
        
        if (brush) {
            // Draw scrollbar track
            D2D1_RECT_F trackRect = D2D1::RectF(
                static_cast<FLOAT>(GetX() + GetWidth() - 12),
                static_cast<FLOAT>(GetY()),
                static_cast<FLOAT>(GetX() + GetWidth()),
                static_cast<FLOAT>(GetY() + GetHeight())
            );
            renderTarget->FillRectangle(&trackRect, brush);
            
            // Calculate scrollbar thumb position and size
            FLOAT thumbHeight = std::max(20.0f, 
                static_cast<FLOAT>(GetHeight()) * static_cast<FLOAT>(GetHeight()) / 
                static_cast<FLOAT>(GetHeight() + max_scroll_offset_));
            FLOAT thumbTop = static_cast<FLOAT>(GetY()) + 
                (static_cast<FLOAT>(scroll_offset_) / static_cast<FLOAT>(max_scroll_offset_)) * 
                (static_cast<FLOAT>(GetHeight()) - thumbHeight);
                
            if (thumbTop + thumbHeight > GetY() + GetHeight()) {
                thumbTop = GetY() + GetHeight() - thumbHeight;
            }
            
            D2D1_RECT_F thumbRect = D2D1::RectF(
                static_cast<FLOAT>(GetX() + GetWidth() - 12),
                thumbTop,
                static_cast<FLOAT>(GetX() + GetWidth()),
                thumbTop + thumbHeight
            );
            
            renderTarget->CreateSolidColorBrush(themeColors.button_normal, &brush);
            if (brush) {
                renderTarget->FillRectangle(&thumbRect, brush);
                brush->Release();
            }
        }
    }
}

bool ScrollView::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    int xPos = GET_X_LPARAM(lParam);
    int yPos = GET_Y_LPARAM(lParam);
    
    switch (msg) {
        case WM_MOUSEWHEEL:
            if (scroll_enabled_ && 
                xPos >= GetX() && xPos <= GetX() + GetWidth() &&
                yPos >= GetY() && yPos <= GetY() + GetHeight()) {
                
                int delta = GET_WHEEL_DELTA_WPARAM(wParam);
                int newOffset = scroll_offset_ - (delta / 3); // Adjust scroll sensitivity
                newOffset = std::max(0, std::min(newOffset, max_scroll_offset_));
                
                if (newOffset != scroll_offset_) {
                    scroll_offset_ = newOffset;
                    return true;
                }
            }
            break;
            
        case WM_LBUTTONDOWN:
            if (show_scrollbar_ && IsPointInScrollbar(xPos, yPos)) {
                scrollbar_dragging_ = true;
                scrollbar_drag_start_y_ = yPos;
                scrollbar_drag_start_offset_ = scroll_offset_;
                return true;
            }
            break;
            
        case WM_LBUTTONUP:
            if (scrollbar_dragging_) {
                scrollbar_dragging_ = false;
                return true;
            }
            break;
            
        case WM_MOUSEMOVE:
            if (scrollbar_dragging_) {
                // Calculate new scroll offset based on drag
                int dragDelta = yPos - scrollbar_drag_start_y_;
                FLOAT scrollRatio = static_cast<FLOAT>(GetHeight()) / 
                    static_cast<FLOAT>(GetHeight() + max_scroll_offset_);
                int offsetDelta = static_cast<int>(dragDelta / scrollRatio);
                
                int newOffset = scrollbar_drag_start_offset_ + offsetDelta;
                newOffset = std::max(0, std::min(newOffset, max_scroll_offset_));
                
                if (newOffset != scroll_offset_) {
                    scroll_offset_ = newOffset;
                    return true;
                }
            }
            break;
    }
    
    // Handle messages for children
    for (auto& child : children_) {
        if (child->HandleMessage(msg, wParam, lParam)) {
            return true;
        }
    }
    
    return UIControl::HandleMessage(msg, wParam, lParam);
}

void ScrollView::AddChild(std::unique_ptr<UIControl> child) {
    children_.push_back(std::move(child));
    UpdateScrollLimits();
}

void ScrollView::RemoveChild(UIControl* child) {
    auto it = std::find_if(children_.begin(), children_.end(),
        [child](const std::unique_ptr<UIControl>& ptr) {
            return ptr.get() == child;
        });
    
    if (it != children_.end()) {
        children_.erase(it);
        UpdateScrollLimits();
    }
}

void ScrollView::ClearChildren() {
    children_.clear();
    UpdateScrollLimits();
}

void ScrollView::SetScrollOffset(int offset) {
    scroll_offset_ = std::max(0, std::min(offset, max_scroll_offset_));
}

int ScrollView::GetScrollOffset() const {
    return scroll_offset_;
}

void ScrollView::SetScrollEnabled(bool enabled) {
    scroll_enabled_ = enabled;
}

bool ScrollView::IsScrollEnabled() const {
    return scroll_enabled_;
}

void ScrollView::UpdateScrollLimits() {
    // Calculate the total height of all children to determine max scroll
    int totalHeight = 0;
    for (const auto& child : children_) {
        totalHeight = std::max(totalHeight, child->GetY() + child->GetHeight());
    }
    
    max_scroll_offset_ = std::max(0, totalHeight - GetHeight());
    scroll_offset_ = std::min(scroll_offset_, max_scroll_offset_);
}

bool ScrollView::IsPointInScrollbar(int x, int y) const {
    if (!show_scrollbar_ || max_scroll_offset_ <= 0) return false;
    
    // Check if point is in scrollbar area (rightmost 12 pixels)
    return x >= GetX() + GetWidth() - 12 && x <= GetX() + GetWidth() &&
           y >= GetY() && y <= GetY() + GetHeight();
}

} // namespace cs