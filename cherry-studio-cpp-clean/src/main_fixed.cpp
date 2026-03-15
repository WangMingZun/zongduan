#include <windows.h>
#include "Application.h"
#include "infrastructure/CrashHandler.h"
#include "infrastructure/Logger.h"
#include <iostream>

// Entry point
int APIENTRY wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow
) {
    try {
        // 首先初始化崩溃处理程序
        cs::CrashHandler::Instance().Initialize();
        cs::CrashHandler::Instance().SetupMiniDump("crash_dump.dmp");
        
        // 初始化日志系统
        cs::Logger::Instance().Initialize();
        CS_LOG_INFO("Main", "Application starting...");
        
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