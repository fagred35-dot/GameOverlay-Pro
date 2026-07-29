#ifndef GAMEOVERLAY_KEYBOARD_WIDGET_H
#define GAMEOVERLAY_KEYBOARD_WIDGET_H

// ==============================================================================
// GameOverlay Pro — KeyboardWidget.h
// Экранная клавиатура: отображение нажатых клавиш (W, A, S, D, Space, Shift,
// ЛКМ, ПКМ) поверх игры. Идеально для стримов и демонстраций.
// ==============================================================================

#include "widgets/IWidget.h"
#include <map>
#include <string>

namespace GameOverlay::Widgets {

    class KeyboardWidget : public IWidget {
    public:
        KeyboardWidget();
        ~KeyboardWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        void SetKeyState(const std::string& keyName, bool pressed);
        bool IsKeyPressed(const std::string& keyName) const;

        bool IsShowingMouse() const { return showMouse_; }
        void SetShowMouse(bool show) { showMouse_ = show; }

    private:
        void DrawKeyBox(ImDrawList* drawList, const char* label, float x, float y, float w, float h, bool pressed);

        std::map<std::string, bool> keyStates_;
        bool showMouse_ = true;
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_KEYBOARD_WIDGET_H
