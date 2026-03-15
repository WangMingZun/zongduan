// 完整的修复版main.cpp，包含所有必要的初始化
#include <windows.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <dxgi.h>
#include "Application.h"
#include "infrastructure/CrashHandler.h"
#include "infrastructure/Logger.h"
#include <iostream>

// 检查Direct2D和DirectWrite是否可用
bool CheckGraphicsSupport() {
    ID2D1Factory* d2dFactory = nullptr;
    IDWriteFactory* dwriteFactory = nullptr;
    HRESULT hr = E_FAIL;
    
    // 尝试创建D2D工厂
    hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &d2dFactory);
    if (FAILED(hr)) {
        std::cout << "Direct2D initialization failed. HRESULT: 0x" << std::hex << hr << std::endl;
        return false;
    }
    
    // 尝试创建DWrite工厂
    hr = DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&dwriteFactory)
    );
    if (FAILED(hr)) {
        std::cout << "DirectWrite initialization failed. HRESULT: 0x" << std::hex << hr << std::endl;
        if (d2dFactory) d2dFactory->Release();
        return false;
    }
    
    // 释放临时工厂
    if (d2dFactory) d2dFactory->Release();
    if (dwriteFactory) dwriteFactory->Release();
    
    std::cout << "Graphics subsystem check passed." << std::endl;
    return true;
}

// Entry point
int APIENTRY wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow
)
{
    UNREFERENCED_PARAMETER(hInstance);
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);
    try {
        // 首先初始化崩溃处理程序
        cs::CrashHandler::Instance().Initialize();
        cs::CrashHandler::Instance().SetupMiniDump("crash_dump.dmp");
        
        // 初始化日志系统
        cs::Logger::Instance().Initialize();
        CS_LOG_INFO("Main", "Application starting...");
        
        // 检查图形系统支持
        if (!CheckGraphicsSupport()) {
            std::cout << "Graphics system check failed. Application requires Direct2D/DirectWrite support." << std::endl;
            CS_LOG_ERROR("Main", "Graphics system check failed");
            return 1;
        }
        
        // Initialize application
        cscpp::Application& app = cscpp::Application::Instance();
        if (!app.Initialize()) {
            std::cout << "Failed to initialize application" << std::endl;
            CS_LOG_ERROR("Main", "Failed to initialize application");
            return 1;
        }
        
        // Run application  
        int result = app.Run();
        
        std::cout << "Application exited with code: " << result << std::endl;
        CS_LOG_INFO("Main", "Application exited with code: " + std::to_string(result));
        return result;
    }
    catch (const std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
        CS_LOG_FATAL("Main", std::string("Uncaught exception: ") + e.what());
        return 1;
    }
    catch (...) {
        std::cout << "Unknown exception" << std::endl;
        CS_LOG_FATAL("Main", "Unknown uncaught exception");
        return 1;
    }
}