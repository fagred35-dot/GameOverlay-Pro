// ==============================================================================
// GameOverlay Pro — MonitorSelector.cpp
// Реализация сканирования мониторов и ограничения координат виджетов
// ==============================================================================

#include "editor/MonitorSelector.h"
#include "utils/Logger.h"

namespace GameOverlay::Editor {

    MonitorSelector& MonitorSelector::GetInstance() {
        static MonitorSelector instance;
        return instance;
    }

    MonitorSelector::MonitorSelector() {
        fallbackMonitor_.id = 0;
        fallbackMonitor_.name = "Default Display";
        fallbackMonitor_.bounds = {0, 0, 1920, 1080};
        fallbackMonitor_.workArea = {0, 0, 1920, 1040};
        fallbackMonitor_.isPrimary = true;

        RefreshMonitors();
    }

    BOOL CALLBACK MonitorSelector::EnumMonitorsProc(HMONITOR hMonitor, HDC hdcMonitor, RECT* lprcMonitor, LPARAM dwData) {
        auto* selector = reinterpret_cast<MonitorSelector*>(dwData);
        if (!selector || !lprcMonitor) {
            return FALSE;
        }

        MonitorInfo info;
        info.id = static_cast<int>(selector->monitors_.size());
        info.bounds = *lprcMonitor;
        info.workArea = *lprcMonitor;

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        MONITORINFOEXA mi;
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfoA(hMonitor, &mi)) {
            info.bounds = mi.rcMonitor;
            info.workArea = mi.rcWork;
            info.isPrimary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
            info.name = mi.szDevice;
        } else {
            info.name = "Monitor #" + std::to_string(info.id);
        }
#else
        info.name = "Mock Monitor #" + std::to_string(info.id);
        if (info.id == 0) info.isPrimary = true;
#endif

        selector->monitors_.push_back(info);
        return TRUE;
    }

    void MonitorSelector::RefreshMonitors() {
        monitors_.clear();

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        EnumDisplayMonitors(NULL, NULL, EnumMonitorsProc, reinterpret_cast<LPARAM>(this));
#else
        // В режиме кроссплатформенных тестов создаем 2 монитора: Full HD и 4K/дополнительный
        MonitorInfo m1;
        m1.id = 0;
        m1.name = "Primary 1920x1080";
        m1.bounds = {0, 0, 1920, 1080};
        m1.workArea = {0, 0, 1920, 1040};
        m1.isPrimary = true;
        monitors_.push_back(m1);

        MonitorInfo m2;
        m2.id = 1;
        m2.name = "Secondary 1920x1080";
        m2.bounds = {1920, 0, 3840, 1080};
        m2.workArea = {1920, 0, 3840, 1040};
        m2.isPrimary = false;
        monitors_.push_back(m2);
#endif

        if (monitors_.empty()) {
            monitors_.push_back(fallbackMonitor_);
        }

        Utils::Logger::GetInstance().Info("Обнаружено мониторов в системе: " + std::to_string(monitors_.size()));
    }

    const std::vector<MonitorInfo>& MonitorSelector::GetMonitors() const {
        return monitors_;
    }

    const MonitorInfo& MonitorSelector::GetMonitor(int id) const {
        for (const auto& mon : monitors_) {
            if (mon.id == id) {
                return mon;
            }
        }
        return (monitors_.empty() ? fallbackMonitor_ : monitors_[0]);
    }

    const MonitorInfo& MonitorSelector::GetPrimaryMonitor() const {
        for (const auto& mon : monitors_) {
            if (mon.isPrimary) {
                return mon;
            }
        }
        return (monitors_.empty() ? fallbackMonitor_ : monitors_[0]);
    }

    void MonitorSelector::ClampToBounds(int monitorId, float& x, float& y, float width, float height) const {
        const MonitorInfo& mon = GetMonitor(monitorId);
        float left = static_cast<float>(mon.bounds.left);
        float top = static_cast<float>(mon.bounds.top);
        float right = static_cast<float>(mon.bounds.right) - width;
        float bottom = static_cast<float>(mon.bounds.bottom) - height;

        if (right < left) right = left;
        if (bottom < top) bottom = top;

        if (x < left) x = left;
        if (x > right) x = right;
        if (y < top) y = top;
        if (y > bottom) y = bottom;
    }

} // namespace GameOverlay::Editor
