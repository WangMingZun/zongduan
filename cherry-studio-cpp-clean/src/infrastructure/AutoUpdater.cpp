#include "AutoUpdater.h"
#include "Logger.h"
#include "Utils.h"
#include <windows.h>
#include <wininet.h>
#include <urlmon.h>
#include <shlobj.h>
#include <shellapi.h>
#include <fstream>
#include <thread>
#include <future>

#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "urlmon.lib")
#pragma comment(lib, "shell32.lib")

namespace cs {

class AutoUpdater::Impl {
public:
    bool Initialize() {
        // 初始化WinINet用于网络请求
        hInternet_ = InternetOpenW(L"CherryStudio Updater", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0);
        if (!hInternet_) {
            CS_LOG_ERROR("AutoUpdater", "Failed to initialize internet connection");
            return false;
        }

        CS_LOG_INFO("AutoUpdater", "AutoUpdater initialized");
        return true;
    }

    UpdateInfo CheckForUpdate() {
        UpdateInfo info;
        // 这里应该实现检查更新的逻辑
        // 实际应用中会向服务器发送请求检查是否有新版本
        CS_LOG_INFO("AutoUpdater", "Checking for updates...");
        return info;
    }

    bool DownloadUpdate(const UpdateInfo& info) {
        if (!hInternet_ || info.download_url.empty()) {
            CS_LOG_ERROR("AutoUpdater", "Invalid parameters for download");
            return false;
        }

        // 确保下载目录存在
        std::wstring downloadPath = cs::Utils::ToWide(info.download_url);
        std::wstring localPath = cs::Utils::GetTempDirectory() + L"cherry_studio_update.exe";

        CS_LOG_INFO("AutoUpdater", "Downloading update from: " + info.download_url);

        HRESULT hr = URLDownloadToFileW(NULL, downloadPath.c_str(), localPath.c_str(), 0, NULL);
        if (SUCCEEDED(hr)) {
            CS_LOG_INFO("AutoUpdater", "Update downloaded successfully to: " + cs::Utils::ToUtf8(localPath));
            updateFilePath_ = localPath;
            return true;
        } else {
            CS_LOG_ERROR("AutoUpdater", "Failed to download update. HRESULT: " + std::to_string(hr));
            return false;
        }
    }

    bool ApplyUpdate() {
        if (updateFilePath_.empty()) {
            CS_LOG_ERROR("AutoUpdater", "No update file to apply");
            return false;
        }

        // 启动更新程序并退出当前程序
        SHELLEXECUTEINFO sei = {0};
        sei.cbSize = sizeof(SHELLEXECUTEINFO);
        sei.fMask = SEE_MASK_NOCLOSEPROCESS;
        sei.lpVerb = L"open";
        sei.lpFile = updateFilePath_.c_str();
        sei.lpParameters = L"/S";  // 静默安装
        sei.nShow = SW_SHOWNORMAL;

        if (ShellExecuteExW(&sei)) {
            CS_LOG_INFO("AutoUpdater", "Update applied successfully");
            return true;
        } else {
            CS_LOG_ERROR("AutoUpdater", "Failed to execute update");
            return false;
        }
    }

    ~Impl() {
        if (hInternet_) {
            InternetCloseHandle(hInternet_);
        }
    }

private:
    HINTERNET hInternet_ = nullptr;
    std::wstring updateFilePath_;
};

AutoUpdater::AutoUpdater() : pimpl_(std::make_unique<Impl>()) {}

AutoUpdater::~AutoUpdater() {}

AutoUpdater& AutoUpdater::Instance() {
    static AutoUpdater instance;
    return instance;
}

bool AutoUpdater::Initialize() {
    return pimpl_->Initialize();
}

UpdateInfo AutoUpdater::CheckForUpdate() {
    return pimpl_->CheckForUpdate();
}

bool AutoUpdater::DownloadUpdate(const UpdateInfo& info) {
    return pimpl_->DownloadUpdate(info);
}

bool AutoUpdater::ApplyUpdate() {
    return pimpl_->ApplyUpdate();
}

} // namespace cs
