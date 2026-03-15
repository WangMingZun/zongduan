#pragma once

#include <string>
#include <memory>

namespace cs {

class CrashHandler {
public:
    static CrashHandler& Instance();

    void Initialize();
    void SetupMiniDump(const std::string& dump_path);

    ~CrashHandler();

private:
    CrashHandler();
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs
