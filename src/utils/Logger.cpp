// ==============================================================================
// GameOverlay Pro — Logger.cpp
// Реализация потокобезопасного логгера (файловый лог + стандартный вывод)
// ==============================================================================

#include "utils/Logger.h"
#include <iostream>
#include <chrono>
#include <iomanip>

namespace GameOverlay::Utils {

    Logger& Logger::GetInstance() {
        static Logger instance;
        return instance;
    }

    Logger::~Logger() {
        Shutdown();
    }

    void Logger::Initialize(const std::string& logFilePath, LogLevel minLevel) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (initialized_) {
            return;
        }
        minLevel_ = minLevel;
        logFile_.open(logFilePath, std::ios::out | std::ios::app);
        initialized_ = true;
        
        // Записываем заголовок сессии
        std::string initMsg = "[" + GetTimestamp() + "] [INFO] === Запуск сессии GameOverlay Pro ===";
        std::cout << initMsg << std::endl;
        if (logFile_.is_open()) {
            logFile_ << initMsg << std::endl;
            logFile_.flush();
        }
    }

    void Logger::Shutdown() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!initialized_) {
            return;
        }
        if (logFile_.is_open()) {
            std::string shutMsg = "[" + GetTimestamp() + "] [INFO] === Завершение сессии GameOverlay Pro ===";
            logFile_ << shutMsg << std::endl;
            logFile_.close();
        }
        initialized_ = false;
    }

    void Logger::Log(LogLevel level, const std::string& message) {
        if (level < minLevel_) {
            return;
        }

        std::lock_guard<std::mutex> lock(mutex_);
        std::string formattedMsg = "[" + GetTimestamp() + "] [" + LevelToString(level) + "] " + message;

        // Вывод в стандартные потоки консоли
        if (level == LogLevel::ERROR_LVL || level == LogLevel::CRITICAL) {
            std::cerr << formattedMsg << std::endl;
        } else {
            std::cout << formattedMsg << std::endl;
        }

        // Вывод в файл лога
        if (logFile_.is_open()) {
            logFile_ << formattedMsg << std::endl;
            logFile_.flush();
        }
    }

    void Logger::Debug(const std::string& message) {
        Log(LogLevel::DEBUG, message);
    }

    void Logger::Info(const std::string& message) {
        Log(LogLevel::INFO, message);
    }

    void Logger::Warn(const std::string& message) {
        Log(LogLevel::WARN, message);
    }

    void Logger::Error(const std::string& message) {
        Log(LogLevel::ERROR_LVL, message);
    }

    void Logger::Critical(const std::string& message) {
        Log(LogLevel::CRITICAL, message);
    }

    void Logger::SetMinLevel(LogLevel level) {
        std::lock_guard<std::mutex> lock(mutex_);
        minLevel_ = level;
    }

    LogLevel Logger::GetMinLevel() const {
        return minLevel_;
    }

    std::string Logger::GetTimestamp() const {
        auto now = std::chrono::system_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()) % 1000;
        auto timer = std::chrono::system_clock::to_time_t(now);

        std::stringstream ss;
        std::tm bt{};
#if defined(_MSC_VER)
        localtime_s(&bt, &timer);
#else
        localtime_r(&timer, &bt);
#endif
        ss << std::put_time(&bt, "%Y-%m-%d %H:%M:%S");
        ss << '.' << std::setfill('0') << std::setw(3) << ms.count();
        return ss.str();
    }

    std::string Logger::LevelToString(LogLevel level) const {
        switch (level) {
            case LogLevel::DEBUG:     return "DEBUG";
            case LogLevel::INFO:      return "INFO";
            case LogLevel::WARN:      return "WARN";
            case LogLevel::ERROR_LVL: return "ERROR";
            case LogLevel::CRITICAL:  return "CRITICAL";
            default:                  return "UNKNOWN";
        }
    }

} // namespace GameOverlay::Utils
