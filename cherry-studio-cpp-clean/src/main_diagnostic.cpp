// 诊断版main.cpp - 添加详细的初始化诊断
#include <windows.h>
#include <d2d1_1.h>
#include <dwrite.h>
#include <dxgi.h>
#include <iostream>
#include <comdef.h>
#include "Application.h"
#include "infrastructure/CrashHandler.h"
#include "infrastructure/Logger.h"

// 将错误信息记录到文件
void LogErrorToFile(const std::string& msg) {
    FILE* f = fopen("startup_debug.log", "a");
    if (f) {
        SYSTEMTIME st;
        GetLocalTime(&st);
        fprintf(f, "[%04d-%02d-%02d %02d:%02d:%02d] %s\n", 
                st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, msg.c_str());
        fclose(f);
    }
}

// 检查Direct2D和DirectWrite是否可用
bool CheckGraphicsSupport() {
    LogErrorToFile("Checking graphics support...");
    
    ID2D1Factory* d2dFactory = nullptr;
    IDWriteFactory* dwriteFactory = nullptr;
    HRESULT hr = E_FAIL;
    
    // 尝试创建D2D工厂
    hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &d2dFactory);
    if (FAILED(hr)) {
        _com_error err(hr);
        std::string msg = "Direct2D initialization failed. HRESULT: 0x" + std::to_string(hr) + " " + err.ErrorMessage();
        LogErrorToFile(msg);
        return false;
    }
    
    // 尝试创建DWrite工厂
    hr = DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&dwriteFactory)
    );
    if (FAILED(hr)) {
        _com_error err(hr);
        std::string msg = "DirectWrite initialization failed. HRESULT: 0x" + std::to_string(hr) + " " + err.ErrorMessage();
        LogErrorToFile(msg);
        if (d2dFactory) d2dFactory->Release();
        return false;
    }
    
    // 释放临时工厂
    if (d2dFactory) d2dFactory->Release();
    if (dwriteFactory) dwriteFactory->Release();
    
    LogErrorToFile("Graphics subsystem check passed.");
    return true;
}

// Entry point
int APIENTRY wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow
) {
    // 记录启动信息
    LogErrorToFile("Application starting...");
    
    try {
        // 首先初始化崩溃处理程序
        cs::CrashHandler::Instance().Initialize();
        cs::CrashHandler::Instance().SetupMiniDump("crash_dump.dmp");
        
        // 初始化日志系统
        cs::Logger::Instance().Initialize();
        CS_LOG_INFO("Main", "Application starting...");
        
        // 检查图形系统支持
        if (!CheckGraphicsSupport()) {
            std::string msg = "Graphics system check failed. Application requires Direct2D/DirectWrite support.";
            LogErrorToFile(msg);
            CS_LOG_ERROR("Main", "Graphics system check failed");
            MessageBoxW(nullptr, L"图形系统初始化失败，应用程序需要Direct2D/DirectWrite支持", L"错误", MB_OK | MB_ICONERROR);
            return 1;
        }
        
        LogErrorToFile("About to initialize application...");
        
        // Initialize application
        cscpp::Application& app = cscpp::Application::Instance();
        if (!app.Initialize()) {
            std::string msg = "Failed to initialize application";
            LogErrorToFile(msg);
            std::cout << msg << std::endl;
            CS_LOG_ERROR("Main", "Failed to initialize application");
            MessageBoxW(nullptr, L"应用程序初始化失败", L"错误", MB_OK | MB_ICONERROR);
            return 1;
        }
        
        LogErrorToFile("Application initialized successfully, about to run...");
        
        // Run application  
        int result = app.Run();
        
        std::string msg = "Application exited with code: " + std::to_string(result);
        LogErrorToFile(msg);
        std::cout << msg << std::endl;
        CS_LOG_INFO("Main", "Application exited with code: " + std::to_string(result));
        return result;
    }
    catch (const std::exception& e) {
        std::string msg = std::string("Exception: ") + e.what();
        LogErrorToFile(msg);
        std::cout << msg << std::endl;
        CS_LOG_FATAL("Main", std::string("Uncaught exception: ") + e.what());
        MessageBoxW(nullptr, std::wstring(L"异常: ") + std::wstring(e.what(), e.what() + strlen(e.what())), L"错误", MB_OK | MB_ICONERROR);
        return 1;
    }
    catch (...) {
        std::string msg = "Unknown exception";
        LogErrorToFile(msg);
        std::cout << msg << std::endl;
        CS_LOG_FATAL("Main", "Unknown uncaught exception");
        MessageBoxW(nullptr, L"未知异常", L"错误", MB_OK | MB_ICONERROR);
        return 1;
    }
}