#include "CrashHandler.h"
#include "Logger.h"
#include "Utils.h"
#include <windows.h>
#include <dbghelp.h>
#include <tchar.h>
#include <string>
#include <sstream>

#pragma comment(lib, "dbghelp.lib")

namespace cs {

// 全局变量用于存储dump路径
static std::wstring g_dumpPath;

// 异常处理函数
LONG WINAPI CustomUnhandledExceptionFilter(EXCEPTION_POINTERS* pExceptionPtrs) {
    // 创建dump文件
    HANDLE hDumpFile = CreateFileW(
        g_dumpPath.c_str(),
        GENERIC_WRITE,
        0,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hDumpFile != INVALID_HANDLE_VALUE) {
        MINIDUMP_EXCEPTION_INFORMATION dumpInfo;
        dumpInfo.ExceptionPointers = pExceptionPtrs;
        dumpInfo.ThreadId = GetCurrentThreadId();
        dumpInfo.ClientPointers = TRUE;

        MiniDumpWriteDump(
            GetCurrentProcess(),
            GetCurrentProcessId(),
            hDumpFile,
            MiniDumpWithFullMemory,
            &dumpInfo,
            NULL,
            NULL
        );

        CloseHandle(hDumpFile);
    }

    CS_LOG_FATAL("CrashHandler", "Application crashed. MiniDump saved to: " + Utils::ToUtf8(g_dumpPath));

    // 调用默认的异常处理
    return EXCEPTION_EXECUTE_HANDLER;
}

class CrashHandler::Impl {
public:
    void Initialize() {
        // 设置异常处理函数
        SetUnhandledExceptionFilter(CustomUnhandledExceptionFilter);
        CS_LOG_INFO("CrashHandler", "Crash handler initialized");
    }

    void SetupMiniDump(const std::string& dump_path) {
        g_dumpPath = Utils::ToWide(dump_path);
        CS_LOG_INFO("CrashHandler", "MiniDump path set to: " + dump_path);
    }
};

CrashHandler::CrashHandler() : pimpl_(std::make_unique<Impl>()) {}

CrashHandler::~CrashHandler() {}

CrashHandler& CrashHandler::Instance() {
    static CrashHandler instance;
    return instance;
}

void CrashHandler::Initialize() {
    pimpl_->Initialize();
}

void CrashHandler::SetupMiniDump(const std::string& dump_path) {
    pimpl_->SetupMiniDump(dump_path);
}

} // namespace cs
