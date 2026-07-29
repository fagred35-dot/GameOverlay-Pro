#ifndef GAMEOVERLAY_SYSTEM_MONITOR_WIDGET_H
#define GAMEOVERLAY_SYSTEM_MONITOR_WIDGET_H

// ==============================================================================
// GameOverlay Pro — SystemMonitorWidget.h
// Системный монитор: использование PDH (Performance Data Helper) для CPU,
// NVAPI/ADL для GPU, GlobalMemoryStatusEx для RAM, а также мониторинг сети
// (пинг и скорость передачи).
// ==============================================================================

#include "widgets/IWidget.h"
#include "core/PlatformHeaders.h"

namespace GameOverlay::Widgets {

    class SystemMonitorWidget : public IWidget {
    public:
        SystemMonitorWidget();
        ~SystemMonitorWidget() override;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        float GetCpuUsage() const { return cpuUsage_; }
        float GetCpuTemp() const { return cpuTemp_; }
        float GetGpuUsage() const { return gpuUsage_; }
        float GetGpuTemp() const { return gpuTemp_; }
        float GetGpuVramMB() const { return gpuVramUsedMB_; }
        float GetRamUsageMB() const { return ramUsedMB_; }
        float GetPingMs() const { return pingMs_; }
        float GetNetworkSpeedKBs() const { return netSpeedKBs_; }

    private:
        void QuerySystemStats();
        void InitPdhCounters();
        void ClosePdhCounters();

        float cpuUsage_ = 25.0f;
        float cpuTemp_ = 55.0f;
        float gpuUsage_ = 75.0f;
        float gpuTemp_ = 65.0f;
        float gpuVramUsedMB_ = 3500.0f;
        float ramUsedMB_ = 8192.0f;
        float ramTotalMB_ = 16384.0f;
        float pingMs_ = 24.0f;
        float netSpeedKBs_ = 128.5f;

        float updateTimer_ = 0.0f;
        float updateInterval_ = 1.0f; // обновление раз в секунду для экономии CPU

        bool showCpu_ = true;
        bool showGpu_ = true;
        bool showRam_ = true;
        bool showNetwork_ = true;

        PDH_HQUERY pdhQuery_ = nullptr;
        PDH_HCOUNTER pdhCpuCounter_ = nullptr;
        bool pdhInitialized_ = false;
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_SYSTEM_MONITOR_WIDGET_H
