#include "UIFramework.h"
#include <windows.h>
#include <iostream>

namespace cscpp {

class UIFramework::Impl {
public:
    ID2D1Factory1* d2dFactory = nullptr;
    IDWriteFactory* dwriteFactory = nullptr;
    bool messageLoopRunning = false;
    
    ~Impl() {
        if (d2dFactory) d2dFactory->Release();
        if (dwriteFactory) dwriteFactory->Release();
    }
};

UIFramework::UIFramework() : pimpl_(std::make_unique<Impl>()) {}
UIFramework::~UIFramework() = default;

std::unique_ptr<UIFramework> UIFramework::s_instance = nullptr;
std::once_flag UIFramework::s_onceFlag;

UIFramework& UIFramework::Instance() {
    std::call_once(s_onceFlag, []() {
        s_instance = std::make_unique<UIFramework>();
    });
    return *s_instance;
}

bool UIFramework::Initialize() {
    if (!pimpl_) {
        pimpl_ = std::make_unique<Impl>();
    }
    
    // Initialize Direct2D and DirectWrite
    HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &pimpl_->d2dFactory);
    if (FAILED(hr)) {
        std::cout << "Failed to create D2D factory" << std::endl;
        return false;
    }
    
    hr = DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(pimpl_->dwriteFactory),
        reinterpret_cast<IUnknown**>(&pimpl_->dwriteFactory)
    );
    if (FAILED(hr)) {
        std::cout << "Failed to create DWrite factory" << std::endl;
        return false;
    }
    
    return true;
}

HWND UIFramework::CreateMainWindow() {
    const wchar_t CLASS_NAME[] = L"CherryStudioCppUIFramework";
    
    WNDCLASSW wc = {};
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    
    RegisterClassW(&wc);
    
    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Cherry Studio C++ - Framework Window",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 600,
        nullptr,
        nullptr,
        GetModuleHandleW(nullptr),
        nullptr
    );
    
    return hwnd;
}

int UIFramework::RunMessageLoop() {
    if (pimpl_) {
        pimpl_->messageLoopRunning = true;
    }
    MSG msg = {};
    
    while (pimpl_ && pimpl_->messageLoopRunning && GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    
    return static_cast<int>(msg.wParam);
}

void UIFramework::QuitMessageLoop() {
    if (pimpl_) {
        pimpl_->messageLoopRunning = false;
    }
    PostQuitMessage(0);
}

ID2D1Factory1* UIFramework::GetD2DFactory() const {
    return pimpl_ ? pimpl_->d2dFactory : nullptr;
}

IDWriteFactory* UIFramework::GetDWriteFactory() const {
    return pimpl_ ? pimpl_->dwriteFactory : nullptr;
}

} // namespace cscpp