// ==============================================================================
// GameOverlay Pro — TimerWidget.cpp
// Реализация таймера обратного отсчета со звуковыми оповещениями
// ==============================================================================

#include "widgets/TimerWidget.h"
#include "third_party/miniaudio.h"
#include "utils/Logger.h"
#include <cstdio>

namespace GameOverlay::Widgets {

    TimerWidget::TimerWidget()
        : IWidget("timer", "Таймер обратного отсчета") {
        posX_ = 800.0f;
        posY_ = 20.0f;
        width_ = 160.0f;
        height_ = 45.0f;
        color_[0] = 1.0f; color_[1] = 0.5f; color_[2] = 0.0f; color_[3] = 1.0f;
    }

    void TimerWidget::Init() {
        remainingSec_ = durationSec_;
        Utils::Logger::GetInstance().Info("Инициализирован TimerWidget [duration=" + std::to_string(durationSec_) + "s]");
    }

    void TimerWidget::Update(float dt) {
        if (!running_) {
            return;
        }

        remainingSec_ -= dt;
        if (remainingSec_ <= 0.0f) {
            remainingSec_ = 0.0f;
            running_ = false;
            if (!alerted_) {
                alerted_ = true;
                PlayAlertSound();
            }
        }
    }

    void TimerWidget::StartTimer(float durationSec) {
        durationSec_ = durationSec;
        remainingSec_ = durationSec_;
        running_ = true;
        alerted_ = false;
        Utils::Logger::GetInstance().Info("Запущен таймер на " + std::to_string(durationSec) + " сек");
    }

    void TimerWidget::StopTimer() {
        running_ = false;
    }

    void TimerWidget::ResetTimer() {
        remainingSec_ = durationSec_;
        running_ = false;
        alerted_ = false;
    }

    void TimerWidget::PlayAlertSound() {
        Utils::Logger::GetInstance().Info("Таймер истек! Воспроизведение звука: " + alertSoundPath_);
        ma_engine engine;
        if (ma_engine_init(nullptr, &engine) == 0) {
            ma_engine_play_sound(&engine, alertSoundPath_.c_str(), nullptr);
            ma_engine_uninit(&engine);
        }
    }

    void TimerWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 textCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.10f, 0.75f * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 4.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), textCol, 4.0f, 0, 1.0f);

        int min = static_cast<int>(remainingSec_) / 60;
        int sec = static_cast<int>(remainingSec_) % 60;
        int msec = static_cast<int>((remainingSec_ - static_cast<float>(min * 60 + sec)) * 100.0f);

        char buf[64];
        snprintf(buf, sizeof(buf), "%02d:%02d.%02d", min, sec, msec);
        drawList->AddText(ImVec2(pos.x + 35.0f, pos.y + 12.0f), textCol, buf);
    }

    void TimerWidget::RenderProperties() {
        ImGui::Text("Настройки таймера");
        ImGui::Separator();
        ImGui::SliderFloat("Длительность (сек)", &durationSec_, 1.0f, 3600.0f, "%.0f");
        if (ImGui::Button("Старт / Перезапуск")) {
            StartTimer(durationSec_);
        }
        ImGui::ColorEdit4("Цвет цифр", color_);
    }

    void TimerWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["duration_sec"] = durationSec_;
        config["alert_sound"] = alertSoundPath_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void TimerWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", false);
        posX_ = config.value("x", 800.0f);
        posY_ = config.value("y", 20.0f);
        durationSec_ = config.value("duration_sec", 60.0f);
        alertSoundPath_ = config.value("alert_sound", "assets/sounds/alert.wav");
        remainingSec_ = durationSec_;
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Widgets
