#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <sstream>
#include <mutex>
#include <memory>

namespace cs {

// 定义日志级别枚举
enum LogLevel {
    DEBUG_LEVEL = 0,
    INFO_LEVEL = 1,
    WARN_LEVEL = 2,
    ERROR_LEVEL = 3,
    FATAL_LEVEL = 4
};

class Logger {
public:
    static Logger& Instance();

    void Initialize(); // 添加Initialize方法
    void SetLevel(LogLevel level);
    void SetFilePath(const std::wstring& path);
    void EnableConsoleOutput(bool enable);

    void Log(LogLevel level, const std::string& message);
    void Log(LogLevel level, const std::string& file, int line, const std::string& message);

    void Debug(const std::string& message);
    void Info(const std::string& message);
    void Warn(const std::string& message);
    void Error(const std::string& message);
    void Fatal(const std::string& message);

    // allow unique_ptr and default_delete to destroy instance
    ~Logger();

private:
    Logger();

    std::string LevelToString(LogLevel level);
    std::string GetTimestamp();

    LogLevel m_level;
    std::wstring m_logFilePath;
    std::ofstream m_fileStream;
    std::mutex m_mutex;
    bool m_consoleOutput;
    
    static std::unique_ptr<Logger> s_instance;
    static std::once_flag s_onceFlag;
};

// 定义日志宏 - 接受模块名和消息两个参数
// macros now support extra arguments by using variadic parameters; extras are ignored
#define CS_LOG_DEBUG(module, msg, ...) cs::Logger::Instance().Log(cs::DEBUG_LEVEL, __FILE__, __LINE__, std::string("[") + module + "] " + msg)
#define CS_LOG_INFO(module, msg, ...) cs::Logger::Instance().Log(cs::INFO_LEVEL, __FILE__, __LINE__, std::string("[") + module + "] " + msg)
#define CS_LOG_WARN(module, msg, ...) cs::Logger::Instance().Log(cs::WARN_LEVEL, __FILE__, __LINE__, std::string("[") + module + "] " + msg)
#define CS_LOG_ERROR(module, msg, ...) cs::Logger::Instance().Log(cs::ERROR_LEVEL, __FILE__, __LINE__, std::string("[") + module + "] " + msg)
#define CS_LOG_FATAL(module, msg, ...) cs::Logger::Instance().Log(cs::FATAL_LEVEL, __FILE__, __LINE__, std::string("[") + module + "] " + msg)

} // namespace cs

#endif // LOGGER_H