#pragma once

#include <windows.h>
#include <string>
#include <memory>

namespace cs {

class DeepLinkHandler {
public:
    static DeepLinkHandler& Instance();

    bool RegisterProtocol(const std::string& protocol);
    bool HandleUri(const std::wstring& uri);
    void SetCallback(std::function<void(const std::string& action, const std::map<std::string, std::string>& params)> callback);

private:
    DeepLinkHandler();
    ~DeepLinkHandler();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs