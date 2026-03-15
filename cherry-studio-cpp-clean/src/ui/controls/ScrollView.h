#pragma once

#include "UIControl.h"
#include <vector>
#include <memory>

namespace cs {

class ScrollView : public UIControl {
public:
    ScrollView();
    virtual ~ScrollView();
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
    void AddChild(std::unique_ptr<UIControl> child);
    void RemoveChild(UIControl* child);
    void ClearChildren();
    
    void SetScrollOffset(int offset);
    int GetScrollOffset() const;
    
    void SetScrollEnabled(bool enabled);
    bool IsScrollEnabled() const;
    
private:
    std::vector<std::unique_ptr<UIControl>> children_;
    int scroll_offset_;
    bool scroll_enabled_;
    bool show_scrollbar_;
    
    int max_scroll_offset_;
    int scrollbar_pos_;
    bool scrollbar_dragging_;
    int scrollbar_drag_start_y_;
    int scrollbar_drag_start_offset_;
    
    void UpdateScrollLimits();
    void UpdateScrollbar();
    bool IsPointInScrollbar(int x, int y) const;
};

} // namespace cs