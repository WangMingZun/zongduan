#include "ListView.h"
#include "Renderer.h"
#include "Theme.h"

namespace cs {

ListView::ListView() 
    : ScrollView(), multi_select_(false), item_height_(30) {
    SetScrollEnabled(true);
}

ListView::~ListView() {
}

void ListView::Render(ID2D1HwndRenderTarget* renderTarget) {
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
    
    const auto& themeColors = Theme::Instance().GetColors();
    
    // Draw items
    for (size_t i = 0; i < items_.size(); ++i) {
        int itemY = GetY() + static_cast<int>(i) * item_height_ - GetScrollOffset();
        
        // Only draw items that are visible
        if (itemY + item_height_ > GetY() && itemY < GetY() + GetHeight()) {
            // Draw item background if selected
            if (std::find(selected_indices_.begin(), selected_indices_.end(), static_cast<int>(i)) != selected_indices_.end()) {
                D2D1_RECT_F bgRect = D2D1::RectF(
                    static_cast<FLOAT>(GetX()),
                    static_cast<FLOAT>(itemY),
                    static_cast<FLOAT>(GetX() + GetWidth()),
                    static_cast<FLOAT>(itemY + item_height_)
                );
                
                ID2D1SolidColorBrush* bgBrush = nullptr;
                renderTarget->CreateSolidColorBrush(D2D1::ColorF(0.2f, 0.4f, 0.8f, 0.3f), &bgBrush);
                if (bgBrush) {
                    renderTarget->FillRectangle(&bgRect, bgBrush);
                    bgBrush->Release();
                }
            }
            
            // Draw item text
            IDWriteTextFormat* textFormat = nullptr;
            Renderer::Instance().GetDWriteFactory()->CreateTextFormat(
                L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                14.0f, L"en-US", &textFormat
            );
            
            if (textFormat) {
                ID2D1SolidColorBrush* textBrush = nullptr;
                renderTarget->CreateSolidColorBrush(themeColors.text_primary, &textBrush);
                
                if (textBrush) {
                    D2D1_RECT_F textRect = D2D1::RectF(
                        static_cast<FLOAT>(GetX() + 10),  // Add left padding
                        static_cast<FLOAT>(itemY + 5),
                        static_cast<FLOAT>(GetX() + GetWidth() - 10),
                        static_cast<FLOAT>(itemY + item_height_ - 5)
                    );
                    
                    renderTarget->DrawTextW(
                        items_[i].text.c_str(),
                        static_cast<UINT32>(items_[i].text.length()),
                        textFormat,
                        textRect,
                        textBrush
                    );
                    
                    textBrush->Release();
                }
                
                textFormat->Release();
            }
        }
    }
    
    renderTarget->PopLayer();
}

bool ListView::HandleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_LBUTTONDOWN:
        {
            int xPos = GET_X_LPARAM(lParam);
            int yPos = GET_Y_LPARAM(lParam);
            
            if (xPos >= GetX() && xPos <= GetX() + GetWidth() &&
                yPos >= GetY() && yPos <= GetY() + GetHeight()) {
                
                int itemIndex = GetItemIndexAt(xPos, yPos);
                if (itemIndex >= 0 && itemIndex < static_cast<int>(items_.size())) {
                    UpdateSelection(itemIndex);
                    
                    if (item_callback_) {
                        item_callback_(itemIndex);
                    }
                    
                    return true;
                }
            }
            break;
        }
    }
    
    return ScrollView::HandleMessage(msg, wParam, lParam);
}

void ListView::AddItem(const ListViewItem& item) {
    items_.push_back(item);
    // Update child controls if needed in a real implementation
}

void ListView::RemoveItem(int index) {
    if (index >= 0 && index < static_cast<int>(items_.size())) {
        items_.erase(items_.begin() + index);
        
        // Update selection indices
        for (auto it = selected_indices_.begin(); it != selected_indices_.end();) {
            if (*it == index) {
                it = selected_indices_.erase(it);
            } else if (*it > index) {
                (*it)--;
                ++it;
            } else {
                ++it;
            }
        }
    }
}

void ListView::ClearItems() {
    items_.clear();
    selected_indices_.clear();
}

int ListView::GetItemCount() const {
    return static_cast<int>(items_.size());
}

ListViewItem& ListView::GetItem(int index) {
    return items_.at(index);
}

const ListViewItem& ListView::GetItem(int index) const {
    return items_.at(index);
}

void ListView::SetItemCallback(ItemCallback callback) {
    item_callback_ = std::move(callback);
}

void ListView::SetMultiSelect(bool multiSelect) {
    multi_select_ = multiSelect;
}

bool ListView::IsMultiSelect() const {
    return multi_select_;
}

std::vector<int> ListView::GetSelectedIndices() const {
    return selected_indices_;
}

int ListView::GetFirstSelectedIndex() const {
    return selected_indices_.empty() ? -1 : selected_indices_[0];
}

void ListView::SetItemHeight(int height) {
    item_height_ = height;
}

int ListView::GetItemHeight() const {
    return item_height_;
}

int ListView::GetItemIndexAt(int x, int y) const {
    int relativeY = y - GetY() + GetScrollOffset();
    int index = relativeY / item_height_;
    
    if (index >= 0 && index < static_cast<int>(items_.size())) {
        return index;
    }
    
    return -1;
}

void ListView::SelectItem(int index, bool selected) {
    if (index < 0 || index >= static_cast<int>(items_.size())) return;
    
    if (selected) {
        if (std::find(selected_indices_.begin(), selected_indices_.end(), index) == selected_indices_.end()) {
            if (!multi_select_) {
                selected_indices_.clear();
            }
            selected_indices_.push_back(index);
        }
    } else {
        auto it = std::find(selected_indices_.begin(), selected_indices_.end(), index);
        if (it != selected_indices_.end()) {
            selected_indices_.erase(it);
        }
    }
    
    items_[index].selected = selected;
}

void ListView::UpdateSelection(int index) {
    bool ctrlPressed = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
    
    if (!multi_select_ || !ctrlPressed) {
        // Single selection mode or no Ctrl pressed - clear other selections
        for (int i = 0; i < static_cast<int>(items_.size()); ++i) {
            items_[i].selected = (i == index);
        }
        selected_indices_.clear();
        selected_indices_.push_back(index);
    } else {
        // Multi-select with Ctrl - toggle selection
        auto it = std::find(selected_indices_.begin(), selected_indices_.end(), index);
        bool currentlySelected = (it != selected_indices_.end());
        
        SelectItem(index, !currentlySelected);
    }
}

} // namespace cs