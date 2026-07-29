#ifndef GAMEOVERLAY_LOGGER_H
#define GAMEOVERLAY_LOGGER_H

// ==============================================================================
// GameOverlay Pro — Logger.h
// Потокобезопасный логгер с поддержкой уровней логирования, вывода в консоль
// и файл, а также таймстемпов с точностью до миллисекунд.
// ==============================================================================

#include <string>
#include <fstream>
#include <mutex>
#include <memory>
#include <sstream>

namespace GameOverlay::Utils {

    enum class LogLevel {
        DEBUG = 0,
        INFO,
        WARN,
        ERROR_LVL, // ERROR может конфликтовать с макросами Windows
        CRITICAL
    };

    class Logger {
    public:
        static Logger& GetInstance();

        void Initialize(const std::string& logFilePath = "gameoverlay.log", LogLevel minLevel = LogLevel::INFO);
        void Shutdown();

        void Log(LogLevel level, const std::string& message);
        void Debug(const std::string& message);
        void Info(const std::string& message);
        void Warn(const std::string& message);
        void Error(const std::string& message);
        void Critical(const std::string& message);

        void SetMinLevel(LogLevel level);
        LogLevel GetMinLevel() const;

    private:
        Logger() = default;
        ~Logger();

        Logger(const Logger&) = delete;
        Logger& operator=(const Logger&) = delete;

        std::string GetTimestamp() const;
        std::string LevelToString(LogLevel level) const;

        std::mutex mutex_;
        std::ofstream logFile_;
        LogLevel minLevel_ = LogLevel::INFO;
        bool initialized_ = false;
    };

} // namespace GameOverlay::Utils

#endif // GAMEOVERLAY_LOGGER_H
