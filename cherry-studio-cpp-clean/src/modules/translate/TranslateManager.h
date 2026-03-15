#pragma once

#include <string>
#include <memory>

namespace cs {

class TranslateManager {
public:
    static TranslateManager& Instance();

    // Translate text from one language to another
    std::future<std::string> Translate(const std::string& text, const std::string& sourceLang, 
                                      const std::string& targetLang, const std::string& modelId = "");
    
    // Detect language of text
    std::future<std::string> DetectLanguage(const std::string& text);
    
    // Get supported languages
    std::vector<std::string> GetSupportedLanguages() const;
    
    // Get language name
    std::string GetLanguageName(const std::string& langCode) const;

private:
    TranslateManager();
    ~TranslateManager();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs