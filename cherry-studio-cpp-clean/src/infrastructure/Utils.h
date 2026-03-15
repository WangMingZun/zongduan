#pragma once
#include <string>
#include <vector>

namespace cs {

class Utils {
public:
    static std::wstring GetExecutableDirectory();
    static std::wstring GetAppDataPath();
    static std::string GetExecutablePath();
    static std::wstring GetTempDirectory();
    static std::string ToUtf8(const std::wstring& wstr);
    static std::wstring ToWide(const std::string& str);
    static std::string ToLower(const std::string& str);
    static std::wstring ToLower(const std::wstring& str);
    static bool EnsureDirectoryExists(const std::string& path);
    static bool EnsureDirectoryExists(const std::wstring& path);
    static std::string Base64Encode(const std::string& data);
    static std::string Base64Decode(const std::string& encoded);
    // additional utility conversions can be added here
};

} // namespace cs