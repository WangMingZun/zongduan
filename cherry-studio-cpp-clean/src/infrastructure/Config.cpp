#include "Config.h"
#include "Logger.h"
#include "EventBus.h"
#include "Events.h"
#include "Utils.h"
#include "services/crypto/CryptoService.h"
#include <fstream>
#include <windows.h>
#include <bcrypt.h>
#include <vector>
#include <random>

#pragma comment(lib, "bcrypt.lib")
#pragma comment(lib, "ntdll.lib")

namespace cs {

Config::Config() : encryptionKeyId_("default") {}

Config& Config::Instance() {
    static Config instance;
    return instance;
}

bool Config::Load(const std::string& filePath) {
    std::lock_guard<std::mutex> lock(mutex_);
    configFilePath_ = filePath;

    std::ifstream file(filePath);
    if (!file.is_open()) {
        CS_LOG_WARN("Config", "Config file not found: " + filePath);
        config_ = json::object();
        return true;  // Initialize as empty config
    }

    try {
        file >> config_;
        CS_LOG_INFO("Config", "Config loaded from: " + filePath);
        return true;
    } catch (const std::exception& e) {
        CS_LOG_ERROR("Config", "Failed to parse config: " + std::string(e.what()));
        config_ = json::object();
        return false;
    }
}

bool Config::Save() {
    std::lock_guard<std::mutex> lock(mutex_);

    if (configFilePath_.empty()) {
        CS_LOG_WARN("Config", "No config file path set");
        return false;
    }

    try {
        // Ensure directory exists (simplified for Phase 1)
        // auto dir = configFilePath_.substr(0, configFilePath_.find_last_of("\\/"));
        // EnsureDirectoryExists(dir);

        std::ofstream file(configFilePath_);
        if (!file.is_open()) {
            CS_LOG_ERROR("Config", "Cannot open config file for writing: " + configFilePath_);
            return false;
        }

        file << config_.dump(4);
        CS_LOG_INFO("Config", "Config saved to: " + configFilePath_);
        return true;
    } catch (const std::exception& e) {
        CS_LOG_ERROR("Config", "Failed to save config: " + std::string(e.what()));
        return false;
    }
}

std::optional<std::string> Config::GetString(const std::string& key) const {
    std::lock_guard<std::mutex> lock(mutex_);

    try {
        auto it = config_.find(key);
        if (it != config_.end() && it->is_string()) {
            return it->get<std::string>();
        }
    } catch (const std::exception&) {}

    return std::nullopt;
}

std::string Config::GetString(const std::string& key, const std::string& defaultValue) const {
    auto val = GetString(key);
    return val.has_value() ? val.value() : defaultValue;
}

std::optional<int> Config::GetInt(const std::string& key) const {
    std::lock_guard<std::mutex> lock(mutex_);

    try {
        auto it = config_.find(key);
        if (it != config_.end() && it->is_number_integer()) {
            return it->get<int>();
        }
    } catch (const std::exception&) {}

    return std::nullopt;
}

int Config::GetInt(const std::string& key, int defaultValue) const {
    auto val = GetInt(key);
    return val.has_value() ? val.value() : defaultValue;
}

std::optional<double> Config::GetDouble(const std::string& key) const {
    std::lock_guard<std::mutex> lock(mutex_);

    try {
        auto it = config_.find(key);
        if (it != config_.end() && it->is_number()) {
            return it->get<double>();
        }
    } catch (const std::exception&) {}

    return std::nullopt;
}

double Config::GetDouble(const std::string& key, double defaultValue) const {
    auto val = GetDouble(key);
    return val.has_value() ? val.value() : defaultValue;
}

std::optional<bool> Config::GetBool(const std::string& key) const {
    std::lock_guard<std::mutex> lock(mutex_);

    try {
        auto it = config_.find(key);
        if (it != config_.end() && it->is_boolean()) {
            return it->get<bool>();
        }
    } catch (const std::exception&) {}

    return std::nullopt;
}

bool Config::GetBool(const std::string& key, bool defaultValue) const {
    auto val = GetBool(key);
    return val.has_value() ? val.value() : defaultValue;
}

std::optional<json> Config::GetJson(const std::string& key) const {
    std::lock_guard<std::mutex> lock(mutex_);

    try {
        auto it = config_.find(key);
        if (it != config_.end()) {
            return json(*it);
        }
    } catch (const std::exception&) {}

    return std::nullopt;
}

void Config::SetString(const std::string& key, const std::string& value) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        std::string oldValue = config_[key].is_string() ? config_[key].get<std::string>() : "";
        config_[key] = value;
    }

    // Send event (outside lock)
    ConfigChangedEvent event;
    event.key = key;
    event.oldValue = "";
    event.newValue = value;
    event.category = "config";
    // EventBus::Instance().Publish(event);
}

void Config::SetInt(const std::string& key, int value) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        config_[key] = value;
    }
}

void Config::SetDouble(const std::string& key, double value) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        config_[key] = value;
    }
}

void Config::SetBool(const std::string& key, bool value) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        config_[key] = value;
    }
}

void Config::SetJson(const std::string& key, const json& value) {
    {
        std::lock_guard<std::mutex> lock(mutex_);
        config_[key] = value;
    }
}

bool Config::SetSensitiveString(const std::string& key, const std::string& plainText) {
    try {
        std::string encrypted = EncryptSensitive(plainText);
        {
            std::lock_guard<std::mutex> lock(mutex_);
            json sensitiveObj;
            sensitiveObj["_encrypted"] = true;
            sensitiveObj["_keyId"] = encryptionKeyId_;
            sensitiveObj["_value"] = encrypted;
            config_[key] = sensitiveObj;
        }
        return true;
    } catch (const std::exception& e) {
        CS_LOG_ERROR("Config", "Failed to encrypt sensitive data: " + std::string(e.what()));
        return false;
    }
}

std::optional<std::string> Config::GetSensitiveString(const std::string& key) const {
    std::lock_guard<std::mutex> lock(mutex_);

    try {
        auto it = config_.find(key);
        if (it != config_.end() && it->is_object()) {
            if (it->value("_encrypted", false)) {
                std::string encrypted = it->value("_value", "");
                return DecryptSensitive(encrypted);
            }
        }
    } catch (const std::exception& e) {
        CS_LOG_ERROR("Config", "Failed to decrypt sensitive data: " + std::string(e.what()));
    }

    return std::nullopt;
}

bool Config::Has(const std::string& key) const {
    std::lock_guard<std::mutex> lock(mutex_);
    return config_.contains(key);
}

void Config::Clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    config_.clear();
}

std::string Config::EncryptSensitive(const std::string& plainText) const {
    // Phase 1: 简化实现，暂时返回原文
    // TODO: 实现 AES-256-GCM 加密
    return plainText;
}

std::string Config::DecryptSensitive(const std::string& cipherText) const {
    // Phase 1: 简化实现，暂时返回原文
    // TODO: 实现 AES-256-GCM 解密
    return cipherText;
}

Config::~Config() {
    Save();
}

} // namespace cs
