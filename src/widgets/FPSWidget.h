#ifndef GAMEOVERLAY_FPS_WIDGET_H
#define GAMEOVERLAY_FPS_WIDGET_H

// ==============================================================================
// GameOverlay Pro — FPSWidget.h
// Виджет мониторинга кадровой частоты игры и оверлея.
// Отображает текущий, средний, минимальный и максимальный FPS, просадки
// 1% Low и 0.1% Low, время кадра (frametime мс) и график FPS.
// ==============================================================================

#include "widgets/IWidget.h"
#include <vector>

namespace GameOverlay::Widgets {

    class FPSWidget : public IWidget {
    public:
        FPSWidget();
        ~FPSWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        void PushFrameTime(float dt);

        float GetCurrentFps() const { return currentFps_; }
        float GetAvgFps() const { return avgFps_; }
        float GetMinFps() const { return minFps_; }
        float GetMaxFps() const { return maxFps_; }
        float GetFps1Low() const { return fps1Low_; }
        float GetFps01Low() const { return fps01Low_; }
        float GetFrameTimeMs() const { return frametimeMs_; }

        bool IsShowingGraph() const { return showGraph_; }
        void SetShowGraph(bool show) { showGraph_ = show; }

    private:
        void RecalculateStats();

        std::vector<float> fpsHistory_;
        std::vector<float> frametimeHistory_;
        size_t historySize_ = 120;

        float currentFps_ = 60.0f;
        float avgFps_ = 60.0f;
        float minFps_ = 60.0f;
        float maxFps_ = 60.0f;
        float fps1Low_ = 60.0f;
        float fps01Low_ = 60.0f;
        float frametimeMs_ = 16.67f;

        bool showGraph_ = true;
        bool showMinMax_ = true;
        bool show01Low_ = true;
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_FPS_WIDGET_H
