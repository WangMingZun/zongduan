#pragma once

#include <windows.h>
#include <string>
#include <memory>
#include <mutex>

namespace cscpp {

class Application {
public:
    static Application& Instance();
    
    // Initialize the application
    bool Initialize();
    
    // Run the application
    int Run();
    
    // Quit the application
    void Quit();
    
    // Handle deep link (cherrystudio:// protocol)
    void HandleDeepLink(const std::wstring& url);
    
    // Get application directory
    std::wstring GetAppDirectory() const;
    
    // Get data directory
    std::wstring GetDataDirectory() const;
    
    // Get config directory
    std::wstring GetConfigDirectory() const;
    
    // Get application version
    std::string GetVersion() const;
    
    // Check for updates
    void CheckForUpdates();
    
    // Install URL protocol handler
    bool InstallProtocolHandler();
    
    // Get main window handle
    HWND GetMainWindow() const;
    
    // Public destructor for unique_ptr
    ~Application();

private:
    Application();
    
    bool m_initialized = false;
    bool m_running = false;
    
    static std::unique_ptr<Application> s_instance;
    static std::once_flag s_onceFlag;
};

} // namespace cscpp