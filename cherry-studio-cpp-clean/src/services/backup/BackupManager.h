#pragma once

#include <string>
#include <memory>

namespace cs {

class BackupManager {
public:
    static BackupManager& Instance();

    // Local backup
    bool CreateLocalBackup(const std::string& backupPath) const;
    bool RestoreFromLocalBackup(const std::string& backupPath) const;

    // WebDAV backup
    bool SetWebDavConfig(const std::string& serverUrl, const std::string& username, const std::string& password);
    bool CreateWebDavBackup() const;
    bool RestoreFromWebDav() const;

    // S3 backup
    bool SetS3Config(const std::string& endpoint, const std::string& region, 
                     const std::string& bucket, const std::string& accessKeyId, const std::string& secretAccessKey);
    bool CreateS3Backup() const;
    bool RestoreFromS3() const;

    // Scheduled backups
    bool EnableScheduledBackups(int intervalHours);
    void DisableScheduledBackups();

private:
    BackupManager();
    ~BackupManager();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs