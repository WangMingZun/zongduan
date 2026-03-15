#pragma once

#include <string>
#include <memory>

namespace cs {

struct UpdateInfo {
    std::string version;
    std::string release_notes;
    std::string download_url;
    bool is_mandatory;
};

class AutoUpdater {
public:
    static AutoUpdater& Instance();

    bool Initialize();
    UpdateInfo CheckForUpdate();
    bool DownloadUpdate(const UpdateInfo& info);
    bool ApplyUpdate();

    ~AutoUpdater();

private:
    AutoUpdater();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
