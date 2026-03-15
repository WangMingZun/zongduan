#pragma once

#include "UIFramework.h"
#include "MainWindow.h"
#include "Renderer.h"
#include "Theme.h"
#include "../controls/BasicControls.h"
#include "../controls/AdvancedControls.h"
#include "../controls/SpecialControls.h"
#include "../controls/RenderingControls.h"
#include <vector>
#include <memory>

namespace cs {

class UIWhiteboard {
public:
    static UIWhiteboard& Instance();
    
    bool Initialize();
    void Render();
    void Update(float deltaTime);
    
    // Add controls to the whiteboard
    void AddControl(std::unique_ptr<UIControl> control);
    void RemoveControl(const std::wstring& controlId);
    
    // Whiteboard-specific operations
    void Clear();
    void SetBackgroundColor(D2D1_COLOR_F color);
    void Zoom(float factor);
    void Pan(float dx, float dy);
    
    // UI event handling
    bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam);
    
    ~UIWhiteboard();

private:
    UIWhiteboard();
    
    std::vector<std::unique_ptr<UIControl>> controls_;
    D2D1_COLOR_F background_color_;
    float zoom_;
    float pan_x_, pan_y_;
    
    // UI Controls for demonstration
    std::unique_ptr<Avatar> demo_avatar_;
    std::unique_ptr<Tag> demo_tag_;
    std::unique_ptr<Toggle> demo_toggle_;
    std::unique_ptr<Slider> demo_slider_;
    std::unique_ptr<CodeHighlight> demo_code_highlight_;
    std::unique_ptr<TreeView> demo_tree_view_;
    std::unique_ptr<TabView> demo_tab_view_;
    std::unique_ptr<ThinkingBlock> demo_thinking_block_;
    std::unique_ptr<FlowEditor> demo_flow_editor_;
    std::unique_ptr<Terminal> demo_terminal_;
    std::unique_ptr<MarkdownRenderer> demo_markdown_renderer_;
    
    void CreateDemoControls();
    void LayoutDemoControls();
};

} // namespace cs