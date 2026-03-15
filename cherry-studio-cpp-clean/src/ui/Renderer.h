#pragma once

#include <windows.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <wincodec.h>
#include <memory>

namespace cs {

class Renderer {
public:
    static Renderer& Instance();
    
    bool Initialize(HWND hwnd);
    void BeginDraw();
    void EndDraw();
    void Clear(const D2D1_COLOR_F& color);
    
    ID2D1HwndRenderTarget* GetRenderTarget() const;
    ID2D1Factory1* GetD2DFactory() const;
    IDWriteFactory* GetDWriteFactory() const;
    IWICImagingFactory* GetWICFactory() const;
    
    void Resize(UINT width, UINT height);
    
    ~Renderer();

private:
    Renderer();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs