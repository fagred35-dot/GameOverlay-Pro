// ==============================================================================
// GameOverlay Pro — AlarmWidget.cpp
// Реализация будильника со звуковой сигнализацией по расписанию
// ==============================================================================

#include "widgets/AlarmWidget.h"
#include "third_party/miniaudio.h"
#include "utils/Logger.h"
#include <chrono>
#include <ctime>
#include <cstdio>

namespace GameOverlay::Widgets {

    AlarmWidget::AlarmWidget()
        : IWidget("alarm", "Будильник (Alarm Clock)") {
        posX_ = 1000.0f;
        posY_ = 20.0f;
        width_ = 160.0f;
        height_ = 50.0f;
        color_[0] = 1.0f; color_[1] = 0.3f; color_[2] = 0.3f; color_[3] = 1.0f;
    }

    void AlarmWidget::Init() {
        ringing_ = false;
        alreadyTriggeredToday_ = false;
        Utils::Logger::GetInstance().Info("Инициализирован AlarmWidget [" +
                                          std::to_string(targetHour_) + ":" +
                                          std::to_string(targetMinute_) + "]");
    }

    void AlarmWidget::SetAlarmTime(int hour, int minute) {
        targetHour_ = hour;
        targetMinute_ = minute;
        alreadyTriggeredToday_ = false;
        ringing_ = false;
    }

    void AlarmWidget::StopRinging() {
        ringing_ = false;
    }

    void AlarmWidget::TriggerAlarm() {
        Utils::Logger::GetInstance().Info("Сработал будильник! Время: " +
                                          std::to_string(targetHour_) + ":" +
                                          std::to_string(targetMinute_));
        ringing_ = true;
        alreadyTriggeredToday_ = true;

        ma_engine engine;
        if (ma_engine_init(nullptr, &engine) == 0) {
            ma_engine_play_sound(&engine, alertSoundPath_.c_str(), nullptr);
            ma_engine_uninit(&engine);
        }
    }

    void AlarmWidget::Update(float dt) {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        std::tm tm_buf{};
#if defined(_MSC_VER)
        localtime_s(&tm_buf, &t);
#else
        localtime_r(&t, &tm_buf);
#endif
        if (tm_buf.tm_hour == targetHour_ && tm_buf.tm_min == targetMinute_) {
            if (!alreadyTriggeredToday_ && !ringing_) {
                TriggerAlarm();
            }
        } else {
            // Новый день или другая минута - сбрасываем флаг
            if (tm_buf.tm_min != targetMinute_) {
                alreadyTriggeredToday_ = false;
            }
        }
    }

    void AlarmWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 textCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.10f, 0.75f * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 4.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), textCol, 4.0f, 0, 1.0f);

        char buf[64];
        snprintf(buf, sizeof(buf), "АЛЕРТ: %02d:%02d", targetHour_, targetMinute_);
        drawList->AddText(ImVec2(pos.x + 25.0f, pos.y + 16.0f), textCol, buf);
    }

    void AlarmWidget::RenderProperties() {
        ImGui::Text("Настройки будильника");
        ImGui::Separator();
        ImGui::SliderInt("Часы", &targetHour_, 0, 23);
        ImGui::SliderInt("Минуты", &targetMinute_, 0, 59);
        if (ringing_ && ImGui::Button("Отключить звонок")) {
            StopRinging();
        }
        ImGui::ColorEdit4("Цвет индикатора", color_);
    }

    void AlarmWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["hour"] = targetHour_;
        config["minute"] = targetMinute_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void AlarmWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", false);
        posX_ = config.value("x", 1000.0f);
        posY_ = config.value("y", 20.0f);
        targetHour_ = config.value("hour", 22);
        targetMinute_ = config.value("minute", 0);
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Widgets
