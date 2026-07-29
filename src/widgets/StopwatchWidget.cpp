// ==============================================================================
// GameOverlay Pro — StopwatchWidget.cpp
// Реализация секундомера с регистрацией кругов (Lap times)
// ==============================================================================

#include "widgets/StopwatchWidget.h"
#include "utils/Logger.h"
#include <cstdio>

namespace GameOverlay::Widgets {

    StopwatchWidget::StopwatchWidget()
        : IWidget("stopwatch", "Секундомер (Stopwatch & Laps)") {
        posX_ = 1500.0f;
        posY_ = 700.0f;
        width_ = 180.0f;
        height_ = 70.0f;
        color_[0] = 0.7f; color_[1] = 0.9f; color_[2] = 1.0f; color_[3] = 0.95f;
    }

    void StopwatchWidget::Init() {
        elapsedSec_ = 0.0f;
        running_ = false;
        laps_.clear();
        Utils::Logger::GetInstance().Info("Инициализирован StopwatchWidget");
    }

    void StopwatchWidget::Update(float dt) {
        if (running_) {
            elapsedSec_ += dt;
        }
    }

    void StopwatchWidget::Start() {
        running_ = true;
    }

    void StopwatchWidget::Pause() {
        running_ = false;
    }

    void StopwatchWidget::Reset() {
        running_ = false;
        elapsedSec_ = 0.0f;
        laps_.clear();
    }

    void StopwatchWidget::RecordLap() {
        if (running_ || elapsedSec_ > 0.0f) {
            laps_.push_back(elapsedSec_);
            Utils::Logger::GetInstance().Debug("Круг зафиксирован: " + std::to_string(elapsedSec_) + " с");
        }
    }

    void StopwatchWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 textCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.10f, 0.75f * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 4.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), textCol, 4.0f, 0, 1.0f);

        int min = static_cast<int>(elapsedSec_) / 60;
        int sec = static_cast<int>(elapsedSec_) % 60;
        int msec = static_cast<int>((elapsedSec_ - static_cast<float>(min * 60 + sec)) * 100.0f);

        char buf[64];
        snprintf(buf, sizeof(buf), "%02d:%02d.%02d", min, sec, msec);
        drawList->AddText(ImVec2(pos.x + 40.0f, pos.y + 12.0f), textCol, buf);

        snprintf(buf, sizeof(buf), "Кругов: %d", static_cast<int>(laps_.size()));
        drawList->AddText(ImVec2(pos.x + 40.0f, pos.y + 35.0f), textCol, buf);
    }

    void StopwatchWidget::RenderProperties() {
        ImGui::Text("Настройки секундомера");
        ImGui::Separator();
        if (ImGui::Button("Старт")) Start();
        ImGui::SameLine();
        if (ImGui::Button("Пауза")) Pause();
        ImGui::SameLine();
        if (ImGui::Button("Сброс")) Reset();
        if (ImGui::Button("Отсечка круга (Lap)")) RecordLap();
        ImGui::ColorEdit4("Цвет текста", color_);
    }

    void StopwatchWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void StopwatchWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", false);
        posX_ = config.value("x", 1500.0f);
        posY_ = config.value("y", 700.0f);
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Widgets
