#ifndef GAMEOVERLAY_ALARM_WIDGET_H
#define GAMEOVERLAY_ALARM_WIDGET_H

// ==============================================================================
// GameOverlay Pro — AlarmWidget.h
// Будильник для игроков и стримеров: срабатывание в заданные часы и минуты
// со звуковым оповещением и мигающим индикатором.
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>

namespace GameOverlay::Widgets {

    class AlarmWidget : public IWidget {
    public:
        AlarmWidget();
        ~AlarmWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        void SetAlarmTime(int hour, int minute);
        bool IsRinging() const { return ringing_; }
        void StopRinging();

    private:
        void TriggerAlarm();

        int targetHour_ = 22;
        int targetMinute_ = 0;
        bool ringing_ = false;
        bool alreadyTriggeredToday_ = false;
        std::string alertSoundPath_ = "assets/sounds/alert.wav";
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_ALARM_WIDGET_H
