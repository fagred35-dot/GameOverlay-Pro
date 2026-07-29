#ifndef GAMEOVERLAY_YOUTUBE_CHAT_H
#define GAMEOVERLAY_YOUTUBE_CHAT_H

// ==============================================================================
// GameOverlay Pro — YouTubeChat.h
// Интеграция с чатом YouTube Live Stream через REST API (polling) с
// использованием libcurl.
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>
#include <vector>
#include <mutex>

namespace GameOverlay::Integrations {

    struct YouTubeMessage {
        std::string author;
        std::string text;
        bool isSuperChat = false;
        std::string superChatAmount;
    };

    class YouTubeChat : public Widgets::IWidget {
    public:
        YouTubeChat();
        ~YouTubeChat() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        bool SetLiveChatId(const std::string& liveChatId, const std::string& apiKey);
        void PollNewMessages();
        void PushMessage(const std::string& author, const std::string& text, bool superChat = false, const std::string& amount = "");

        const std::vector<YouTubeMessage>& GetMessages() const { return messages_; }

    private:
        std::string liveChatId_;
        std::string apiKey_;
        float pollTimer_ = 0.0f;
        float pollInterval_ = 3.0f; // опрос раз в 3 секунды

        std::vector<YouTubeMessage> messages_;
        mutable std::mutex mutex_;
    };

} // namespace GameOverlay::Integrations

#endif // GAMEOVERLAY_YOUTUBE_CHAT_H
