#include "UIWhiteboard.h"
#include <d2d1_1helper.h>

namespace cs {

UIWhiteboard::UIWhiteboard() : background_color_(D2D1::ColorF(D2D1::ColorF::WhiteSmoke)),
                              zoom_(1.0f), pan_x_(0.0f), pan_y_(0.0f) {
}

UIWhiteboard::~UIWhiteboard() {
}

UIWhiteboard& UIWhiteboard::Instance() {
    static UIWhiteboard instance;
    return instance;
}

bool UIWhiteboard::Initialize() {
    CreateDemoControls();
    LayoutDemoControls();
    return true;
}

void UIWhiteboard::Render() {
    auto& renderer = Renderer::Instance();
    auto* rt = renderer.GetRenderTarget();
    
    if (!rt) return;
    
    renderer.BeginDraw();
    renderer.Clear(background_color_);
    
    // Apply zoom and pan transformations
    D2D1::Matrix3x2F translation = D2D1::Matrix3x2F::Translation(pan_x_, pan_y_);
    D2D1::Matrix3x2F scale = D2D1::Matrix3x2F::Scale(zoom_, zoom_);
    D2D1::Matrix3x2F transform = scale * translation;
    
    rt->SetTransform(transform);
    
    // Render all controls
    for (auto& control : controls_) {
        control->Render(rt);
    }
    
    // Render demo controls
    if (demo_avatar_) demo_avatar_->Render(rt);
    if (demo_tag_) demo_tag_->Render(rt);
    if (demo_toggle_) demo_toggle_->Render(rt);
    if (demo_slider_) demo_slider_->Render(rt);
    if (demo_code_highlight_) demo_code_highlight_->Render(rt);
    if (demo_tree_view_) demo_tree_view_->Render(rt);
    if (demo_tab_view_) demo_tab_view_->Render(rt);
    if (demo_thinking_block_) demo_thinking_block_->Render(rt);
    if (demo_flow_editor_) demo_flow_editor_->Render(rt);
    if (demo_terminal_) demo_terminal_->Render(rt);
    if (demo_markdown_renderer_) demo_markdown_renderer_->Render(rt);
    
    rt->SetTransform(D2D1::Matrix3x2F::Identity());
    
    renderer.EndDraw();
}

void UIWhiteboard::Update(float deltaTime) {
    // Update any animations or dynamic content
}

void UIWhiteboard::AddControl(std::unique_ptr<UIControl> control) {
    controls_.push_back(std::move(control));
}

void UIWhiteboard::RemoveControl(const std::wstring& controlId) {
    // In a real implementation, we would find and remove the control by ID
    // This is a simplified version
}

void UIWhiteboard::Clear() {
    controls_.clear();
    CreateDemoControls();
    LayoutDemoControls();
}

void UIWhiteboard::SetBackgroundColor(D2D1_COLOR_F color) {
    background_color_ = color;
}

void UIWhiteboard::Zoom(float factor) {
    zoom_ = std::max(0.1f, std::min(5.0f, zoom_ * factor));
}

void UIWhiteboard::Pan(float dx, float dy) {
    pan_x_ += dx;
    pan_y_ += dy;
}

bool UIWhiteboard::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    // Handle zoom with mouse wheel
    if (msg == WM_MOUSEWHEEL) {
        int delta = GET_WHEEL_DELTA_WPARAM(wParam);
        float zoomFactor = (delta > 0) ? 1.1f : 0.9f;
        Zoom(zoomFactor);
        return true;
    }
    
    // Handle pan with middle mouse button
    if (msg == WM_MBUTTONDOWN) {
        // Start pan operation
        return true;
    }
    
    // Pass message to controls
    for (auto& control : controls_) {
        if (control->HandleMessage(msg, wParam, lParam)) {
            return true;
        }
    }
    
    // Handle demo controls
    if (demo_avatar_ && demo_avatar_->HandleMessage(msg, wParam, lParam)) return true;
    if (demo_tag_ && demo_tag_->HandleMessage(msg, wParam, lParam)) return true;
    if (demo_toggle_ && demo_toggle_->HandleMessage(msg, wParam, lParam)) return true;
    if (demo_slider_ && demo_slider_->HandleMessage(msg, wParam, lParam)) return true;
    if (demo_code_highlight_ && demo_code_highlight_->HandleMessage(msg, wParam, lParam)) return true;
    if (demo_tree_view_ && demo_tree_view_->HandleMessage(msg, wParam, lParam)) return true;
    if (demo_tab_view_ && demo_tab_view_->HandleMessage(msg, wParam, lParam)) return true;
    if (demo_thinking_block_ && demo_thinking_block_->HandleMessage(msg, wParam, lParam)) return true;
    if (demo_flow_editor_ && demo_flow_editor_->HandleMessage(msg, wParam, lParam)) return true;
    if (demo_terminal_ && demo_terminal_->HandleMessage(msg, wParam, lParam)) return true;
    if (demo_markdown_renderer_ && demo_markdown_renderer_->HandleMessage(msg, wParam, lParam)) return true;
    
    return false;
}

void UIWhiteboard::CreateDemoControls() {
    // Create a demo avatar
    demo_avatar_ = std::make_unique<Avatar>();
    demo_avatar_->SetSize(48);
    demo_avatar_->SetText(L"CS");
    demo_avatar_->SetPosition(20, 20);
    demo_avatar_->SetSize(48);
    
    // Create a demo tag
    demo_tag_ = std::make_unique<Tag>();
    demo_tag_->SetText(L"Demo");
    demo_tag_->SetColor(D2D1::ColorF(D2D1::ColorF::White));
    demo_tag_->SetBackgroundColor(D2D1::ColorF(D2D1::ColorF::Blue));
    demo_tag_->SetPosition(80, 20);
    demo_tag_->SetSize(60, 24);
    
    // Create a demo toggle
    demo_toggle_ = std::make_unique<Toggle>();
    demo_toggle_->SetPosition(150, 20);
    demo_toggle_->SetSize(60, 24);
    demo_toggle_->SetToggleChangedCallback([](bool checked) {
        // Handle toggle change
    });
    
    // Create a demo slider
    demo_slider_ = std::make_unique<Slider>();
    demo_slider_->SetPosition(220, 20);
    demo_slider_->SetSize(120, 24);
    demo_slider_->SetValue(0.5f);
    demo_slider_->SetRange(0.0f, 1.0f);
    demo_slider_->SetValueChangedCallback([](float value) {
        // Handle slider change
    });
    
    // Create a demo code highlight control
    demo_code_highlight_ = std::make_unique<CodeHighlight>();
    demo_code_highlight_->SetPosition(20, 70);
    demo_code_highlight_->SetSize(400, 150);
    demo_code_highlight_->SetCode(L"// This is a demo code block\nint main() {\n    return 0;\n}");
    demo_code_highlight_->SetLanguage(L"C++");
    demo_code_highlight_->SetShowLineNumbers(true);
    demo_code_highlight_->SetFoldable(true);
    
    // Create a demo tree view
    demo_tree_view_ = std::make_unique<TreeView>();
    demo_tree_view_->SetPosition(20, 240);
    demo_tree_view_->SetSize(200, 200);
    demo_tree_view_->SetItemSelectedListener([](const std::wstring& id) {
        // Handle item selection
    });
    
    // Create a demo tab view
    demo_tab_view_ = std::make_unique<TabView>();
    demo_tab_view_->SetPosition(240, 240);
    demo_tab_view_->SetSize(300, 200);
    demo_tab_view_->SetTabChangedCallback([](int index) {
        // Handle tab change
    });
    
    // Create a demo thinking block
    demo_thinking_block_ = std::make_unique<ThinkingBlock>();
    demo_thinking_block_->SetPosition(20, 460);
    demo_thinking_block_->SetSize(500, 120);
    demo_thinking_block_->SetThinkingContent(L"This is a demo thinking block showing the internal thought process of an AI model.");
    demo_thinking_block_->SetStateChangedCallback([](bool expanded) {
        // Handle state change
    });
    
    // Create a demo flow editor
    demo_flow_editor_ = std::make_unique<FlowEditor>();
    demo_flow_editor_->SetPosition(20, 600);
    demo_flow_editor_->SetSize(500, 200);
    demo_flow_editor_->SetNodeSelectedCallback([](const std::wstring& nodeId) {
        // Handle node selection
    });
    demo_flow_editor_->SetNodeChangedCallback([]() {
        // Handle node change
    });
    
    // Create a demo terminal
    demo_terminal_ = std::make_unique<Terminal>();
    demo_terminal_->SetPosition(550, 70);
    demo_terminal_->SetSize(400, 200);
    demo_terminal_->WriteOutput(L"Cherry Studio C++ Terminal Demo");
    demo_terminal_->WriteOutput(L"Type commands here...");
    
    // Create a demo markdown renderer
    demo_markdown_renderer_ = std::make_unique<MarkdownRenderer>();
    demo_markdown_renderer_->SetPosition(550, 290);
    demo_markdown_renderer_->SetSize(400, 300);
    demo_markdown_renderer_->SetText(L"# Demo Markdown\n\nThis is a **bold** text and *italic* text.\n\n- List item 1\n- List item 2\n\n```cpp\n// Code block\nint x = 42;\n```\n\n> This is a quote block");
    demo_markdown_renderer_->SetSize(400, 300);
    
    // Layout demo controls
    LayoutDemoControls();
}

void UIWhiteboard::LayoutDemoControls() {
    // All controls are already positioned in CreateDemoControls()
    // This function can be used for responsive layouts if needed
}

} // namespace cs