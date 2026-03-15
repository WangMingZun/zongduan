#include "Logger.h"
#include <iostream>
#include <iomanip>
#include <chrono>

namespace cs {

std::unique_ptr<Logger> Logger::s_instance = nullptr;
std::once_flag Logger::s_onceFlag;

Logger& Logger::Instance() {
    std::call_once(s_onceFlag, []() {
        s_instance = std::unique_ptr<Logger>(new Logger());
    });
    return *s_instance;
}

void Logger::Initialize() {
    // 初始化日志系统
    // 可以在这里添加初始化代码
}

Logger::Logger() : m_level(INFO_LEVEL), m_consoleOutput(true) {}
Logger::~Logger() {
    if (m_fileStream.is_open()) {
        m_fileStream.close();
    }
}

void Logger::SetLevel(LogLevel level) {
    m_level = level;
}

void Logger::SetFilePath(const std::wstring& path) {
    if (m_fileStream.is_open()) {
        m_fileStream.close();
    }
    m_logFilePath = path;
    m_fileStream.open(path);
}

void Logger::EnableConsoleOutput(bool enable) {
    m_consoleOutput = enable;
}

void Logger::Log(LogLevel level, const std::string& message) {
    if (level < m_level) {
        return;
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::string timestamp = GetTimestamp();
    std::string levelStr = LevelToString(level);
    
    std::string fullMessage = "[" + timestamp + "] [" + levelStr + "] " + message;
    
    if (m_consoleOutput) {
        std::cout << fullMessage << std::endl;
    }
    
    if (m_fileStream.is_open()) {
        m_fileStream << fullMessage << std::endl;
        m_fileStream.flush();
    }
}

void Logger::Log(LogLevel level, const std::string& file, int line, const std::string& message) {
    if (level < m_level) {
        return;
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    
    std::string timestamp = GetTimestamp();
    std::string levelStr = LevelToString(level);
    std::string fileName = file;
    size_t lastSlash = fileName.find_last_of("\\/");
    if (lastSlash != std::string::npos) {
        fileName = fileName.substr(lastSlash + 1);
    }
    
    std::string fullMessage = "[" + timestamp + "] [" + levelStr + "] [" + fileName + ":" + std::to_string(line) + "] " + message;
    
    if (m_consoleOutput) {
        std::cout << fullMessage << std::endl;
    }
    
    if (m_fileStream.is_open()) {
        m_fileStream << fullMessage << std::endl;
        m_fileStream.flush();
    }
}

void Logger::Debug(const std::string& message) {
    Log(DEBUG_LEVEL, message);
}

void Logger::Info(const std::string& message) {
    Log(INFO_LEVEL, message);
}

void Logger::Warn(const std::string& message) {
    Log(WARN_LEVEL, message);
}

void Logger::Error(const std::string& message) {
    Log(ERROR_LEVEL, message);
}

void Logger::Fatal(const std::string& message) {
    Log(FATAL_LEVEL, message);
}

std::string Logger::LevelToString(LogLevel level) {
    switch (level) {
        case DEBUG_LEVEL: return "DEBUG";
        case INFO_LEVEL: return "INFO";
        case WARN_LEVEL: return "WARN";
        case ERROR_LEVEL: return "ERROR";
        case FATAL_LEVEL: return "FATAL";
        default: return "UNKNOWN";
    }
}

std::string Logger::GetTimestamp() {
    auto now = std::chrono::system_clock::now();
    auto time_t = std::chrono::system_clock::to_time_t(now);
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;

    std::ostringstream oss;
    oss << std::put_time(std::localtime(&time_t), "%Y-%m-%d %H:%M:%S");
    oss << '.' << std::setfill('0') << std::setw(3) << ms.count();
    return oss.str();
}

} // namespace cs