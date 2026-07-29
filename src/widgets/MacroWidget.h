#ifndef GAMEOVERLAY_MACRO_WIDGET_H
#define GAMEOVERLAY_MACRO_WIDGET_H

// ==============================================================================
// GameOverlay Pro — MacroWidget.h
// Виджет управления быстрыми макросами (последовательности действий/команд,
// задержки и привязки к глобальным хоткеям).
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>
#include <vector>

namespace GameOverlay::Widgets {

    struct MacroAction {
        std::string command;
        float delaySec = 0.0f;
    };

    struct MacroSequence {
        std::string name;
        std::string hotkey;
        std::vector<MacroAction> actions;
        bool isRunning = false;
        size_t currentActionIdx = 0;
        float elapsedSec = 0.0f;
    };

    class MacroWidget : public IWidget {
    public:
        MacroWidget();
        ~MacroWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        void AddMacro(const MacroSequence& macro);
        void TriggerMacro(const std::string& name);

        const std::vector<MacroSequence>& GetMacros() const { return macros_; }

    private:
        std::vector<MacroSequence> macros_;
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_MACRO_WIDGET_H
