#include "Application.h"
#include "infrastructure/Logger.h"
#include "infrastructure/Utils.h"
#include <iostream>
#include <conio.h>

namespace cscpp {

Application::Application() = default;
Application::~Application() = default;

std::unique_ptr<Application> Application::s_instance = nullptr;
std::once_flag Application::s_onceFlag;

Application& Application::Instance() {
    std::call_once(s_onceFlag, []() {
        s_instance = std::unique_ptr<Application>(new Application());
    });
    return *s_instance;
}

bool Application::Initialize() {
    if (m_initialized) {
        return true;
    }

    // Initialize infrastructure
    std::cout << "Application starting..." << std::endl;
    
    // Initialize Logger first
    cs::Logger::Instance().Initialize();
    
    CS_LOG_INFO("Application", "Cherry Studio C++ starting initialization");
    
    m_initialized = true;
    CS_LOG_INFO("Application", "Application initialized successfully (Phase 1 core only)");
    std::cout << "Application initialized successfully (Phase 1 core only)" << std::endl;
    return true;
}

int Application::Run() {
    if (!m_initialized) {
        std::cout << "Application not initialized" << std::endl;
        return 1;
    }
    
    m_running = true;
    
    // Phase 1: 仅显示启动成功消息，不创建窗口
    std::cout << "\n========================================" << std::endl;
    std::cout << "Cherry Studio C++ Phase 1" << std::endl;
    std::cout << "Infrastructure layer initialized" << std::endl;
    std::cout << "Version: " << GetVersion() << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    CS_LOG_INFO("Application", "Phase 1 initialization complete");
    
    // 显示简单控制台消息
    std::cout << "Press any key to exit..." << std::endl;
    _getwch();
    
    return 0;
}

void Application::Quit() {
    m_running = false;
    CS_LOG_INFO("Application", "Application quitting");
}

std::wstring Application::GetAppDirectory() const {
    return cs::Utils::GetExecutableDirectory();
}

std::wstring Application::GetDataDirectory() const {
    std::wstring appData = cs::Utils::GetAppDataPath();
    return appData + L"\\CherryStudioCpp";
}

std::wstring Application::GetConfigDirectory() const {
    return GetDataDirectory() + L"\\config";
}

std::string Application::GetVersion() const {
    return "1.0.0";
}

void Application::CheckForUpdates() {
    std::cout << "Checking for updates..." << std::endl;
}

void Application::HandleDeepLink(const std::wstring& url) {
    std::wcout << L"Handling deep link: " << url << std::endl;
}

bool Application::InstallProtocolHandler() {
    std::cout << "Installing protocol handler..." << std::endl;
    return true;
}

HWND Application::GetMainWindow() const {
    // Phase 1: 暂无主窗口
    return nullptr;
}

} // namespace cscpp