#ifndef GAMEOVERLAY_CALCULATOR_WIDGET_H
#define GAMEOVERLAY_CALCULATOR_WIDGET_H

// ==============================================================================
// GameOverlay Pro — CalculatorWidget.h
// Мини-калькулятор поверх экрана для быстрых расчетов в игре
// (например, расчет экономики, урона, таймингов спавна предметов).
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>

namespace GameOverlay::Widgets {

    class CalculatorWidget : public IWidget {
    public:
        CalculatorWidget();
        ~CalculatorWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        void InputChar(char c);
        void Evaluate();
        void Clear();

        const std::string& GetDisplay() const { return display_; }

    private:
        std::string display_ = "0";
        double operand1_ = 0.0;
        char operation_ = ' ';
        bool newEntry_ = true;
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_CALCULATOR_WIDGET_H
