#pragma once

#include <string>
#include <memory>
#include <vector>
#undef function
#include <functional>

// forward declarations for controls used by this view
namespace cs { class UIControl; class ScrollView; class TextInput; }

namespace cs {

struct AssistantItem {
    std::wstring id;
    std::wstring name;
    std::wstring description;
    std::wstring category;
    std::wstring iconPath;
    std::wstring systemPrompt;
    std::wstring modelId;
};

class AssistantMarketView {
public:
    static AssistantMarketView& Instance();
    
    bool Initialize();
    void Render();
    void Update(float deltaTime);
    
    void SetVisible(bool visible);
    bool IsVisible() const;
    
    void LoadAssistants();
    void FilterAssistants(const std::wstring& category);
    void SearchAssistants(const std::wstring& query);
    
    void SetOnAssistantSelected(std::function<void(const AssistantItem&)> callback);
    
    ~AssistantMarketView();

private:
    AssistantMarketView();
    bool visible_;
    
    std::unique_ptr<UIControl> mainContainer_;
    std::unique_ptr<UIControl> searchControl_;
    std::unique_ptr<UIControl> categoryFilter_;
    std::unique_ptr<ScrollView> assistantsScrollView_;
    std::unique_ptr<TextInput> searchInput_;
    
    std::vector<AssistantItem> allAssistants_;
    std::vector<AssistantItem> filteredAssistants_;
    std::function<void(const AssistantItem&)> onAssistantSelected_;
    
    void CreateUI();
    void PopulateAssistants();
    void OnAssistantClicked(const AssistantItem& assistant);
    void UpdateLayout();
};

} // namespace cs