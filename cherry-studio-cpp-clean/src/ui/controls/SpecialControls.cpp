#include "SpecialControls.h"
#include <d2d1_1helper.h>

namespace cs {

// ThinkingBlock implementation
ThinkingBlock::ThinkingBlock() : expanded_(true), state_callback_(nullptr),
                                bg_brush_(nullptr), header_brush_(nullptr),
                                text_brush_(nullptr), expand_icon_brush_(nullptr),
                                header_height_(30.0f), mouse_over_expand_icon_(false) {
}

ThinkingBlock::~ThinkingBlock() {
    if (bg_brush_) bg_brush_->Release();
    if (header_brush_) header_brush_->Release();
    if (text_brush_) text_brush_->Release();
    if (expand_icon_brush_) expand_icon_brush_->Release();
}

void ThinkingBlock::SetThinkingContent(const std::wstring& content) {
    thinking_content_ = content;
}

void ThinkingBlock::SetExpanded(bool expanded) {
    if (expanded_ != expanded) {
        expanded_ = expanded;
        if (state_callback_) {
            state_callback_(expanded_);
        }
    }
}

bool ThinkingBlock::IsExpanded() const {
    return expanded_;
}

void ThinkingBlock::SetStateChangedCallback(StateChangedCallback callback) {
    state_callback_ = callback;
}

void ThinkingBlock::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!renderTarget) return;
    
    // Create brushes if needed
    if (!bg_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.9f, 0.9f, 1.0f, 0.2f), &bg_brush_); // Light blue semi-transparent
    if (!header_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.8f, 0.8f, 1.0f, 0.3f), &header_brush_); // Slightly darker blue
    if (!text_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::DarkBlue), &text_brush_);
    if (!expand_icon_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::DarkBlue), &expand_icon_brush_);
    
    // Draw background
    D2D1_RECT_F rect = D2D1::RectF(x_, y_, x_ + width_, y_ + height_);
    renderTarget->FillRectangle(rect, bg_brush_);
    
    // Draw header
    D2D1_RECT_F headerRect = D2D1::RectF(x_, y_, x_ + width_, y_ + header_height_);
    renderTarget->FillRectangle(headerRect, header_brush_);
    
    // Draw header text
    // In a real implementation, draw "思考过程" or "Thinking Process" text
    
    // Draw expand/collapse icon
    RenderHeader(renderTarget, x_, y_, width_);
    
    // Draw content if expanded
    if (expanded_) {
        RenderContent(renderTarget, x_, y_ + header_height_, width_, height_ - header_height_);
    }
}

bool ThinkingBlock::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    int mouseX = LOWORD(lParam);
    int mouseY = HIWORD(lParam);
    
    // Check if click is on expand icon (right side of header)
    float expandIconX = x_ + width_ - 20.0f;
    if (mouseX >= expandIconX && mouseX < x_ + width_ &&
        mouseY >= y_ && mouseY < y_ + header_height_) {
        SetExpanded(!expanded_);
        return true;
    }
    
    return UIControl::HandleMessage(msg, wParam, lParam);
}

void ThinkingBlock::RenderHeader(ID2D1HwndRenderTarget* rt, float x, float y, float width) {
    // Draw expand/collapse triangle icon
    float iconX = x + width - 15.0f;
    float iconY = y + (header_height_ - 10.0f) / 2.0f;
    
    D2D1_POINT_2F points[3];
    if (expanded_) {
        // Down-pointing triangle (collapsed state)
        points[0] = D2D1::Point2F(iconX, iconY);
        points[1] = D2D1::Point2F(iconX + 10.0f, iconY);
        points[2] = D2D1::Point2F(iconX + 5.0f, iconY + 8.0f);
    } else {
        // Right-pointing triangle (expanded state)
        points[0] = D2D1::Point2F(iconX, iconY);
        points[1] = D2D1::Point2F(iconX + 8.0f, iconY + 5.0f);
        points[2] = D2D1::Point2F(iconX, iconY + 10.0f);
    }
    
    rt->DrawLine(points[0], points[1], expand_icon_brush_);
    rt->DrawLine(points[1], points[2], expand_icon_brush_);
    rt->DrawLine(points[2], points[0], expand_icon_brush_);
}

void ThinkingBlock::RenderContent(ID2D1HwndRenderTarget* rt, float x, float y, float width, float height) {
    // Render the thinking content
    // In a real implementation, this would render the thinking_content_ text
}

// HtmlPreview implementation
HtmlPreview::HtmlPreview() : hwnd_(nullptr), visible_(false) {
}

HtmlPreview::~HtmlPreview() {
    if (visible_) {
        HidePreview();
    }
}

HtmlPreview& HtmlPreview::Instance() {
    static HtmlPreview instance;
    return instance;
}

void HtmlPreview::ShowPreview(const std::wstring& htmlContent, const std::wstring& title) {
    current_html_ = htmlContent;
    
    if (!visible_) {
        // Create window
        const wchar_t CLASS_NAME[] = L"CherryStudioHtmlPreview";
        
        WNDCLASSW wc = {};
        wc.lpfnWndProc = WndProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.lpszClassName = CLASS_NAME;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
        
        RegisterClassW(&wc);
        
        hwnd_ = CreateWindowExW(
            0,
            CLASS_NAME,
            title.empty() ? L"HTML Preview" : title.c_str(),
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
            nullptr,
            nullptr,
            GetModuleHandleW(nullptr),
            nullptr
        );
        
        if (hwnd_) {
            SetWindowLongPtrW(hwnd_, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
            visible_ = true;
            ShowWindow(hwnd_, SW_SHOW);
            UpdateWindow(hwnd_);
        }
    } else {
        // Update existing window content
        // In a real implementation with WebView2, update the content
    }
}

void HtmlPreview::HidePreview() {
    if (hwnd_) {
        DestroyWindow(hwnd_);
        hwnd_ = nullptr;
        visible_ = false;
    }
}

bool HtmlPreview::IsVisible() const {
    return visible_;
}

LRESULT CALLBACK HtmlPreview::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    HtmlPreview* instance = reinterpret_cast<HtmlPreview*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    
    switch (msg) {
        case WM_DESTROY:
            if (instance) {
                instance->visible_ = false;
            }
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// FlowEditor implementation
FlowEditor::FlowEditor() : zoom_(1.0f), offset_x_(0.0f), offset_y_(0.0f),
                         is_dragging_view_(false), is_dragging_node_(false),
                         selected_node_id_(L""), zoom_(1.0f),
                         node_selected_callback_(nullptr), node_changed_callback_(nullptr),
                         bg_brush_(nullptr), node_bg_brush_(nullptr), node_selected_brush_(nullptr),
                         connection_brush_(nullptr), breakpoint_brush_(nullptr) {
}

FlowEditor::~FlowEditor() {
    if (bg_brush_) bg_brush_->Release();
    if (node_bg_brush_) node_bg_brush_->Release();
    if (node_selected_brush_) node_selected_brush_->Release();
    if (connection_brush_) connection_brush_->Release();
    if (breakpoint_brush_) breakpoint_brush_->Release();
}

void FlowEditor::AddNode(std::unique_ptr<FlowNode> node) {
    nodes_.push_back(std::move(node));
    if (node_changed_callback_) {
        node_changed_callback_();
    }
}

void FlowEditor::RemoveNode(const std::wstring& nodeId) {
    auto it = std::find_if(nodes_.begin(), nodes_.end(),
        [&nodeId](const std::unique_ptr<FlowNode>& node) {
            return node->id == nodeId;
        });
    
    if (it != nodes_.end()) {
        // Remove any connections to/from this node
        connections_.erase(
            std::remove_if(connections_.begin(), connections_.end(),
                [&nodeId](const std::unique_ptr<Connection>& conn) {
                    return conn->source_node_id == nodeId || conn->target_node_id == nodeId;
                }),
            connections_.end()
        );
        
        nodes_.erase(it);
        if (selected_node_id_ == nodeId) {
            selected_node_id_ = L"";
        }
        
        if (node_changed_callback_) {
            node_changed_callback_();
        }
    }
}

void FlowEditor::AddConnection(std::unique_ptr<Connection> connection) {
    connections_.push_back(std::move(connection));
    if (node_changed_callback_) {
        node_changed_callback_();
    }
}

void FlowEditor::RemoveConnection(const std::wstring& connectionId) {
    connections_.erase(
        std::remove_if(connections_.begin(), connections_.end(),
            [&connectionId](const std::unique_ptr<Connection>& conn) {
                return conn->id == connectionId;
            }),
        connections_.end()
    );
    if (node_changed_callback_) {
        node_changed_callback_();
    }
}

void FlowEditor::Clear() {
    nodes_.clear();
    connections_.clear();
    selected_node_id_ = L"";
    if (node_changed_callback_) {
        node_changed_callback_();
    }
}

void FlowEditor::SetNodeSelectedCallback(NodeSelectedCallback callback) {
    node_selected_callback_ = callback;
}

void FlowEditor::SetNodeChangedCallback(NodeChangedCallback callback) {
    node_changed_callback_ = callback;
}

void FlowEditor::Render(ID2D1HwndRenderTarget* renderTarget) {
    if (!renderTarget) return;
    
    // Create brushes if needed
    if (!bg_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.1f, 0.1f, 0.1f, 1.0f), &bg_brush_);
    if (!node_bg_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.2f, 0.2f, 0.3f, 1.0f), &node_bg_brush_);
    if (!node_selected_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.3f, 0.3f, 0.5f, 1.0f), &node_selected_brush_);
    if (!connection_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.7f, 0.7f, 0.8f, 1.0f), &connection_brush_);
    if (!breakpoint_brush_) renderTarget->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Red), &breakpoint_brush_);
    
    // Draw background grid
    D2D1_RECT_F rect = D2D1::RectF(x_, y_, x_ + width_, y_ + height_);
    renderTarget->FillRectangle(rect, bg_brush_);
    
    // Render connections first (so they appear under nodes)
    RenderConnections(renderTarget);
    
    // Render nodes
    RenderNodes(renderTarget);
}

bool FlowEditor::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    int mouseX = LOWORD(lParam);
    int mouseY = HIWORD(lParam);
    
    switch (msg) {
        case WM_LBUTTONDOWN:
            // Check if clicked on a node
            FlowNode* clickedNode = FindNodeAt(mouseX, mouseY);
            if (clickedNode) {
                // Select the node
                selected_node_id_ = clickedNode->id;
                is_dragging_node_ = true;
                drag_node_id_ = clickedNode->id;
                
                if (node_selected_callback_) {
                    node_selected_callback_(clickedNode->id);
                }
                return true;
            } else {
                // Clicked on canvas - start panning
                is_dragging_view_ = true;
                drag_start_x_ = mouseX;
                drag_start_y_ = mouseY;
                drag_start_offset_x_ = offset_x_;
                drag_start_offset_y_ = offset_y_;
            }
            break;
            
        case WM_MOUSEMOVE:
            if (is_dragging_node_) {
                // Move the selected node
                FlowNode* node = FindNodeById(drag_node_id_);
                if (node) {
                    // Calculate new position based on mouse movement
                    // Adjust for zoom and offset
                    node->x += (mouseX - drag_start_x_) / zoom_;
                    node->y += (mouseY - drag_start_y_) / zoom_;
                    drag_start_x_ = mouseX;
                    drag_start_y_ = mouseY;
                    
                    if (node_changed_callback_) {
                        node_changed_callback_();
                    }
                    return true;
                }
            } else if (is_dragging_view_) {
                // Pan the view
                offset_x_ = drag_start_offset_x_ + (mouseX - drag_start_x_) / zoom_;
                offset_y_ = drag_start_offset_y_ + (mouseY - drag_start_y_) / zoom_;
                return true;
            }
            break;
            
        case WM_LBUTTONUP:
            if (is_dragging_node_) {
                is_dragging_node_ = false;
                drag_node_id_ = L"";
                return true;
            } else if (is_dragging_view_) {
                is_dragging_view_ = false;
                return true;
            }
            break;
            
        case WM_MOUSEWHEEL:
            // Zoom in/out
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            float zoomFactor = (delta > 0) ? 1.1f : 0.9f;
            zoom_ *= zoomFactor;
            // Limit zoom range
            zoom_ = std::max(0.2f, std::min(4.0f, zoom_));
            return true;
    }
    
    return UIControl::HandleMessage(msg, wParam, lParam);
}

void FlowEditor::RenderNodes(ID2D1HwndRenderTarget* rt) {
    for (auto& node : nodes_) {
        D2D1_COLOR_F nodeColor = node->selected ? 
            D2D1::ColorF(D2D1::ColorF::LightBlue) : 
            D2D1::ColorF(D2D1::ColorF::LightGray);
            
        ID2D1SolidColorBrush* brush;
        rt->CreateSolidColorBrush(nodeColor, &brush);
        
        // Calculate screen position based on zoom and offset
        float screenX = x_ + (node->x + offset_x_) * zoom_;
        float screenY = y_ + (node->y + offset_y_) * zoom_;
        float screenW = node->width * zoom_;
        float screenH = node->height * zoom_;
        
        D2D1_RECT_F nodeRect = D2D1::RectF(screenX, screenY, screenX + screenW, screenY + screenH);
        rt->FillRectangle(nodeRect, brush);
        
        rt->DrawRectangle(nodeRect, node_bg_brush_);
        
        // Draw node name
        // In a real implementation, draw the node name text
        
        // Draw breakpoint if set
        if (node->breakpoint) {
            D2D1_ELLIPSE breakpointEllipse = D2D1::Ellipse(
                D2D1::Point2F(screenX + 5, screenY + 5),
                4.0f, 4.0f
            );
            rt->FillEllipse(breakpointEllipse, breakpoint_brush_);
        }
        
        brush->Release();
    }
}

void FlowEditor::RenderConnections(ID2D1HwndRenderTarget* rt) {
    for (auto& conn : connections_) {
        // Find source and target nodes
        FlowNode* sourceNode = nullptr;
        FlowNode* targetNode = nullptr;
        
        for (auto& node : nodes_) {
            if (node->id == conn->source_node_id) sourceNode = node.get();
            if (node->id == conn->target_node_id) targetNode = node.get();
        }
        
        if (sourceNode && targetNode) {
            // Calculate screen positions
            float srcX = x_ + (sourceNode->x + offset_x_ + sourceNode->width) * zoom_;
            float srcY = y_ + (sourceNode->y + offset_y_ + sourceNode->height/2.0f) * zoom_;
            float tgtX = x_ + (targetNode->x + offset_x_) * zoom_;
            float tgtY = y_ + (targetNode->y + offset_y_ + targetNode->height/2.0f) * zoom_;
            
            // Draw bezier curve connection
            rt->DrawLine(
                D2D1::Point2F(srcX, srcY),
                D2D1::Point2F(tgtX, tgtY),
                connection_brush_,
                2.0f
            );
        }
    }
}

FlowEditor::FlowNode* FlowEditor::FindNodeAt(int x, int y) {
    // Find nodes in reverse order (top most drawn last)
    for (auto it = nodes_.rbegin(); it != nodes_.rend(); ++it) {
        FlowNode* node = it->get();
        
        // Calculate screen bounds
        float screenX = this->x_ + (node->x + offset_x_) * zoom_;
        float screenY = this->y_ + (node->y + offset_y_) * zoom_;
        float screenW = node->width * zoom_;
        float screenH = node->height * zoom_;
        
        if (x >= screenX && x < screenX + screenW &&
            y >= screenY && y < screenY + screenH) {
            return node;
        }
    }
    return nullptr;
}

FlowEditor::FlowNode* FlowEditor::FindNodeById(const std::wstring& id) {
    for (auto& node : nodes_) {
        if (node->id == id) {
            return node.get();
        }
    }
    return nullptr;
}

void FlowEditor::UpdateNodePositions() {
    // In a real implementation, this would update the visual positions of all nodes
}

} // namespace cs