#ifndef GAMEOVERLAY_DISCORD_RPC_H
#define GAMEOVERLAY_DISCORD_RPC_H

// ==============================================================================
// GameOverlay Pro — DiscordRPC.h
// Интеграция Discord Rich Presence: трансляция статуса игры, отображение
// голосового канала и списка друзей в сети поверх экрана.
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>
#include <vector>

namespace GameOverlay::Integrations {

    struct DiscordFriend {
        std::string username;
        std::string status; // "Online", "In Game", "DND"
    };

    class DiscordRPC : public Widgets::IWidget {
    public:
        DiscordRPC();
        ~DiscordRPC() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        void SetActivity(const std::string& state, const std::string& details);
        void SetVoiceChannel(const std::string& channelName, const std::vector<std::string>& participants);

        const std::string& GetActivityState() const { return activityState_; }
        const std::string& GetVoiceChannel() const { return voiceChannel_; }

    private:
        std::string activityState_ = "In competitive match";
        std::string activityDetails_ = "Playing CS2 (Overpass)";
        std::string voiceChannel_ = "Squad #1";
        std::vector<std::string> voiceParticipants_ = { "You (Muted)", "Alex", "Ghost_21" };
        bool showVoiceOverlay_ = true;
    };

} // namespace GameOverlay::Integrations

#endif // GAMEOVERLAY_DISCORD_RPC_H
