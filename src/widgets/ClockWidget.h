#ifndef GAMEOVERLAY_CLOCK_WIDGET_H
#define GAMEOVERLAY_CLOCK_WIDGET_H

// ==============================================================================
// GameOverlay Pro — ClockWidget.h
// Виджет системных часов с поддержкой формата 12/24 часа, даты и выбора
// часового пояса (+/- часов к UTC/местному времени).
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>

namespace GameOverlay::Widgets {

    class ClockWidget : public IWidget {
    public:
        ClockWidget();
        ~ClockWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        bool Is24HourFormat() const { return format24h_; }
        void Set24HourFormat(bool format24) { format24h_ = format24; }

        bool IsShowingDate() const { return showDate_; }
        void SetShowingDate(bool showDate) { showDate_ = showDate; }

        int GetTimezoneOffsetHours() const { return tzOffsetHours_; }
        void SetTimezoneOffsetHours(int offset) { tzOffsetHours_ = offset; }

    private:
        bool format24h_ = true;
        bool showDate_ = false;
        int tzOffsetHours_ = 0; // смещение от системного времени
        std::string timeStr_;
        std::string dateStr_;
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_CLOCK_WIDGET_H
