// ==============================================================================
// GameOverlay Pro — SpotifyWidget.cpp
// Реализация виджета Now Playing для музыки в игре
// ==============================================================================

#include "integrations/SpotifyWidget.h"
#include "utils/Logger.h"
#include <cstdio>

namespace GameOverlay::Integrations {

    SpotifyWidget::SpotifyWidget()
        : Widgets::IWidget("spotify", "Spotify (Now Playing)") {
        posX_ = 20.0f;
        posY_ = 950.0f;
        width_ = 280.0f;
        height_ = 75.0f;
        color_[0] = 0.1f; color_[1] = 0.85f; color_[2] = 0.4f; color_[3] = 0.95f;
    }

    void SpotifyWidget::Init() {
        Utils::Logger::GetInstance().Info("Инициализирован SpotifyWidget");
    }

    void SpotifyWidget::SetTrackInfo(const std::string& track, const std::string& artist, float durationSec) {
        track_ = track;
        artist_ = artist;
        durationSec_ = durationSec;
        currentPositionSec_ = 0.0f;
    }

    void SpotifyWidget::PlayPause() {
        playing_ = !playing_;
        Utils::Logger::GetInstance().Info(std::string("Spotify: ") + (playing_ ? "Play" : "Pause"));
    }

    void SpotifyWidget::NextTrack() {
        Utils::Logger::GetInstance().Info("Spotify: Next Track");
    }

    void SpotifyWidget::PrevTrack() {
        Utils::Logger::GetInstance().Info("Spotify: Previous Track");
    }

    void SpotifyWidget::Update(float dt) {
        if (playing_) {
            currentPositionSec_ += dt;
            if (currentPositionSec_ > durationSec_) {
                currentPositionSec_ = 0.0f;
            }
        }
    }

    void SpotifyWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.10f, 0.85f * alpha_));
        ImU32 accentCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 textCol = ImGui::GetColorU32(ImVec4(0.95f, 0.95f, 0.95f, 1.0f * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 8.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), accentCol, 8.0f, 0, 1.5f);

        drawList->AddText(ImVec2(pos.x + 12.0f, pos.y + 10.0f), accentCol, "SPOTIFY - NOW PLAYING");
        drawList->AddText(ImVec2(pos.x + 15.0f, pos.y + 28.0f), textCol, (artist_ + " - " + track_).c_str());

        // Прогресс-бар трека
        float progW = width_ - 30.0f;
        float ratio = (durationSec_ > 0.0f) ? (currentPositionSec_ / durationSec_) : 0.0f;
        float barY = pos.y + 55.0f;
        drawList->AddRectFilled(ImVec2(pos.x + 15.0f, barY), ImVec2(pos.x + 15.0f + progW, barY + 4.0f),
                                ImGui::GetColorU32(ImVec4(0.3f, 0.3f, 0.3f, 0.7f)), 2.0f);
        drawList->AddRectFilled(ImVec2(pos.x + 15.0f, barY), ImVec2(pos.x + 15.0f + progW * ratio, barY + 4.0f),
                                accentCol, 2.0f);
    }

    void SpotifyWidget::RenderProperties() {
        ImGui::Text("Настройки Spotify Now Playing");
        ImGui::Separator();
        if (ImGui::Button(playing_ ? "Пауза" : "Воспроизведение")) {
            PlayPause();
        }
        ImGui::SameLine();
        if (ImGui::Button("Следующий трек")) NextTrack();
        ImGui::ColorEdit4("Цвет акцента", color_);
    }

    void SpotifyWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void SpotifyWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", true);
        posX_ = config.value("x", 20.0f);
        posY_ = config.value("y", 950.0f);
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Integrations
