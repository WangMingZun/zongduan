#include "ChatView.h"
#include "../controls/Button.h"
#include "../controls/TextInput.h"
#include "../controls/ScrollView.h"
#include "../controls/ListView.h"
#include "../Renderer.h"
#include "../Theme.h"
#include "infrastructure/Logger.h"

namespace cs {

ChatView::ChatView() : visible_(false), hwnd_(nullptr) {
}

ChatView::~ChatView() {
    if (hwnd_) {
        DestroyWindow(hwnd_);
    }
}

ChatView& ChatView::Instance() {
    static ChatView instance;
    return instance;
}

bool ChatView::Initialize() {
    CS_LOG_INFO("ChatView", "Initializing chat view");

    CreateUI();
    
    CS_LOG_INFO("ChatView", "Chat view initialized successfully");
    return true;
}

void ChatView::Render() {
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

void ChatView::Update(float deltaTime) {
    // Update animations, check for changes, etc.
}

void ChatView::SetVisible(bool visible) {
    visible_ = visible;
}

bool ChatView::IsVisible() const {
    return visible_;
}

void ChatView::AddMessage(const std::wstring& role, const std::wstring& content) {
    chatMessages_.emplace_back(role, content);
    
    // In a real implementation, you would add the message to the UI
    CS_LOG_DEBUG("ChatView", "Added message from %ls", role.c_str());
}

void ChatView::ClearMessages() {
    chatMessages_.clear();
    
    // In a real implementation, you would clear the UI as well
}

void ChatView::SetCurrentAssistant(const std::wstring& assistantName) {
    currentAssistant_ = assistantName;
    CS_LOG_DEBUG("ChatView", "Current assistant set to: %ls", assistantName.c_str());
}

void ChatView::SetModelSelection(const std::wstring& modelId) {
    currentModel_ = modelId;
}

std::wstring ChatView::GetModelSelection() const {
    return currentModel_;
}

HWND ChatView::GetWindowHandle() const {
    return hwnd_;
}

void ChatView::CreateUI() {
    // Create the main container
    mainContainer_ = std::make_unique<UIControl>();
    mainContainer_->SetBounds(0, 0, 800, 600);
    
    // Create scroll view for messages
    messageScrollView_ = std::make_unique<ScrollView>();
    messageScrollView_->SetBounds(10, 10, 780, 500);  // Leave space for input at bottom
    
    // Create input field
    inputField_ = std::make_unique<TextInput>();
    inputField_->SetBounds(10, 520, 680, 30);
    inputField_->SetPlaceholderText(L"Type your message here...");
    
    // Create send button
    sendButton_ = std::make_unique<Button>();
    sendButton_->SetBounds(700, 520, 80, 30);
    sendButton_->SetText(L"Send");
    sendButton_->SetClickCallback([this]() { OnSendClicked(); });
    
    // Add all controls to the main container
    // In a real implementation with proper UI framework, we would add children to parents
}

void ChatView::OnSendClicked() {
    if (inputField_ && !inputField_->GetText().empty()) {
        // Get the text from input field
        std::wstring userMessage = inputField_->GetText();
        
        // Add user message to chat
        AddMessage(L"user", userMessage);
        
        // Clear input field
        inputField_->SetText(L"");
        
        // In a real implementation, this would trigger the LLM to respond
        CS_LOG_DEBUG("ChatView", "User message sent: %ls", userMessage.c_str());
    }
}

void ChatView::UpdateLayout() {
    // Update positions and sizes of UI elements when window is resized
    // This would be called when the parent window changes size
}

LRESULT CALLBACK ChatView::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    ChatView* pView = reinterpret_cast<ChatView*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    
    switch (msg) {
        case WM_CREATE:
            // Initialize view
            break;
        case WM_PAINT:
            // In the full application, rendering would be handled at a higher level
            break;
        case WM_SIZE:
            // Update layout
            if (pView) {
                pView->UpdateLayout();
            }
            break;
    }
    
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

} // namespace cs