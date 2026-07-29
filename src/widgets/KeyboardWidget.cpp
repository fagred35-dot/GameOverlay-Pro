// ==============================================================================
// GameOverlay Pro — KeyboardWidget.cpp
// Реализация визуального отображения клавиатуры и мыши для стримеров
// ==============================================================================

#include "widgets/KeyboardWidget.h"
#include "utils/Logger.h"

namespace GameOverlay::Widgets {

    KeyboardWidget::KeyboardWidget()
        : IWidget("keyboard_display", "Экранная клавиатура (Key Display)") {
        posX_ = 1500.0f;
        posY_ = 820.0f;
        width_ = 200.0f;
        height_ = 120.0f;
        color_[0] = 0.9f; color_[1] = 0.9f; color_[2] = 0.9f; color_[3] = 0.9f;
    }

    void KeyboardWidget::Init() {
        keyStates_["W"] = false;
        keyStates_["A"] = false;
        keyStates_["S"] = false;
        keyStates_["D"] = false;
        keyStates_["SPACE"] = false;
        keyStates_["LMB"] = false;
        keyStates_["RMB"] = false;
        Utils::Logger::GetInstance().Info("Инициализирован KeyboardWidget");
    }

    void KeyboardWidget::Update(float dt) {
        // Состояние клавиш обновляется из InputManager или хоткеев
    }

    void KeyboardWidget::SetKeyState(const std::string& keyName, bool pressed) {
        keyStates_[keyName] = pressed;
    }

    bool KeyboardWidget::IsKeyPressed(const std::string& keyName) const {
        auto it = keyStates_.find(keyName);
        return (it != keyStates_.end() && it->second);
    }

    void KeyboardWidget::DrawKeyBox(ImDrawList* drawList, const char* label, float x, float y,
                                    float w, float h, bool pressed) {
        if (!drawList) return;

        ImU32 textCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 fillCol = pressed ?
            ImGui::GetColorU32(ImVec4(0.2f, 0.7f, 1.0f, 0.85f * alpha_)) :
            ImGui::GetColorU32(ImVec4(0.12f, 0.12f, 0.16f, 0.65f * alpha_));

        drawList->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), fillCol, 4.0f);
        drawList->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), textCol, 4.0f, 0, 1.0f);

        // Центрируем подпись
        drawList->AddText(ImVec2(x + (w * 0.35f), y + (h * 0.3f)), textCol, label);
    }

    void KeyboardWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        float x = posX_;
        float y = posY_;

        // W, A, S, D
        DrawKeyBox(drawList, "W", x + 50.0f, y, 40.0f, 35.0f, IsKeyPressed("W"));
        DrawKeyBox(drawList, "A", x + 5.0f,  y + 40.0f, 40.0f, 35.0f, IsKeyPressed("A"));
        DrawKeyBox(drawList, "S", x + 50.0f, y + 40.0f, 40.0f, 35.0f, IsKeyPressed("S"));
        DrawKeyBox(drawList, "D", x + 95.0f, y + 40.0f, 40.0f, 35.0f, IsKeyPressed("D"));

        // SPACE
        DrawKeyBox(drawList, "SPACE", x + 5.0f, y + 80.0f, 130.0f, 30.0f, IsKeyPressed("SPACE"));

        if (showMouse_) {
            // LMB, RMB
            DrawKeyBox(drawList, "L", x + 145.0f, y,        40.0f, 50.0f, IsKeyPressed("LMB"));
            DrawKeyBox(drawList, "R", x + 145.0f, y + 55.0f, 40.0f, 55.0f, IsKeyPressed("RMB"));
        }
    }

    void KeyboardWidget::RenderProperties() {
        ImGui::Text("Настройки экранной клавиатуры");
        ImGui::Separator();
        ImGui::Checkbox("Отображать мышь (LMB/RMB)", &showMouse_);
        ImGui::ColorEdit4("Цвет текста", color_);
    }

    void KeyboardWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["show_mouse"] = showMouse_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void KeyboardWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", true);
        posX_ = config.value("x", 1500.0f);
        posY_ = config.value("y", 820.0f);
        showMouse_ = config.value("show_mouse", true);
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Widgets
