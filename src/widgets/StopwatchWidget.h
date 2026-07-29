#ifndef GAMEOVERLAY_STOPWATCH_WIDGET_H
#define GAMEOVERLAY_STOPWATCH_WIDGET_H

// ==============================================================================
// GameOverlay Pro — StopwatchWidget.h
// Секундомер с функциями Старт / Стоп, сброса и отсечки кругов (Laps).
// ==============================================================================

#include "widgets/IWidget.h"
#include <vector>

namespace GameOverlay::Widgets {

    class StopwatchWidget : public IWidget {
    public:
        StopwatchWidget();
        ~StopwatchWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        void Start();
        void Pause();
        void Reset();
        void RecordLap();

        float GetElapsedSeconds() const { return elapsedSec_; }
        const std::vector<float>& GetLaps() const { return laps_; }

    private:
        float elapsedSec_ = 0.0f;
        bool running_ = false;
        std::vector<float> laps_;
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_STOPWATCH_WIDGET_H
