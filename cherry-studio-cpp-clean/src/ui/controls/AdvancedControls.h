#pragma once

#include <windows.h>
#include <d2d1_1.h>
#include <string>
#include <memory>
#include <functional>
#include "UIControl.h"

// 高级UI控件定义

namespace cs {

// 5. CodeHighlight 控件 - 代码语法高亮 + 行号 + 折叠 + 编辑 + 复制
class CodeHighlight : public UIControl {
public:
    using CopyCallback = std::function<void(const std::wstring&)>;
    
    CodeHighlight();
    virtual ~CodeHighlight();
    
    void SetCode(const std::wstring& code);
    void SetLanguage(const std::wstring& language);  // "cpp", "python", "javascript", etc.
    void SetShowLineNumbers(bool show);
    void SetEditable(bool editable);
    void SetFoldable(bool foldable);
    
    void SetCopyCallback(CopyCallback callback);
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
    std::wstring GetCode() const;
    
private:
    std::wstring code_;
    std::wstring language_;
    bool show_line_numbers_;
    bool editable_;
    bool foldable_;
    bool folded_;
    
    CopyCallback copy_callback_;
    
    ID2D1SolidColorBrush* bg_brush_;
    ID2D1SolidColorBrush* line_number_brush_;
    ID2D1SolidColorBrush* keyword_brush_;
    ID2D1SolidColorBrush* string_brush_;
    ID2D1SolidColorBrush* comment_brush_;
    ID2D1SolidColorBrush* number_brush_;
    ID2D1SolidColorBrush* normal_brush_;
    
    std::vector<std::wstring> lines_;
    float line_height_;
    
    void SyntaxHighlight();
    void RenderLineNumbers(ID2D1HwndRenderTarget* rt, float x, float y);
    void RenderCode(ID2D1HwndRenderTarget* rt, float x, float y);
    void RenderFoldButton(ID2D1HwndRenderTarget* rt, float x, float y);
};

// 6. TreeView 控件 - 分类树控件
class TreeView : public UIControl {
public:
    using ItemSelectedCallback = std::function<void(const std::wstring&)>;
    
    struct TreeItem {
        std::wstring id;
        std::wstring text;
        std::wstring icon;  // Icon path or identifier
        std::vector<std::unique_ptr<TreeItem>> children;
        bool expanded;
        bool selected;
        
        TreeItem(const std::wstring& id, const std::wstring& text) 
            : id(id), text(text), expanded(false), selected(false) {}
    };
    
    TreeView();
    virtual ~TreeView();
    
    void AddItem(std::unique_ptr<TreeItem> item);
    void ClearItems();
    void SetItemSelectedListener(ItemSelectedCallback callback);
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
private:
    std::vector<std::unique_ptr<TreeItem>> root_items_;
    ItemSelectedCallback selection_callback_;
    
    ID2D1SolidColorBrush* bg_brush_;
    ID2D1SolidColorBrush* text_brush_;
    ID2D1SolidColorBrush* selected_brush_;
    
    float item_height_;
    float indent_size_;
    
    void RenderItem(ID2D1HwndRenderTarget* rt, TreeItem* item, float& y, float indent);
    TreeItem* FindItemUnderPoint(int x, int y);
};

// 7. TabView 控件 - 选项卡（支持多 Tab）
class TabView : public UIControl {
public:
    using TabChangedCallback = std::function<void(int)>;
    
    struct TabItem {
        std::wstring id;
        std::wstring title;
        std::unique_ptr<UIControl> content;  // Tab content control
        bool closable;
        
        TabItem(const std::wstring& id, const std::wstring& title, 
                std::unique_ptr<UIControl> content, bool closable = false)
            : id(id), title(title), content(std::move(content)), closable(closable) {}
    };
    
    TabView();
    virtual ~TabView();
    
    void AddTab(std::unique_ptr<TabItem> tab);
    void RemoveTab(const std::wstring& tabId);
    void SelectTab(int index);
    void SelectTab(const std::wstring& tabId);
    int GetSelectedIndex() const;
    
    void SetTabChangedCallback(TabChangedCallback callback);
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
private:
    std::vector<std::unique_ptr<TabItem>> tabs_;
    int selected_index_;
    TabChangedCallback tab_changed_callback_;
    
    ID2D1SolidColorBrush* tab_header_bg_brush_;
    ID2D1SolidColorBrush* tab_header_selected_brush_;
    ID2D1SolidColorBrush* tab_header_text_brush_;
    ID2D1SolidColorBrush* tab_content_bg_brush_;
    
    float tab_header_height_;
    
    void RenderTabHeaders(ID2D1HwndRenderTarget* rt);
    void RenderTabContent(ID2D1HwndRenderTarget* rt);
};

} // namespace cs