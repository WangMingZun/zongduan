#include "KnowledgeBaseView.h"
#include <algorithm> // for std::max
#include "../controls/Button.h"
#include "../controls/TextInput.h"
#include "../controls/ScrollView.h"
#include "../controls/ListView.h"
#include "../Renderer.h"
#include "../Theme.h"
#include "infrastructure/Logger.h"

namespace cs {

KnowledgeBaseView::KnowledgeBaseView() : visible_(false) {
}

KnowledgeBaseView::~KnowledgeBaseView() {
}

KnowledgeBaseView& KnowledgeBaseView::Instance() {
    static KnowledgeBaseView instance;
    return instance;
}

bool KnowledgeBaseView::Initialize() {
    CS_LOG_INFO("KnowledgeBaseView", "Initializing knowledge base view");
    
    CreateUI();
    PopulateKnowledgeBases();
    
    CS_LOG_INFO("KnowledgeBaseView", "Knowledge base view initialized successfully");
    return true;
}

void KnowledgeBaseView::Render() {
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

void KnowledgeBaseView::Update(float deltaTime) {
    // Update animations, check for changes, etc.
}

void KnowledgeBaseView::SetVisible(bool visible) {
    visible_ = visible;
}

bool KnowledgeBaseView::IsVisible() const {
    return visible_;
}

void KnowledgeBaseView::LoadKnowledgeBases() {
    PopulateKnowledgeBases();
}

void KnowledgeBaseView::LoadDocuments(const std::wstring& kbId) {
    // In a real implementation, this would load documents for the specific knowledge base
    documents_.clear();
    
    // Sample documents for the selected knowledge base
    documents_.push_back({L"doc1", L"Introduction to AI.pdf", L"pdf", L"ready", 45, L"2026-01-15"});
    documents_.push_back({L"doc2", L"Machine Learning Basics.docx", L"docx", L"ready", 23, L"2026-01-20"});
    documents_.push_back({L"doc3", L"Deep Learning Overview.txt", L"txt", L"processing", 12, L"2026-02-01"});
    
    currentKbId_ = kbId;
    PopulateDocuments();
    
    CS_LOG_DEBUG("KnowledgeBaseView", "Loaded documents for knowledge base: %ls", kbId.c_str());
}

void KnowledgeBaseView::CreateKnowledgeBase(const std::wstring& name, const std::wstring& description) {
    // In a real implementation, this would create a new knowledge base in the database
    KnowledgeBaseItem newItem;
    newItem.id = name; // In real implementation, this would be a proper unique ID
    newItem.name = name;
    newItem.description = description;
    newItem.documentCount = 0;
    newItem.isIndexed = false;
    newItem.lastUpdated = L"2026-03-09";
    
    knowledgeBases_.push_back(newItem);
    
    CS_LOG_DEBUG("KnowledgeBaseView", "Created knowledge base: %ls", name.c_str());
}

void KnowledgeBaseView::DeleteKnowledgeBase(const std::wstring& kbId) {
    auto it = std::find_if(knowledgeBases_.begin(), knowledgeBases_.end(),
        [&kbId](const KnowledgeBaseItem& kb) { return kb.id == kbId; });
    
    if (it != knowledgeBases_.end()) {
        knowledgeBases_.erase(it);
        
        if (currentKbId_ == kbId) {
            currentKbId_.clear();
            documents_.clear();
        }
        
        CS_LOG_DEBUG("KnowledgeBaseView", "Deleted knowledge base: %ls", kbId.c_str());
    }
}

void KnowledgeBaseView::AddDocument(const std::wstring& kbId, const std::wstring& filePath) {
    // In a real implementation, this would add a document to the specified knowledge base
    // and start processing it
    
    DocumentItem newItem;
    newItem.id = filePath; // In real implementation, this would be a proper unique ID
    newItem.name = filePath; // Extract just the filename in real implementation
    newItem.type = L"pdf"; // Determine from file extension in real implementation
    newItem.status = L"pending";
    newItem.chunkCount = 0;
    newItem.addedDate = L"2026-03-09";
    
    documents_.push_back(newItem);
    
    // Update the document count for the knowledge base
    auto kbIt = std::find_if(knowledgeBases_.begin(), knowledgeBases_.end(),
        [&kbId](const KnowledgeBaseItem& kb) { return kb.id == kbId; });
    
    if (kbIt != knowledgeBases_.end()) {
        kbIt->documentCount++;
    }
    
    CS_LOG_DEBUG("KnowledgeBaseView", "Added document to knowledge base %ls: %ls", kbId.c_str(), filePath.c_str());
}

void KnowledgeBaseView::RemoveDocument(const std::wstring& docId) {
    auto it = std::find_if(documents_.begin(), documents_.end(),
        [&docId](const DocumentItem& doc) { return doc.id == docId; });
    
    if (it != documents_.end()) {
        documents_.erase(it);
        
        // Update the document count for the current knowledge base
        auto kbIt = std::find_if(knowledgeBases_.begin(), knowledgeBases_.end(),
            [this](const KnowledgeBaseItem& kb) { return kb.id == currentKbId_; });
        
        if (kbIt != knowledgeBases_.end()) {
            kbIt->documentCount = std::max(0, kbIt->documentCount - 1);
        }
        
        CS_LOG_DEBUG("KnowledgeBaseView", "Removed document: %ls", docId.c_str());
    }
}

void KnowledgeBaseView::SetOnKnowledgeBaseSelected(std::function<void(const KnowledgeBaseItem&)> callback) {
    onKbSelected_ = std::move(callback);
}

void KnowledgeBaseView::SetOnDocumentSelected(std::function<void(const DocumentItem&)> callback) {
    onDocSelected_ = std::move(callback);
}

void KnowledgeBaseView::CreateUI() {
    // Create the main container
    mainContainer_ = std::make_unique<UIControl>();
    mainContainer_->SetBounds(0, 0, 1000, 700);
    
    // Create toolbar with buttons
    toolbar_ = std::make_unique<UIControl>();
    toolbar_->SetBounds(20, 20, 960, 40);
    
    createKbButton_ = std::make_unique<Button>();
    createKbButton_->SetBounds(0, 0, 120, 30);
    createKbButton_->SetText(L"New KB");
    
    addDocButton_ = std::make_unique<Button>();
    addDocButton_->SetBounds(130, 0, 120, 30);
    addDocButton_->SetText(L"Add Doc");
    
    // Create scroll views for knowledge bases and documents
    kbScrollView_ = std::make_unique<ScrollView>();
    kbScrollView_->SetBounds(20, 70, 470, 610);
    
    docScrollView_ = std::make_unique<ScrollView>();
    docScrollView_->SetBounds(510, 70, 470, 610);
    
    // In a real implementation, we would connect the button events
    createKbButton_->SetClickCallback([this]() { OnCreateKnowledgeBase(); });
    addDocButton_->SetClickCallback([this]() { OnAddDocument(); });
    
    CS_LOG_DEBUG("KnowledgeBaseView", "UI created for knowledge base view");
}

void KnowledgeBaseView::PopulateKnowledgeBases() {
    // Clear existing list
    knowledgeBases_.clear();
    
    // Sample knowledge bases - in real implementation, this would come from database
    knowledgeBases_.push_back({L"kb1", L"AI Research Papers", L"Collection of recent AI research papers", 15, true, L"2026-02-28"});
    knowledgeBases_.push_back({L"kb2", L"Programming Tutorials", L"Documentation and tutorials for various programming languages", 8, true, L"2026-03-01"});
    knowledgeBases_.push_back({L"kb3", L"Business Strategies", L"Business and management strategy documents", 12, false, L"2026-02-20"});
    
    CS_LOG_DEBUG("KnowledgeBaseView", "Populated %d knowledge bases", knowledgeBases_.size());
}

void KnowledgeBaseView::PopulateDocuments() {
    // In this implementation, documents are already populated in LoadDocuments
    // In a real implementation, we would populate UI elements for each document
    
    CS_LOG_DEBUG("KnowledgeBaseView", "Populated %d documents", documents_.size());
}

void KnowledgeBaseView::OnKnowledgeBaseClicked(const KnowledgeBaseItem& kb) {
    currentKbId_ = kb.id;
    LoadDocuments(kb.id);
    
    if (onKbSelected_) {
        onKbSelected_(kb);
    }
    
    CS_LOG_DEBUG("KnowledgeBaseView", "Knowledge base selected: %ls", kb.name.c_str());
}

void KnowledgeBaseView::OnDocumentClicked(const DocumentItem& doc) {
    if (onDocSelected_) {
        onDocSelected_(doc);
    }
    
    CS_LOG_DEBUG("KnowledgeBaseView", "Document selected: %ls", doc.name.c_str());
}

void KnowledgeBaseView::OnCreateKnowledgeBase() {
    // In a real implementation, this would show a dialog to create a new knowledge base
    CreateKnowledgeBase(L"New Knowledge Base", L"Description for new knowledge base");
    
    CS_LOG_DEBUG("KnowledgeBaseView", "Create knowledge base button clicked");
}

void KnowledgeBaseView::OnAddDocument() {
    // In a real implementation, this would open a file dialog to select a document
    if (!currentKbId_.empty()) {
        // Add a sample document - in real implementation would use file selection dialog
        AddDocument(currentKbId_, L"sample_document.pdf");
    }
    
    CS_LOG_DEBUG("KnowledgeBaseView", "Add document button clicked");
}

void KnowledgeBaseView::UpdateLayout() {
    // Update positions and sizes of UI elements when window is resized
    // This would be called when the parent window changes size
}

} // namespace cs