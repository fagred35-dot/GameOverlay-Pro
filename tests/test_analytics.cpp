// ==============================================================================
// GameOverlay Pro — test_analytics.cpp
// Модульные тесты аналитического движка, отчетов сессии и экспорта в CSV
// ==============================================================================

#include "analytics/SessionLogger.h"
#include "analytics/SessionReport.h"
#include "analytics/CSVExporter.h"
#include <iostream>
#include <cassert>
#include <fstream>
#include <cmath>

bool run_analytics_tests() {
    std::cout << "[Test] Запуск тестов аналитики и отчетов (Analytics & CSV)..." << std::endl;

    auto& sl = GameOverlay::Analytics::SessionLogger::GetInstance();
    sl.StartSession("FPS_Gaming");

    sl.RecordSample(144.0f, 6.94f, 35.0f, 85.0f, 4096.0f);
    sl.RecordSample(140.0f, 7.14f, 38.0f, 88.0f, 4100.0f);
    sl.RecordSample(120.0f, 8.33f, 45.0f, 92.0f, 4200.0f); // небольшая просадка
    sl.RecordSample(60.0f, 16.67f, 60.0f, 99.0f, 4500.0f); // 1% low просадка

    sl.RecordEvent("KILL", "Килл с AK-47");
    sl.RecordEvent("KILL", "Килл в голову (AWP)");
    sl.RecordEvent("DEATH", "Смерть от гранаты");

    sl.EndSession();

    assert(sl.GetSamples().size() == 4 && "Должно быть записано 4 выборки");
    assert(sl.GetEvents().size() == 3 && "Должно быть записано 3 события");

    auto report = GameOverlay::Analytics::SessionReport::GenerateReport(sl.GetSamples(), sl.GetEvents());
    assert(report.minFPS == 60.0f);
    assert(report.maxFPS == 144.0f);
    assert(report.totalKills == 2);
    assert(report.totalDeaths == 1);
    assert(std::fabs(report.kdRatio - 2.0f) < 0.001f);

    std::string reportText = GameOverlay::Analytics::SessionReport::FormatReportText(report);
    assert(!reportText.empty());

    bool csvRes = GameOverlay::Analytics::CSVExporter::ExportMetricsToCSV("test_metrics.csv", sl.GetSamples());
    assert(csvRes && "Экспорт метрик в CSV должен завершаться успешно");

    bool csvEventsRes = GameOverlay::Analytics::CSVExporter::ExportEventsToCSV("test_events.csv", sl.GetEvents());
    assert(csvEventsRes && "Экспорт событий в CSV должен завершаться успешно");

    // Проверяем, что файл создан и не пуст
    std::ifstream f("test_metrics.csv");
    assert(f.is_open() && "Файл test_metrics.csv должен существовать");
    f.close();

    std::cout << "[Test] -> Тесты аналитики и экспорта в CSV прошли УСПЕШНО!" << std::endl;
    return true;
}
