#ifndef GAMEOVERLAY_CSV_EXPORTER_H
#define GAMEOVERLAY_CSV_EXPORTER_H

// ==============================================================================
// GameOverlay Pro — CSVExporter.h
// Экспорт собранных метрик и событий сессии в файл формата CSV для анализа
// в Excel, Google Sheets или Python/Pandas.
// ==============================================================================

#include "analytics/SessionLogger.h"
#include <string>

namespace GameOverlay::Analytics {

    class CSVExporter {
    public:
        // Экспортирует временной ряд FPS/Frametime и системной загрузки
        static bool ExportMetricsToCSV(const std::string& filePath, const std::vector<MetricSample>& samples);

        // Экспортирует журнал игровых событий сессии
        static bool ExportEventsToCSV(const std::string& filePath, const std::vector<GameEvent>& events);
    };

} // namespace GameOverlay::Analytics

#endif // GAMEOVERLAY_CSV_EXPORTER_H
