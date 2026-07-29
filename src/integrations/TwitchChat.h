#ifndef GAMEOVERLAY_TWITCH_CHAT_H
#define GAMEOVERLAY_TWITCH_CHAT_H

// ==============================================================================
// GameOverlay Pro — TwitchChat.h
// Интеграция с Twitch IRC чатом через WebSocket. Парсинг сообщений,
// отображение бейджей (модератор, VIP, саб), значков и эмодзи.
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>
#include <vector>
#include <mutex>

namespace GameOverlay::Integrations {

    struct ChatMessage {
        std::string username;
        std::string text;
        std::vector<std::string> badges;
        float timestamp = 0.0f;
    };

    class TwitchChat : public Widgets::IWidget {
    public:
        TwitchChat();
        ~TwitchChat() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        bool Connect(const std::string& channel, const std::string& token = "");
        void Disconnect();
        bool IsConnected() const { return connected_; }

        // Добавление сообщения в буфер (вызывается из парсера или тестов)
        void PushMessage(const std::string& username, const std::string& text, const std::vector<std::string>& badges = {});
        
        // Разбор строки протокола Twitch IRC (PRIVMSG с тегами)
        static ChatMessage ParseIrcMessage(const std::string& ircLine);

        const std::vector<ChatMessage>& GetMessages() const { return messages_; }

    private:
        std::string channel_ = "streamer_channel";
        std::string token_;
        bool connected_ = false;
        bool showBadges_ = true;
        size_t maxMessages_ = 15;

        std::vector<ChatMessage> messages_;
        mutable std::mutex mutex_;
    };

} // namespace GameOverlay::Integrations

#endif // GAMEOVERLAY_TWITCH_CHAT_H
