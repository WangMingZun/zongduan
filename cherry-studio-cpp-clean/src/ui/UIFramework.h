#pragma once

#include <windows.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <memory>
#include <mutex>

namespace cscpp {

class UIFramework {
public:
    static UIFramework& Instance();

    bool Initialize();
    HWND CreateMainWindow();
    int RunMessageLoop();
    void QuitMessageLoop();

    ID2D1Factory1* GetD2DFactory() const;
    IDWriteFactory* GetDWriteFactory() const;

    // Public for std::make_unique
    UIFramework();
    ~UIFramework();

private:
    class Impl;
    std::unique_ptr<Impl> pimpl_;
    
    static std::unique_ptr<UIFramework> s_instance;
    static std::once_flag s_onceFlag;
};

class MainWindow {
public:
    static MainWindow& Instance();
    
    bool Initialize();
    void Show();
    void Hide();
    void Close();
    
    HWND GetHwnd() const;

    // Public for std::make_unique
    MainWindow();
    ~MainWindow();

private:
    
    HWND m_hwnd = nullptr;
    bool m_initialized = false;
    
    static std::unique_ptr<MainWindow> s_instance;
    static std::once_flag s_onceFlag;
    
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
};

} // namespace cscpp