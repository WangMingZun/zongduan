#pragma once

#include <string>
#include <memory>
#include <vector>
#include <functional>
#undef function // ensure std::function not corrupted by macro

// forward declarations for UI controls to avoid heavy includes
namespace cs { class UIControl; class ScrollView; class Button; }

namespace cs {

struct KnowledgeBaseItem {
    std::wstring id;
    std::wstring name;
    std::wstring description;
    int documentCount;
    bool isIndexed;
    std::wstring lastUpdated;
};

struct DocumentItem {
    std::wstring id;
    std::wstring name;
    std::wstring type; // pdf, docx, txt, etc.
    std::wstring status; // processing, ready, failed, etc.
    int chunkCount;
    std::wstring addedDate;
};

class KnowledgeBaseView {
public:
    static KnowledgeBaseView& Instance();
    
    bool Initialize();
    void Render();
    void Update(float deltaTime);
    
    void SetVisible(bool visible);
    bool IsVisible() const;
    
    void LoadKnowledgeBases();
    void LoadDocuments(const std::wstring& kbId);
    
    void CreateKnowledgeBase(const std::wstring& name, const std::wstring& description);
    void DeleteKnowledgeBase(const std::wstring& kbId);
    
    void AddDocument(const std::wstring& kbId, const std::wstring& filePath);
    void RemoveDocument(const std::wstring& docId);
    
    void SetOnKnowledgeBaseSelected(std::function<void(const KnowledgeBaseItem&)> callback);
    void SetOnDocumentSelected(std::function<void(const DocumentItem&)> callback);
    
    ~KnowledgeBaseView();

private:
    KnowledgeBaseView();
    bool visible_;
    
    std::unique_ptr<UIControl> mainContainer_;
    std::unique_ptr<UIControl> toolbar_;
    std::unique_ptr<ScrollView> kbScrollView_;
    std::unique_ptr<ScrollView> docScrollView_;
    std::unique_ptr<Button> createKbButton_;
    std::unique_ptr<Button> addDocButton_;
    
    std::vector<KnowledgeBaseItem> knowledgeBases_;
    std::vector<DocumentItem> documents_;
    
    std::function<void(const KnowledgeBaseItem&)> onKbSelected_;
    std::function<void(const DocumentItem&)> onDocSelected_;
    
    std::wstring currentKbId_;
    
    void CreateUI();
    void PopulateKnowledgeBases();
    void PopulateDocuments();
    void OnKnowledgeBaseClicked(const KnowledgeBaseItem& kb);
    void OnDocumentClicked(const DocumentItem& doc);
    void OnCreateKnowledgeBase();
    void OnAddDocument();
    void UpdateLayout();
};

} // namespace cs