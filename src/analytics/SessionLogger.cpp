// ==============================================================================
// GameOverlay Pro — SessionLogger.cpp
// Реализация сбора статистических данных сессии для последующего анализа
// ==============================================================================

#include "analytics/SessionLogger.h"
#include "utils/Logger.h"

namespace GameOverlay::Analytics {

    SessionLogger& SessionLogger::GetInstance() {
        static SessionLogger instance;
        return instance;
    }

    void SessionLogger::StartSession(const std::string& profileName) {
        std::lock_guard<std::mutex> lock(mutex_);
        profileName_ = profileName;
        samples_.clear();
        events_.clear();
        startTime_ = std::chrono::steady_clock::now();
        active_ = true;
        Utils::Logger::GetInstance().Info("Начата аналитическая сессия для профиля: " + profileName);
    }

    void SessionLogger::EndSession() {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!active_) return;
        active_ = false;
        Utils::Logger::GetInstance().Info("Аналитическая сессия завершена. Собранных выборок: " +
                                          std::to_string(samples_.size()) + ", Событий: " +
                                          std::to_string(events_.size()));
    }

    void SessionLogger::RecordSample(float fps, float frametimeMs, float cpuUsage, float gpuUsage, float ramUsage) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!active_) return;

        MetricSample sample;
        sample.sessionTimeSec = GetSessionDuration();
        sample.fps = fps;
        sample.frametimeMs = frametimeMs;
        sample.cpuUsagePercent = cpuUsage;
        sample.gpuUsagePercent = gpuUsage;
        sample.ramUsageMB = ramUsage;

        samples_.push_back(sample);
    }

    void SessionLogger::RecordEvent(const std::string& eventType, const std::string& details) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!active_) return;

        GameEvent ev;
        ev.sessionTimeSec = GetSessionDuration();
        ev.eventType = eventType;
        ev.details = details;

        Utils::Logger::GetInstance().Debug("Игровое событие [" + ev.eventType + "]: " + ev.details);
        events_.push_back(std::move(ev));
    }

    const std::vector<MetricSample>& SessionLogger::GetSamples() const {
        return samples_;
    }

    const std::vector<GameEvent>& SessionLogger::GetEvents() const {
        return events_;
    }

    float SessionLogger::GetSessionDuration() const {
        if (!active_ && samples_.empty()) return 0.0f;
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<float> elapsed = now - startTime_;
        return elapsed.count();
    }

    std::string SessionLogger::GetProfileName() const {
        return profileName_;
    }

    bool SessionLogger::IsSessionActive() const {
        return active_;
    }

    void SessionLogger::Reset() {
        std::lock_guard<std::mutex> lock(mutex_);
        samples_.clear();
        events_.clear();
        active_ = false;
    }

} // namespace GameOverlay::Analytics
