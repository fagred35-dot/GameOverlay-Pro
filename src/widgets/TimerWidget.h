#ifndef GAMEOVERLAY_TIMER_WIDGET_H
#define GAMEOVERLAY_TIMER_WIDGET_H

// ==============================================================================
// GameOverlay Pro — TimerWidget.h
// Виджет таймера обратного отсчета с поддержкой нескольких одновременных
// таймеров и звуковым оповещением (miniaudio) по истечении времени.
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>

namespace GameOverlay::Widgets {

    class TimerWidget : public IWidget {
    public:
        TimerWidget();
        ~TimerWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        void StartTimer(float durationSec);
        void StopTimer();
        void ResetTimer();

        bool IsRunning() const { return running_; }
        float GetRemainingSeconds() const { return remainingSec_; }

    private:
        void PlayAlertSound();

        float durationSec_ = 60.0f;
        float remainingSec_ = 60.0f;
        bool running_ = false;
        bool alerted_ = false;
        std::string alertSoundPath_ = "assets/sounds/alert.wav";
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_TIMER_WIDGET_H
