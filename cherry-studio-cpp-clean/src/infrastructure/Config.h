#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <optional>
#include <nlohmann/json.hpp>
#include <memory>
#include <mutex>
#include <functional>

namespace cs {

// Forward declaration
class EventBus;
struct ConfigChangedEvent;

using json = nlohmann::json;

/// 配置管理器（单例模式）
/// 负责读写JSON配置文件，同时提供加密敏感项功能
class Config {
public:
    /// 获取单例实例
    static Config& Instance();

    /// 从JSON文件加载配置
    bool Load(const std::string& filePath);

    /// 保存配置到JSON文件
    bool Save();

    /// 获取字符串配置项
    std::optional<std::string> GetString(const std::string& key) const;
    std::string GetString(const std::string& key, const std::string& defaultValue) const;

    /// 获取整数配置项
    std::optional<int> GetInt(const std::string& key) const;
    int GetInt(const std::string& key, int defaultValue) const;

    /// 获取实数配置项
    std::optional<double> GetDouble(const std::string& key) const;
    double GetDouble(const std::string& key, double defaultValue) const;

    /// 获取布尔配置项
    std::optional<bool> GetBool(const std::string& key) const;
    bool GetBool(const std::string& key, bool defaultValue) const;

    /// 获取JSON对象配置项
    std::optional<json> GetJson(const std::string& key) const;

    /// 设置配置项（自动发送ConfigChangedEvent）
    void SetString(const std::string& key, const std::string& value);
    void SetInt(const std::string& key, int value);
    void SetDouble(const std::string& key, double value);
    void SetBool(const std::string& key, bool value);
    void SetJson(const std::string& key, const json& value);

    /// 设置敏感项加密（如API密钥）
    bool SetSensitiveString(const std::string& key, const std::string& plainText);

    /// 获取敏感项（自动解密）
    std::optional<std::string> GetSensitiveString(const std::string& key) const;

    /// 存在性检查
    bool Has(const std::string& key) const;

    /// 清除所有配置
    void Clear();

    /// 获取原始JSON对象（仅供内部使用）
    const json& GetRawJson() const { return config_; }

    /// 析构函数
    ~Config();

private:
    Config();
    Config(const Config&) = delete;
    Config& operator=(const Config&) = delete;

    // 加密/解密敏感项
    std::string EncryptSensitive(const std::string& plainText) const;
    std::string DecryptSensitive(const std::string& cipherText) const;

    mutable std::mutex mutex_;
    json config_;
    std::string configFilePath_;
    std::string encryptionKeyId_;  // 用于追踪密钥版本
};

} // namespace cs
