// ==============================================================================
// GameOverlay Pro — YouTubeChat.cpp
// Реализация опроса сообщений чата YouTube Live Stream
// ==============================================================================

#include "integrations/YouTubeChat.h"
#include "third_party/curl/curl.h"
#include "utils/Logger.h"
#include <cstdio>

namespace GameOverlay::Integrations {

    YouTubeChat::YouTubeChat()
        : Widgets::IWidget("youtube_chat", "Чат YouTube Live") {
        posX_ = 1500.0f;
        posY_ = 100.0f;
        width_ = 380.0f;
        height_ = 600.0f;
        color_[0] = 1.0f; color_[1] = 0.2f; color_[2] = 0.2f; color_[3] = 0.9f;
    }

    void YouTubeChat::Init() {
        messages_.clear();
        PushMessage("YT_Fan", "Привет стримеру с YouTube Live!");
        Utils::Logger::GetInstance().Info("Инициализирован YouTubeChat");
    }

    bool YouTubeChat::SetLiveChatId(const std::string& liveChatId, const std::string& apiKey) {
        std::lock_guard<std::mutex> lock(mutex_);
        liveChatId_ = liveChatId;
        apiKey_ = apiKey;
        return !liveChatId_.empty();
    }

    void YouTubeChat::PushMessage(const std::string& author, const std::string& text, bool superChat, const std::string& amount) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (messages_.size() >= 15) {
            messages_.erase(messages_.begin());
        }
        YouTubeMessage msg;
        msg.author = author;
        msg.text = text;
        msg.isSuperChat = superChat;
        msg.superChatAmount = amount;
        messages_.push_back(std::move(msg));
    }

    void YouTubeChat::PollNewMessages() {
        if (liveChatId_.empty()) return;
        // В реальном приложении здесь выполняется HTTP GET к API YouTube через libcurl
        Utils::Logger::GetInstance().Debug("Опрос новых сообщений YouTube Chat (LiveChatID=" + liveChatId_ + ")");
    }

    void YouTubeChat::Update(float dt) {
        pollTimer_ += dt;
        if (pollTimer_ >= pollInterval_) {
            pollTimer_ = 0.0f;
            PollNewMessages();
        }
    }

    void YouTubeChat::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.06f, 0.06f, 0.85f * alpha_));
        ImU32 borderCol = ImGui::GetColorU32(ImVec4(0.9f, 0.2f, 0.2f, 0.9f * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 8.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), borderCol, 8.0f, 0, 1.5f);

        drawList->AddText(ImVec2(pos.x + 12.0f, pos.y + 10.0f), borderCol, "YOUTUBE LIVE CHAT");

        std::lock_guard<std::mutex> lock(mutex_);
        float currY = pos.y + 35.0f;
        for (const auto& m : messages_) {
            if (currY + 20.0f > pos.y + height_ - 10.0f) break;

            ImU32 textCol = m.isSuperChat ?
                ImGui::GetColorU32(ImVec4(1.0f, 0.8f, 0.1f, 1.0f * alpha_)) :
                ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));

            std::string prefix = m.isSuperChat ? ("[SUPERCHAT " + m.superChatAmount + "] ") : "";
            std::string lineStr = prefix + m.author + ": " + m.text;
            drawList->AddText(ImVec2(pos.x + 12.0f, currY), textCol, lineStr.c_str());
            currY += 22.0f;
        }
    }

    void YouTubeChat::RenderProperties() {
        ImGui::Text("Настройки чата YouTube");
        ImGui::Separator();
        ImGui::SliderFloat("Интервал опроса (с)", &pollInterval_, 1.0f, 10.0f);
        ImGui::ColorEdit4("Цвет текста", color_);
    }

    void YouTubeChat::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["width"] = width_;
        config["height"] = height_;
        config["live_chat_id"] = liveChatId_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void YouTubeChat::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", false);
        posX_ = config.value("x", 1500.0f);
        posY_ = config.value("y", 100.0f);
        width_ = config.value("width", 380.0f);
        height_ = config.value("height", 600.0f);
        liveChatId_ = config.value("live_chat_id", "");
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Integrations
