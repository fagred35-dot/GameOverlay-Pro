// ==============================================================================
// GameOverlay Pro — MacroWidget.cpp
// Реализация макросов с задержками и индикацией выполнения
// ==============================================================================

#include "widgets/MacroWidget.h"
#include "utils/Logger.h"
#include <cstdio>

namespace GameOverlay::Widgets {

    MacroWidget::MacroWidget()
        : IWidget("macro_controller", "Панель макросов (Macro Controller)") {
        posX_ = 1200.0f;
        posY_ = 400.0f;
        width_ = 200.0f;
        height_ = 90.0f;
        color_[0] = 0.8f; color_[1] = 0.4f; color_[2] = 1.0f; color_[3] = 0.95f;
    }

    void MacroWidget::Init() {
        if (macros_.empty()) {
            MacroSequence def;
            def.name = "Quick Chat GG";
            def.hotkey = "Alt+F1";
            def.actions.push_back({"PRESS_ENTER", 0.05f});
            def.actions.push_back({"TYPE_GG", 0.1f});
            def.actions.push_back({"PRESS_ENTER", 0.0f});
            macros_.push_back(std::move(def));
        }
        Utils::Logger::GetInstance().Info("Инициализирован MacroWidget [макросов=" + std::to_string(macros_.size()) + "]");
    }

    void MacroWidget::AddMacro(const MacroSequence& macro) {
        macros_.push_back(macro);
    }

    void MacroWidget::TriggerMacro(const std::string& name) {
        for (auto& m : macros_) {
            if (m.name == name) {
                m.isRunning = true;
                m.currentActionIdx = 0;
                m.elapsedSec = 0.0f;
                Utils::Logger::GetInstance().Info("Запущен макрос: " + name);
                break;
            }
        }
    }

    void MacroWidget::Update(float dt) {
        for (auto& m : macros_) {
            if (!m.isRunning) continue;

            m.elapsedSec += dt;
            if (m.currentActionIdx < m.actions.size()) {
                const auto& act = m.actions[m.currentActionIdx];
                if (m.elapsedSec >= act.delaySec) {
                    Utils::Logger::GetInstance().Debug("Выполнение шага макроса [" + m.name + "]: " + act.command);
                    m.elapsedSec = 0.0f;
                    m.currentActionIdx++;
                }
            } else {
                m.isRunning = false;
                Utils::Logger::GetInstance().Info("Макрос завершен: " + m.name);
            }
        }
    }

    void MacroWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 textCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.10f, 0.75f * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 4.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), textCol, 4.0f, 0, 1.0f);

        drawList->AddText(ImVec2(pos.x + 10.0f, pos.y + 10.0f), textCol, "МАКРОСЫ:");

        float y = pos.y + 30.0f;
        for (const auto& m : macros_) {
            char buf[128];
            snprintf(buf, sizeof(buf), "%s [%s] %s", m.name.c_str(), m.hotkey.c_str(), m.isRunning ? "(RUN)" : "");
            drawList->AddText(ImVec2(pos.x + 15.0f, y), textCol, buf);
            y += 20.0f;
        }
    }

    void MacroWidget::RenderProperties() {
        ImGui::Text("Настройки макросов");
        ImGui::Separator();
        for (const auto& m : macros_) {
            ImGui::Text("%s -> %s", m.hotkey.c_str(), m.name.c_str());
            ImGui::SameLine();
            if (ImGui::Button(("Запустить##" + m.name).c_str())) {
                const_cast<MacroWidget*>(this)->TriggerMacro(m.name);
            }
        }
        ImGui::ColorEdit4("Цвет текста", color_);
    }

    void MacroWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void MacroWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", false);
        posX_ = config.value("x", 1200.0f);
        posY_ = config.value("y", 400.0f);
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Widgets
