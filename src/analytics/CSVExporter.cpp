// ==============================================================================
// GameOverlay Pro — CSVExporter.cpp
// Реализация экспорта данных сессии в CSV
// ==============================================================================

#include "analytics/CSVExporter.h"
#include "utils/Logger.h"
#include <fstream>
#include <iomanip>

namespace GameOverlay::Analytics {

    bool CSVExporter::ExportMetricsToCSV(const std::string& filePath, const std::vector<MetricSample>& samples) {
        std::ofstream file(filePath, std::ios::out | std::ios::trunc);
        if (!file.is_open()) {
            Utils::Logger::GetInstance().Error("Не удалось создать CSV файл метрик: " + filePath);
            return false;
        }

        // Запись заголовков столбцов CSV
        file << "SessionTimeSec,FPS,FrametimeMs,CPU_Percent,GPU_Percent,RAM_MB\n";

        // Запись строк данных
        file << std::fixed << std::setprecision(2);
        for (const auto& sample : samples) {
            file << sample.sessionTimeSec << ","
                 << sample.fps << ","
                 << sample.frametimeMs << ","
                 << sample.cpuUsagePercent << ","
                 << sample.gpuUsagePercent << ","
                 << sample.ramUsageMB << "\n";
        }

        file.close();
        Utils::Logger::GetInstance().Info("Метрики успешно экспортированы в CSV: " + filePath +
                                          " (строк: " + std::to_string(samples.size()) + ")");
        return true;
    }

    bool CSVExporter::ExportEventsToCSV(const std::string& filePath, const std::vector<GameEvent>& events) {
        std::ofstream file(filePath, std::ios::out | std::ios::trunc);
        if (!file.is_open()) {
            Utils::Logger::GetInstance().Error("Не удалось создать CSV файл событий: " + filePath);
            return false;
        }

        file << "SessionTimeSec,EventType,Details\n";
        file << std::fixed << std::setprecision(2);

        for (const auto& ev : events) {
            // Экранируем кавычки в деталях при необходимости
            std::string cleanDetails = ev.details;
            size_t pos = 0;
            while ((pos = cleanDetails.find('"', pos)) != std::string::npos) {
                cleanDetails.replace(pos, 1, "\"\"");
                pos += 2;
            }

            file << ev.sessionTimeSec << ","
                 << ev.eventType << ","
                 << "\"" << cleanDetails << "\"\n";
        }

        file.close();
        Utils::Logger::GetInstance().Info("События успешно экспортированы в CSV: " + filePath);
        return true;
    }

} // namespace GameOverlay::Analytics
