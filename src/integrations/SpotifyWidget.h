#ifndef GAMEOVERLAY_SPOTIFY_WIDGET_H
#define GAMEOVERLAY_SPOTIFY_WIDGET_H

// ==============================================================================
// GameOverlay Pro — SpotifyWidget.h
// Интеграция Now Playing (Spotify / Media Player): отображение текущего
// трека, исполнителя, прогресса и управление воспроизведением.
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>

namespace GameOverlay::Integrations {

    class SpotifyWidget : public Widgets::IWidget {
    public:
        SpotifyWidget();
        ~SpotifyWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        void SetTrackInfo(const std::string& track, const std::string& artist, float durationSec);
        void PlayPause();
        void NextTrack();
        void PrevTrack();

        bool IsPlaying() const { return playing_; }
        const std::string& GetTrackName() const { return track_; }
        const std::string& GetArtistName() const { return artist_; }

    private:
        std::string track_ = "The Rebel Path";
        std::string artist_ = "P. T. Adamczyk";
        float durationSec_ = 250.0f;
        float currentPositionSec_ = 105.0f;
        bool playing_ = true;
    };

} // namespace GameOverlay::Integrations

#endif // GAMEOVERLAY_SPOTIFY_WIDGET_H
