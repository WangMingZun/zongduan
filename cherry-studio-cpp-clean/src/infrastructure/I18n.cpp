#include "I18n.h"
#include "Logger.h"
#include "Utils.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <sstream>
#include <regex>

namespace cs {

class I18n::Impl {
public:
    bool LoadLanguage(const std::string& lang_code) {
        current_language_ = lang_code;
        translations_.clear();

            try {
                // Try to load from resources directory
                std::string resource_path = "resources/i18n/" + lang_code + ".json";
                std::ifstream file(resource_path);
                if (!file.is_open()) {
                    // Try with wide path if on Windows
                    std::wstring wide_path = Utils::ToWide(resource_path);
                    file.open(wide_path);
                }

            if (file.is_open()) {
                nlohmann::json j;
                file >> j;
                LoadTranslations(j);
                CS_LOG_INFO("I18n", "Loaded language: " + lang_code + " with " + std::to_string(translations_.size()) + " translations");
                return true;
            } else {
                CS_LOG_WARN("I18n", "Language file not found: " + resource_path + ", using fallback");
                return true; // Return true to allow fallback to keys
            }
        } catch (const std::exception& e) {
            CS_LOG_ERROR("I18n", std::string("Failed to load language: ") + e.what());
            return false;
        }
    }

    std::string Translate(const std::string& key) {
        auto it = translations_.find(key);
        if (it != translations_.end()) {
            return it->second;
        }
        // Fallback to key itself if translation not found
        return key;
    }

    std::string Format(const std::string& key, const std::map<std::string, std::string>& params) {
        std::string result = Translate(key);
        for (const auto& [param, value] : params) {
            // Replace placeholders like {param} with actual values
            std::string placeholder = "{" + param + "}";
            size_t pos = 0;
            while ((pos = result.find(placeholder, pos)) != std::string::npos) {
                result.replace(pos, placeholder.length(), value);
                pos += value.length();
            }
        }
        return result;
    }

private:
    void LoadTranslations(const nlohmann::json& j) {
        for (auto& [key, value] : j.items()) {
            if (value.is_string()) {
                translations_[key] = value.get<std::string>();
            }
        }
    }

    std::string current_language_;
    std::map<std::string, std::string> translations_;
};

I18n::I18n() : pimpl_(std::make_unique<Impl>()) {}

I18n::~I18n() {}

I18n& I18n::Instance() {
    static I18n instance;
    return instance;
}

bool I18n::LoadLanguage(const std::string& lang_code) {
    return pimpl_->LoadLanguage(lang_code);
}

std::string I18n::Translate(const std::string& key) {
    return pimpl_->Translate(key);
}

std::string I18n::Format(const std::string& key, const std::map<std::string, std::string>& params) {
    return pimpl_->Format(key, params);
}

} // namespace cs
