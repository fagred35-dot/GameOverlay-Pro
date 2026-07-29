#ifndef GAMEOVERLAY_MONITOR_SELECTOR_H
#define GAMEOVERLAY_MONITOR_SELECTOR_H

// ==============================================================================
// GameOverlay Pro — MonitorSelector.h
// Обнаружение и управление мониторами через WinAPI EnumDisplayMonitors.
// Позволяет размещать виджеты и оверлей на любом выбранном дисплее.
// ==============================================================================

#include "core/PlatformHeaders.h"
#include <string>
#include <vector>

namespace GameOverlay::Editor {

    struct MonitorInfo {
        int id = 0;
        std::string name;
        RECT bounds;
        RECT workArea;
        bool isPrimary = false;
    };

    class MonitorSelector {
    public:
        static MonitorSelector& GetInstance();

        // Обновляет список мониторов системы
        void RefreshMonitors();

        const std::vector<MonitorInfo>& GetMonitors() const;
        const MonitorInfo& GetMonitor(int id) const;
        const MonitorInfo& GetPrimaryMonitor() const;

        // Корректирует координаты виджета с учетом выбранного монитора
        void ClampToBounds(int monitorId, float& x, float& y, float width, float height) const;

    private:
        MonitorSelector();
        ~MonitorSelector() = default;

        static BOOL CALLBACK EnumMonitorsProc(HMONITOR hMonitor, HDC hdcMonitor, RECT* lprcMonitor, LPARAM dwData);

        std::vector<MonitorInfo> monitors_;
        MonitorInfo fallbackMonitor_;
    };

} // namespace GameOverlay::Editor

#endif // GAMEOVERLAY_MONITOR_SELECTOR_H
