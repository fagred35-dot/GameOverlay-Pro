// ==============================================================================
// GameOverlay Pro — StreamAlerts.cpp
// Реализация системы уведомлений для стримов с очередью и звуками
// ==============================================================================

#include "integrations/StreamAlerts.h"
#include "third_party/miniaudio.h"
#include "analytics/SessionLogger.h"
#include "utils/Logger.h"
#include <cstdio>

namespace GameOverlay::Integrations {

    StreamAlerts::StreamAlerts()
        : Widgets::IWidget("stream_alerts", "Алерты стрима (Donates/Subs/Raids)") {
        posX_ = 800.0f;
        posY_ = 150.0f;
        width_ = 320.0f;
        height_ = 80.0f;
        color_[0] = 1.0f; color_[1] = 0.8f; color_[2] = 0.2f; color_[3] = 1.0f;
    }

    void StreamAlerts::Init() {
        alertQueue_.clear();
        activeAlertValid_ = false;
        Utils::Logger::GetInstance().Info("Инициализирован StreamAlerts");
    }

    void StreamAlerts::TriggerAlert(const std::string& type, const std::string& sender,
                                    const std::string& message, const std::string& amount) {
        std::lock_guard<std::mutex> lock(mutex_);
        StreamAlert al;
        al.type = type;
        al.sender = sender;
        al.message = message;
        al.amount = amount;
        al.durationSec = 5.0f;
        alertQueue_.push_back(std::move(al));

        Analytics::SessionLogger::GetInstance().RecordEvent("ALERT", type + " от " + sender + " (" + amount + ")");
        Utils::Logger::GetInstance().Info("В очередь добавлен алерт: [" + type + "] " + sender);
    }

    void StreamAlerts::PlayAlertSound() {
        ma_engine engine;
        if (ma_engine_init(nullptr, &engine) == 0) {
            ma_engine_play_sound(&engine, soundPath_.c_str(), nullptr);
            ma_engine_uninit(&engine);
        }
    }

    void StreamAlerts::Update(float dt) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (activeAlertValid_) {
            activeTimeRemaining_ -= dt;
            if (activeTimeRemaining_ <= 0.0f) {
                activeAlertValid_ = false;
            }
        } else if (!alertQueue_.empty()) {
            currentAlert_ = alertQueue_.front();
            alertQueue_.erase(alertQueue_.begin());
            activeAlertValid_ = true;
            activeTimeRemaining_ = currentAlert_.durationSec;
            PlayAlertSound();
        }
    }

    void StreamAlerts::Render() {
        if (!enabled_ || !activeAlertValid_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.12f, 0.10f, 0.18f, 0.95f * alpha_));
        ImU32 borderCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 textCol = ImGui::GetColorU32(ImVec4(1.0f, 1.0f, 1.0f, 1.0f * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 10.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), borderCol, 10.0f, 0, 2.0f);

        char buf[128];
        snprintf(buf, sizeof(buf), "[%s] %s %s", currentAlert_.type.c_str(), currentAlert_.sender.c_str(), currentAlert_.amount.c_str());
        drawList->AddText(ImVec2(pos.x + 15.0f, pos.y + 12.0f), borderCol, buf);

        if (!currentAlert_.message.empty()) {
            drawList->AddText(ImVec2(pos.x + 15.0f, pos.y + 40.0f), textCol, currentAlert_.message.c_str());
        }
    }

    void StreamAlerts::RenderProperties() {
        ImGui::Text("Настройки алертов стрима");
        ImGui::Separator();
        if (ImGui::Button("Тестовый донат ($100)")) {
            TriggerAlert("DONATION", "Alex", "Отличный стрим, удачи!", "$100");
        }
        ImGui::ColorEdit4("Цвет рамки алертов", color_);
    }

    void StreamAlerts::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["width"] = width_;
        config["height"] = height_;
        config["sound"] = soundPath_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void StreamAlerts::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", true);
        posX_ = config.value("x", 800.0f);
        posY_ = config.value("y", 150.0f);
        width_ = config.value("width", 320.0f);
        height_ = config.value("height", 80.0f);
        soundPath_ = config.value("sound", "assets/sounds/alert.wav");
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Integrations
