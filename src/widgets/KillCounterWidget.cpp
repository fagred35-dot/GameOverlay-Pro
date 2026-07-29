// ==============================================================================
// GameOverlay Pro — KillCounterWidget.cpp
// Реализация счетчика K/D и интеграция с аналитикой сессии
// ==============================================================================

#include "widgets/KillCounterWidget.h"
#include "analytics/SessionLogger.h"
#include "utils/Logger.h"
#include <cstdio>

namespace GameOverlay::Widgets {

    KillCounterWidget::KillCounterWidget()
        : IWidget("kill_counter", "Счетчик киллов / K/D (Kill Counter)") {
        posX_ = 20.0f;
        posY_ = 250.0f;
        width_ = 200.0f;
        height_ = 75.0f;
        color_[0] = 1.0f; color_[1] = 0.3f; color_[2] = 0.3f; color_[3] = 1.0f;
    }

    void KillCounterWidget::Init() {
        kills_ = 0;
        deaths_ = 0;
        Utils::Logger::GetInstance().Info("Инициализирован KillCounterWidget");
    }

    void KillCounterWidget::Update(float dt) {
        // Управляется сигналами от HotkeyManager
    }

    void KillCounterWidget::AddKill() {
        kills_++;
        Analytics::SessionLogger::GetInstance().RecordEvent("KILL", "Килл зарегистрирован (Всего: " +
                                                            std::to_string(kills_) + ")");
        Utils::Logger::GetInstance().Info("Килл добавлен! Текущий счет: " + std::to_string(kills_) +
                                          "/" + std::to_string(deaths_));
    }

    void KillCounterWidget::AddDeath() {
        deaths_++;
        Analytics::SessionLogger::GetInstance().RecordEvent("DEATH", "Смерть зарегистрирована (Всего: " +
                                                            std::to_string(deaths_) + ")");
        Utils::Logger::GetInstance().Info("Смерть добавлена! Текущий счет: " + std::to_string(kills_) +
                                          "/" + std::to_string(deaths_));
    }

    void KillCounterWidget::Reset() {
        kills_ = 0;
        deaths_ = 0;
        Utils::Logger::GetInstance().Info("Счетчик K/D сброшен");
    }

    float KillCounterWidget::GetKdRatio() const {
        if (deaths_ > 0) {
            return static_cast<float>(kills_) / static_cast<float>(deaths_);
        }
        return static_cast<float>(kills_);
    }

    void KillCounterWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 textCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.10f, 0.75f * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 6.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), textCol, 6.0f, 0, 1.0f);

        char buf[128];
        snprintf(buf, sizeof(buf), "KILLS: %d | DEATHS: %d", kills_, deaths_);
        drawList->AddText(ImVec2(pos.x + 12.0f, pos.y + 14.0f), textCol, buf);

        snprintf(buf, sizeof(buf), "K/D RATIO: %.2f", GetKdRatio());
        drawList->AddText(ImVec2(pos.x + 12.0f, pos.y + 40.0f), textCol, buf);
    }

    void KillCounterWidget::RenderProperties() {
        ImGui::Text("Настройки счетчика K/D");
        ImGui::Separator();
        if (ImGui::Button("Добавить килл (+K)")) AddKill();
        ImGui::SameLine();
        if (ImGui::Button("Добавить смерть (+D)")) AddDeath();
        ImGui::SameLine();
        if (ImGui::Button("Сбросить")) Reset();
        ImGui::ColorEdit4("Цвет текста", color_);
    }

    void KillCounterWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["hotkey_kill"] = hotkeyAddKill_;
        config["hotkey_death"] = hotkeyAddDeath_;
        config["hotkey_reset"] = hotkeyReset_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void KillCounterWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", true);
        posX_ = config.value("x", 20.0f);
        posY_ = config.value("y", 250.0f);
        hotkeyAddKill_ = config.value("hotkey_kill", "Alt+K");
        hotkeyAddDeath_ = config.value("hotkey_death", "Alt+D");
        hotkeyReset_ = config.value("hotkey_reset", "Alt+R");
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Widgets
