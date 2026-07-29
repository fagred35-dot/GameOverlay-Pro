#ifndef GAMEOVERLAY_KILL_COUNTER_WIDGET_H
#define GAMEOVERLAY_KILL_COUNTER_WIDGET_H

// ==============================================================================
// GameOverlay Pro — KillCounterWidget.h
// Счетчик киллов и смертей с расчетом K/D Ratio, управляемый горячими
// клавишами (Alt+K добавить килл, Alt+D добавить смерть, Alt+R сброс).
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>

namespace GameOverlay::Widgets {

    class KillCounterWidget : public IWidget {
    public:
        KillCounterWidget();
        ~KillCounterWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        void AddKill();
        void AddDeath();
        void Reset();

        int GetKills() const { return kills_; }
        int GetDeaths() const { return deaths_; }
        float GetKdRatio() const;

    private:
        int kills_ = 0;
        int deaths_ = 0;
        std::string hotkeyAddKill_ = "Alt+K";
        std::string hotkeyAddDeath_ = "Alt+D";
        std::string hotkeyReset_ = "Alt+R";
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_KILL_COUNTER_WIDGET_H
