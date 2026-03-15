#pragma once

#include <windows.h>
#include <d2d1_1.h>
#include <string>
#include <memory>
#include <vector>
#include <functional>
#include "UIControl.h"

// 特殊UI控件定义

namespace cs {

// 8. ThinkingBlock 控件 - 推理思考块（可折叠展开）
class ThinkingBlock : public UIControl {
public:
    using StateChangedCallback = std::function<void(bool)>;  // true = expanded, false = collapsed
    
    ThinkingBlock();
    virtual ~ThinkingBlock();
    
    void SetThinkingContent(const std::wstring& content);
    void SetExpanded(bool expanded);
    bool IsExpanded() const;
    
    void SetStateChangedCallback(StateChangedCallback callback);
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
private:
    std::wstring thinking_content_;
    bool expanded_;
    StateChangedCallback state_callback_;
    
    ID2D1SolidColorBrush* bg_brush_;
    ID2D1SolidColorBrush* header_brush_;
    ID2D1SolidColorBrush* text_brush_;
    ID2D1SolidColorBrush* expand_icon_brush_;
    
    float header_height_;
    bool mouse_over_expand_icon_;
    
    void RenderHeader(ID2D1HwndRenderTarget* rt, float x, float y, float width);
    void RenderContent(ID2D1HwndRenderTarget* rt, float x, float y, float width, float height);
};

// 9. HtmlPreview 控件 - HTML 实时预览（WebView2 弹窗）
class HtmlPreview {
public:
    static HtmlPreview& Instance();
    
    void ShowPreview(const std::wstring& htmlContent, const std::wstring& title = L"HTML Preview");
    void HidePreview();
    bool IsVisible() const;
    
private:
    HtmlPreview();
    ~HtmlPreview();
    
    HWND hwnd_;
    bool visible_;
    std::wstring current_html_;
    
    // WebView2 related members would go here
    // IWebBrowser2* webBrowser_;
    
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
};

// 10. FlowEditor 控件 - 节点式流程编辑器（D2D 画布）
class FlowEditor : public UIControl {
public:
    using NodeSelectedCallback = std::function<void(const std::wstring&)>;
    using NodeChangedCallback = std::function<void()>;
    
    struct FlowNode {
        std::wstring id;
        std::wstring type;  // NodeType as string
        std::wstring name;
        int x, y;  // Position
        int width, height;  // Size
        std::vector<std::wstring> input_ports;
        std::vector<std::wstring> output_ports;
        bool selected;
        bool breakpoint;
        
        FlowNode(const std::wstring& id, const std::wstring& type, const std::wstring& name)
            : id(id), type(type), name(name), x(0), y(0), width(120), height(60), 
              selected(false), breakpoint(false) {}
    };
    
    struct Connection {
        std::wstring id;
        std::wstring source_node_id;
        std::wstring source_port;
        std::wstring target_node_id;
        std::wstring target_port;
        
        Connection(const std::wstring& id, const std::wstring& src_node, const std::wstring& src_port,
                   const std::wstring& tgt_node, const std::wstring& tgt_port)
            : id(id), source_node_id(src_node), source_port(src_port),
              target_node_id(tgt_node), target_port(tgt_port) {}
    };
    
    FlowEditor();
    virtual ~FlowEditor();
    
    void AddNode(std::unique_ptr<FlowNode> node);
    void RemoveNode(const std::wstring& nodeId);
    void AddConnection(std::unique_ptr<Connection> connection);
    void RemoveConnection(const std::wstring& connectionId);
    void Clear();
    
    void SetNodeSelectedCallback(NodeSelectedCallback callback);
    void SetNodeChangedCallback(NodeChangedCallback callback);
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
private:
    std::vector<std::unique_ptr<FlowNode>> nodes_;
    std::vector<std::unique_ptr<Connection>> connections_;
    
    NodeSelectedCallback node_selected_callback_;
    NodeChangedCallback node_changed_callback_;
    
    // View properties
    float zoom_;
    float offset_x_, offset_y_;
    bool is_dragging_view_;
    int drag_start_x_, drag_start_y_;
    float drag_start_offset_x_, drag_start_offset_y_;
    
    // Selection
    std::wstring selected_node_id_;
    bool is_dragging_node_;
    std::wstring drag_node_id_;
    
    ID2D1SolidColorBrush* bg_brush_;
    ID2D1SolidColorBrush* node_bg_brush_;
    ID2D1SolidColorBrush* node_selected_brush_;
    ID2D1SolidColorBrush* connection_brush_;
    ID2D1SolidColorBrush* breakpoint_brush_;
    
    void RenderNodes(ID2D1HwndRenderTarget* rt);
    void RenderConnections(ID2D1HwndRenderTarget* rt);
    FlowNode* FindNodeAt(int x, int y);
    void UpdateNodePositions();
};

} // namespace cs