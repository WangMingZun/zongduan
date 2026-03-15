#pragma once

#include "ScrollView.h"
#include <vector>
#include <functional>

namespace cs {

struct ListViewItem {
    std::wstring text;
    std::wstring subtext;
    int icon_id;  // Index or ID of icon
    bool selected;
    bool expanded;
    
    ListViewItem() : icon_id(0), selected(false), expanded(false) {}
};

class ListView : public ScrollView {
public:
    using ItemCallback = std::function<void(int index)>;
    
    ListView();
    virtual ~ListView();
    
    virtual void Render(ID2D1HwndRenderTarget* renderTarget) override;
    virtual bool HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) override;
    
    void AddItem(const ListViewItem& item);
    void RemoveItem(int index);
    void ClearItems();
    
    int GetItemCount() const;
    ListViewItem& GetItem(int index);
    const ListViewItem& GetItem(int index) const;
    
    void SetItemCallback(ItemCallback callback);
    void SetMultiSelect(bool multiSelect);
    bool IsMultiSelect() const;
    
    std::vector<int> GetSelectedIndices() const;
    int GetFirstSelectedIndex() const;
    
    void SetItemHeight(int height);
    int GetItemHeight() const;
    
private:
    std::vector<ListViewItem> items_;
    ItemCallback item_callback_;
    bool multi_select_;
    std::vector<int> selected_indices_;
    int item_height_;
    
    int GetItemIndexAt(int x, int y) const;
    void SelectItem(int index, bool selected);
    void UpdateSelection(int index);
};

} // namespace cs