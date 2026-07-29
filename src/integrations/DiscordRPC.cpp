// ==============================================================================
// GameOverlay Pro — DiscordRPC.cpp
// Реализация статусов Discord Rich Presence и виджета голосового чата
// ==============================================================================

#include "integrations/DiscordRPC.h"
#include "utils/Logger.h"
#include <cstdio>

namespace GameOverlay::Integrations {

    DiscordRPC::DiscordRPC()
        : Widgets::IWidget("discord_rpc", "Discord (RPC & Voice Channel)") {
        posX_ = 20.0f;
        posY_ = 350.0f;
        width_ = 220.0f;
        height_ = 100.0f;
        color_[0] = 0.45f; color_[1] = 0.55f; color_[2] = 0.95f; color_[3] = 0.9f;
    }

    void DiscordRPC::Init() {
        Utils::Logger::GetInstance().Info("Инициализирован DiscordRPC [state=" + activityState_ + "]");
    }

    void DiscordRPC::SetActivity(const std::string& state, const std::string& details) {
        activityState_ = state;
        activityDetails_ = details;
        Utils::Logger::GetInstance().Info("Discord RPC статус обновлен: " + state);
    }

    void DiscordRPC::SetVoiceChannel(const std::string& channelName, const std::vector<std::string>& participants) {
        voiceChannel_ = channelName;
        voiceParticipants_ = participants;
    }

    void DiscordRPC::Update(float dt) {
        // Поддержание активности RPC
    }

    void DiscordRPC::Render() {
        if (!enabled_ || !showVoiceOverlay_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.12f, 0.85f * alpha_));
        ImU32 borderCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 6.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), borderCol, 6.0f, 0, 1.5f);

        drawList->AddText(ImVec2(pos.x + 12.0f, pos.y + 8.0f), borderCol, ("VOICE: " + voiceChannel_).c_str());

        float y = pos.y + 28.0f;
        for (const auto& user : voiceParticipants_) {
            drawList->AddText(ImVec2(pos.x + 15.0f, y), borderCol, ("* " + user).c_str());
            y += 20.0f;
        }
    }

    void DiscordRPC::RenderProperties() {
        ImGui::Text("Настройки Discord");
        ImGui::Separator();
        ImGui::Checkbox("Отображать голосовой канал", &showVoiceOverlay_);
        ImGui::ColorEdit4("Цвет текста и рамки", color_);
    }

    void DiscordRPC::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["show_voice"] = showVoiceOverlay_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void DiscordRPC::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", true);
        posX_ = config.value("x", 20.0f);
        posY_ = config.value("y", 350.0f);
        showVoiceOverlay_ = config.value("show_voice", true);
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Integrations
