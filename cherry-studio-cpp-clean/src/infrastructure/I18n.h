#pragma once

#include <string>
#include <map>
#include <memory>

namespace cs {

class I18n {
public:
    static I18n& Instance();

    bool LoadLanguage(const std::string& lang_code);
    std::string Translate(const std::string& key);
    std::string Format(const std::string& key, const std::map<std::string, std::string>& params);

    ~I18n();

private:
    I18n();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

#define CS_T(key) cs::I18n::Instance().Translate(key)
#define CS_TF(key, params) cs::I18n::Instance().Format(key, params)

} // namespace cs
