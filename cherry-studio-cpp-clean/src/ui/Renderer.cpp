#include "Renderer.h"
#include "infrastructure/Logger.h"
#include <wincodec.h>

namespace cs {

class Renderer::Impl {
public:
    ID2D1Factory1* d2d_factory = nullptr;
    ID2D1HwndRenderTarget* render_target = nullptr;
    IDWriteFactory* dwrite_factory = nullptr;
    IWICImagingFactory* wic_factory = nullptr;
    HWND hwnd_ = nullptr;
    bool drawing_ = false;

    ~Impl() {
        if (render_target) render_target->Release();
        if (d2d_factory) d2d_factory->Release();
        if (dwrite_factory) dwrite_factory->Release();
        if (wic_factory) wic_factory->Release();
    }
};

Renderer::Renderer() : pimpl_(std::make_unique<Impl>()) {}

Renderer::~Renderer() {}

Renderer& Renderer::Instance() {
    static Renderer instance;
    return instance;
}

bool Renderer::Initialize(HWND hwnd) {
    CS_LOG_INFO("Renderer", "Initializing renderer");
    pimpl_->hwnd_ = hwnd;

    // Get factories from UIFramework
    pimpl_->d2d_factory = UIFramework::Instance().GetD2DFactory();
    if (!pimpl_->d2d_factory) {
        CS_LOG_ERROR("Renderer", "D2D factory not available");
        return false;
    }

    pimpl_->dwrite_factory = UIFramework::Instance().GetDWriteFactory();
    if (!pimpl_->dwrite_factory) {
        CS_LOG_ERROR("Renderer", "DWrite factory not available");
        return false;
    }

    // Create WIC factory
    HRESULT hr = CoCreateInstance(
        CLSID_WICImagingFactory,
        nullptr,
        CLSCTX_INPROC_SERVER,
        IID_PPV_ARGS(&pimpl_->wic_factory)
    );
    if (FAILED(hr)) {
        CS_LOG_ERROR("Renderer", "Failed to create WIC factory");
        return false;
    }

    // Create render target
    D2D1_HWND_RENDER_TARGET_PROPERTIES hwndProps = 
        D2D1::HwndRenderTargetProperties(hwnd);
    
    D2D1_RENDER_TARGET_PROPERTIES renderProps = 
        D2D1::RenderTargetProperties();

    hr = pimpl_->d2d_factory->CreateHwndRenderTarget(
        renderProps,
        hwndProps,
        &pimpl_->render_target
    );
    
    if (FAILED(hr)) {
        CS_LOG_ERROR("Renderer", "Failed to create render target");
        return false;
    }

    // Enable antialiasing
    pimpl_->render_target->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    pimpl_->render_target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_CLEARTYPE);

    CS_LOG_INFO("Renderer", "Renderer initialized successfully");
    return true;
}

void Renderer::BeginDraw() {
    if (pimpl_->render_target && !pimpl_->drawing_) {
        pimpl_->render_target->BeginDraw();
        pimpl_->drawing_ = true;
    }
}

void Renderer::EndDraw() {
    if (pimpl_->render_target && pimpl_->drawing_) {
        HRESULT hr = pimpl_->render_target->EndDraw();
        if (FAILED(hr)) {
            CS_LOG_WARN("Renderer", "EndDraw failed");
        }
        pimpl_->drawing_ = false;
    }
}

void Renderer::Clear(const D2D1_COLOR_F& color) {
    if (pimpl_->render_target) {
        pimpl_->render_target->Clear(color);
    }
}

ID2D1HwndRenderTarget* Renderer::GetRenderTarget() const {
    return pimpl_->render_target;
}

ID2D1Factory1* Renderer::GetD2DFactory() const {
    return pimpl_->d2d_factory;
}

IDWriteFactory* Renderer::GetDWriteFactory() const {
    return pimpl_->dwrite_factory;
}

IWICImagingFactory* Renderer::GetWICFactory() const {
    return pimpl_->wic_factory;
}

void Renderer::Resize(UINT width, UINT height) {
    if (pimpl_->render_target) {
        D2D1_SIZE_U size = D2D1::SizeU(width, height);
        pimpl_->render_target->Resize(size);
    }
}

} // namespace cs