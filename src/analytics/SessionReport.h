#ifndef GAMEOVERLAY_SESSION_REPORT_H
#define GAMEOVERLAY_SESSION_REPORT_H

// ==============================================================================
// GameOverlay Pro — SessionReport.h
// Генератор итогового отчета игровой сессии: средний/мин/макс FPS,
// просадки (1% Low, 0.1% Low), анализ пиковой нагрузки и счетчик K/D.
// ==============================================================================

#include "analytics/SessionLogger.h"
#include <string>
#include <vector>

namespace GameOverlay::Analytics {

    struct ReportSummary {
        float durationSec = 0.0f;
        float avgFPS = 0.0f;
        float minFPS = 0.0f;
        float maxFPS = 0.0f;
        float fps1Low = 0.0f;
        float fps01Low = 0.0f;
        float avgFrametimeMs = 0.0f;
        float maxCpuUsage = 0.0f;
        float maxGpuUsage = 0.0f;
        float maxRamUsageMB = 0.0f;
        int totalKills = 0;
        int totalDeaths = 0;
        float kdRatio = 0.0f;
    };

    class SessionReport {
    public:
        // Создает сводный отчет на основе данных сессии
        static ReportSummary GenerateReport(const std::vector<MetricSample>& samples,
                                            const std::vector<GameEvent>& events);

        // Форматирует отчет в текстовый вид для вывода на экран или в лог
        static std::string FormatReportText(const ReportSummary& report);
    };

} // namespace GameOverlay::Analytics

#endif // GAMEOVERLAY_SESSION_REPORT_H
