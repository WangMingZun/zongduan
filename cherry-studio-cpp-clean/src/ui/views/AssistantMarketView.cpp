#include "AssistantMarketView.h"
#include "../controls/Button.h"
#include "../controls/TextInput.h"
#include "../controls/ScrollView.h"
#include "../controls/ListView.h"
#include "../Renderer.h"
#include "../Theme.h"
#include "infrastructure/Logger.h"

namespace cs {

AssistantMarketView::AssistantMarketView() : visible_(false) {
}

AssistantMarketView::~AssistantMarketView() {
}

AssistantMarketView& AssistantMarketView::Instance() {
    static AssistantMarketView instance;
    return instance;
}

bool AssistantMarketView::Initialize() {
    CS_LOG_INFO("AssistantMarketView", "Initializing assistant market view");
    
    CreateUI();
    PopulateAssistants();
    
    CS_LOG_INFO("AssistantMarketView", "Assistant market view initialized successfully");
    return true;
}

void AssistantMarketView::Render() {
    if (!visible_) return;
    
    auto& renderer = Renderer::Instance();
    auto* rt = renderer.GetRenderTarget();
    
    if (rt) {
        renderer.BeginDraw();
        
        // Clear with theme background color
        const auto& themeColors = Theme::Instance().GetColors();
        renderer.Clear(themeColors.window_bg);
        
        // Render UI controls
        if (mainContainer_) {
            mainContainer_->Render(rt);
        }
        
        renderer.EndDraw();
    }
}

void AssistantMarketView::Update(float deltaTime) {
    // Update animations, check for changes, etc.
}

void AssistantMarketView::SetVisible(bool visible) {
    visible_ = visible;
}

bool AssistantMarketView::IsVisible() const {
    return visible_;
}

void AssistantMarketView::LoadAssistants() {
    // In a real implementation, this would load from resources or database
    // For now, we'll just populate with some sample data
    PopulateAssistants();
}

void AssistantMarketView::FilterAssistants(const std::wstring& category) {
    filteredAssistants_.clear();
    
    for (const auto& assistant : allAssistants_) {
        if (category.empty() || assistant.category == category) {
            filteredAssistants_.push_back(assistant);
        }
    }
    
    // In a real implementation, this would update the UI
    CS_LOG_DEBUG("AssistantMarketView", "Filtered assistants by category: %ls", category.c_str());
}

void AssistantMarketView::SearchAssistants(const std::wstring& query) {
    filteredAssistants_.clear();
    
    for (const auto& assistant : allAssistants_) {
        if (query.empty() || 
            assistant.name.find(query) != std::wstring::npos ||
            assistant.description.find(query) != std::wstring::npos) {
            filteredAssistants_.push_back(assistant);
        }
    }
    
    // In a real implementation, this would update the UI
    CS_LOG_DEBUG("AssistantMarketView", "Searched assistants with query: %ls", query.c_str());
}

void AssistantMarketView::SetOnAssistantSelected(std::function<void(const AssistantItem&)> callback) {
    onAssistantSelected_ = std::move(callback);
}

void AssistantMarketView::CreateUI() {
    // Create the main container
    mainContainer_ = std::make_unique<UIControl>();
    mainContainer_->SetBounds(0, 0, 1000, 700);
    
    // Create search input
    searchInput_ = std::make_unique<TextInput>();
    searchInput_->SetBounds(20, 20, 400, 30);
    searchInput_->SetPlaceholderText(L"Search assistants...");
    
    // Create scroll view for assistants
    assistantsScrollView_ = std::make_unique<ScrollView>();
    assistantsScrollView_->SetBounds(20, 60, 960, 620);
    
    // In a real implementation, we would create UI controls for each assistant
    CS_LOG_DEBUG("AssistantMarketView", "UI created for assistant market");
}

void AssistantMarketView::PopulateAssistants() {
    // Sample assistant data - in a real implementation, this would come from resources
    allAssistants_.clear();
    
    // Programming assistants
    allAssistants_.push_back({
        L"programming_assistant", 
        L"Code Helper", 
        L"Expert in multiple programming languages and frameworks", 
        L"Programming", 
        L"", 
        L"You are a helpful programming assistant...",
        L"gpt-4o"
    });
    
    allAssistants_.push_back({
        L"python_expert", 
        L"Python Expert", 
        L"Specialized in Python programming, data science, and automation", 
        L"Programming", 
        L"", 
        L"You are a Python expert specializing in...",
        L"gpt-4o-mini"
    });
    
    // Writing assistants
    allAssistants_.push_back({
        L"writing_assistant", 
        L"Writing Assistant", 
        L"Helps with writing, editing, and content creation", 
        L"Writing", 
        L"", 
        L"You are a writing assistant that helps with...",
        L"gpt-4o"
    });
    
    allAssistants_.push_back({
        L"copywriter", 
        L"Copywriter", 
        L"Specialized in marketing copy and promotional content", 
        L"Writing", 
        L"", 
        L"You are a professional copywriter...",
        L"claude-sonnet-4-5"
    });
    
    // Research assistants
    allAssistants_.push_back({
        L"research_assistant", 
        L"Research Assistant", 
        L"Helps with academic research, fact checking, and information synthesis", 
        L"Research", 
        L"", 
        L"You are a research assistant specialized in...",
        L"gpt-4-turbo"
    });
    
    filteredAssistants_ = allAssistants_;
    
    CS_LOG_DEBUG("AssistantMarketView", "Loaded %d assistants", allAssistants_.size());
}

void AssistantMarketView::OnAssistantClicked(const AssistantItem& assistant) {
    if (onAssistantSelected_) {
        onAssistantSelected_(assistant);
    }
    
    CS_LOG_DEBUG("AssistantMarketView", "Assistant selected: %ls", assistant.name.c_str());
}

void AssistantMarketView::UpdateLayout() {
    // Update positions and sizes of UI elements when window is resized
    // This would be called when the parent window changes size
}

} // namespace cs