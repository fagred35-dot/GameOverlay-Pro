// ==============================================================================
// GameOverlay Pro — SessionReport.cpp
// Реализация расчета и форматирования итогового отчета после игровой сессии
// ==============================================================================

#include "analytics/SessionReport.h"
#include "utils/MathUtils.h"
#include <algorithm>
#include <sstream>
#include <iomanip>

namespace GameOverlay::Analytics {

    ReportSummary SessionReport::GenerateReport(const std::vector<MetricSample>& samples,
                                                const std::vector<GameEvent>& events) {
        ReportSummary rep;
        if (samples.empty()) {
            return rep;
        }

        float sumFPS = 0.0f;
        float sumFrametime = 0.0f;
        std::vector<float> fpsValues;
        fpsValues.reserve(samples.size());

        rep.minFPS = samples[0].fps;
        rep.maxFPS = samples[0].fps;

        for (const auto& s : samples) {
            sumFPS += s.fps;
            sumFrametime += s.frametimeMs;
            fpsValues.push_back(s.fps);

            if (s.fps < rep.minFPS) rep.minFPS = s.fps;
            if (s.fps > rep.maxFPS) rep.maxFPS = s.fps;

            if (s.cpuUsagePercent > rep.maxCpuUsage) rep.maxCpuUsage = s.cpuUsagePercent;
            if (s.gpuUsagePercent > rep.maxGpuUsage) rep.maxGpuUsage = s.gpuUsagePercent;
            if (s.ramUsageMB > rep.maxRamUsageMB) rep.maxRamUsageMB = s.ramUsageMB;
        }

        rep.durationSec = samples.back().sessionTimeSec;
        rep.avgFPS = sumFPS / static_cast<float>(samples.size());
        rep.avgFrametimeMs = sumFrametime / static_cast<float>(samples.size());

        // Расчет 1% Low и 0.1% Low (чем ниже процент, тем ближе к худшим кадрам)
        rep.fps1Low = Utils::MathUtils::CalculatePercentile(fpsValues, 1.0f);
        rep.fps01Low = Utils::MathUtils::CalculatePercentile(fpsValues, 0.1f);

        // Подсчет киллов и смертей из журнала событий
        for (const auto& ev : events) {
            if (ev.eventType == "KILL") {
                rep.totalKills++;
            } else if (ev.eventType == "DEATH") {
                rep.totalDeaths++;
            }
        }

        if (rep.totalDeaths > 0) {
            rep.kdRatio = static_cast<float>(rep.totalKills) / static_cast<float>(rep.totalDeaths);
        } else {
            rep.kdRatio = static_cast<float>(rep.totalKills);
        }

        return rep;
    }

    std::string SessionReport::FormatReportText(const ReportSummary& rep) {
        std::stringstream ss;
        ss << std::fixed << std::setprecision(1);
        ss << "=== ИТОГОВЫЙ ОТЧЕТ ИГРОВОЙ СЕССИИ ===" << "\n"
           << "Длительность:     " << rep.durationSec << " сек\n"
           << "Средний FPS:      " << rep.avgFPS << "\n"
           << "Минимальный FPS:  " << rep.minFPS << "\n"
           << "Максимальный FPS: " << rep.maxFPS << "\n"
           << "1% Low FPS:       " << rep.fps1Low << "\n"
           << "0.1% Low FPS:     " << rep.fps01Low << "\n"
           << "Среднее Frametime:" << rep.avgFrametimeMs << " мс\n"
           << "Пик CPU:          " << rep.maxCpuUsage << " %\n"
           << "Пик GPU:          " << rep.maxGpuUsage << " %\n"
           << "Пик RAM:          " << rep.maxRamUsageMB << " МБ\n"
           << "Игровая статистика: K/D Ratio = " << rep.kdRatio
           << " (" << rep.totalKills << " K / " << rep.totalDeaths << " D)\n"
           << "=====================================";
        return ss.str();
    }

} // namespace GameOverlay::Analytics
