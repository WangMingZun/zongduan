#pragma once

#include <windows.h>
#undef UIControl
#undef ScrollView
#undef TextInput
#undef Button
#include <d2d1_1.h>
#include <string>
#include <memory>
#include <vector>
#undef function
#include <functional>

// forward declarations for controls used by this view
namespace cs { class UIControl; class ScrollView; class TextInput; class Button; }

namespace cs {

class ChatView {
public:
    static ChatView& Instance();
    
    bool Initialize();
    void Render();
    void Update(float deltaTime);
    
    void SetVisible(bool visible);
    bool IsVisible() const;
    
    // Chat-specific methods
    void AddMessage(const std::wstring& role, const std::wstring& content);
    void ClearMessages();
    void SetCurrentAssistant(const std::wstring& assistantName);
    
    void SetModelSelection(const std::wstring& modelId);
    std::wstring GetModelSelection() const;
    
    HWND GetWindowHandle() const;
    
    ~ChatView();

private:
    ChatView();
    bool visible_;
    HWND hwnd_;
    
    // UI Controls
    std::unique_ptr<UIControl> mainContainer_;
    std::unique_ptr<ScrollView> messageScrollView_;
    std::unique_ptr<TextInput> inputField_;
    std::unique_ptr<Button> sendButton_;
    std::unique_ptr<UIControl> modelSelector_;
    
    // Chat data
    std::vector<std::pair<std::wstring, std::wstring>> chatMessages_; // role, content
    std::wstring currentAssistant_;
    std::wstring currentModel_;
    
    void CreateUI();
    void OnSendClicked();
    void UpdateLayout();
    
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
};

} // namespace cs