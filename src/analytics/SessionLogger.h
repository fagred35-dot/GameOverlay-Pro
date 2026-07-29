#ifndef GAMEOVERLAY_SESSION_LOGGER_H
#define GAMEOVERLAY_SESSION_LOGGER_H

// ==============================================================================
// GameOverlay Pro — SessionLogger.h
// Логирование метрик производительности (FPS, Frametime, CPU/GPU) и игровых
// событий (киллы, смерти, алерты) на протяжении всей игровой сессии.
// ==============================================================================

#include <vector>
#include <string>
#include <mutex>
#include <chrono>

namespace GameOverlay::Analytics {

    struct MetricSample {
        float sessionTimeSec = 0.0f;
        float fps = 0.0f;
        float frametimeMs = 0.0f;
        float cpuUsagePercent = 0.0f;
        float gpuUsagePercent = 0.0f;
        float ramUsageMB = 0.0f;
    };

    struct GameEvent {
        float sessionTimeSec = 0.0f;
        std::string eventType; // "KILL", "DEATH", "ALERT", "HOTKEY", "SCENE_CHANGE"
        std::string details;
    };

    class SessionLogger {
    public:
        static SessionLogger& GetInstance();

        void StartSession(const std::string& profileName);
        void EndSession();

        void RecordSample(float fps, float frametimeMs, float cpuUsage, float gpuUsage, float ramUsage);
        void RecordEvent(const std::string& eventType, const std::string& details);

        const std::vector<MetricSample>& GetSamples() const;
        const std::vector<GameEvent>& GetEvents() const;
        float GetSessionDuration() const;
        std::string GetProfileName() const;
        bool IsSessionActive() const;

        void Reset();

    private:
        SessionLogger() = default;
        ~SessionLogger() = default;

        mutable std::mutex mutex_;
        std::vector<MetricSample> samples_;
        std::vector<GameEvent> events_;
        std::string profileName_;
        std::chrono::steady_clock::time_point startTime_;
        bool active_ = false;
    };

} // namespace GameOverlay::Analytics

#endif // GAMEOVERLAY_SESSION_LOGGER_H
