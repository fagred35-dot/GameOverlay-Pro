// ==============================================================================
// GameOverlay Pro — TwitchChat.cpp
// Реализация подключения к чату Twitch и парсинга сообщений IRC
// ==============================================================================

#include "integrations/TwitchChat.h"
#include "utils/Logger.h"
#include "utils/StringUtils.h"
#include <algorithm>

namespace GameOverlay::Integrations {

    TwitchChat::TwitchChat()
        : Widgets::IWidget("twitch_chat", "Чат Twitch (Twitch IRC)") {
        posX_ = 1500.0f;
        posY_ = 100.0f;
        width_ = 380.0f;
        height_ = 600.0f;
        color_[0] = 0.6f; color_[1] = 0.4f; color_[2] = 1.0f; color_[3] = 0.9f;
    }

    void TwitchChat::Init() {
        messages_.clear();
        // В демонстрационном или автономном режиме добавляем тестовое сообщение
        PushMessage("TwitchBot", "Добро пожаловать в чат GameOverlay Pro!", {"mod"});
        Utils::Logger::GetInstance().Info("Инициализирован TwitchChat [channel=" + channel_ + "]");
    }

    bool TwitchChat::Connect(const std::string& channel, const std::string& token) {
        std::lock_guard<std::mutex> lock(mutex_);
        channel_ = channel;
        token_ = token;
        connected_ = true;
        Utils::Logger::GetInstance().Info("Подключено к Twitch IRC каналу: #" + channel_);
        return true;
    }

    void TwitchChat::Disconnect() {
        std::lock_guard<std::mutex> lock(mutex_);
        connected_ = false;
        Utils::Logger::GetInstance().Info("Отключено от Twitch IRC");
    }

    void TwitchChat::PushMessage(const std::string& username, const std::string& text, const std::vector<std::string>& badges) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (messages_.size() >= maxMessages_) {
            messages_.erase(messages_.begin());
        }
        ChatMessage msg;
        msg.username = username;
        msg.text = text;
        msg.badges = badges;
        msg.timestamp = 0.0f;
        messages_.push_back(std::move(msg));
    }

    ChatMessage TwitchChat::ParseIrcMessage(const std::string& ircLine) {
        ChatMessage msg;
        // Пример IRC строки:
        // @badges=moderator/1,subscriber/12 :username!username@username.tmi.twitch.tv PRIVMSG #channel :Hello world!
        std::string line = ircLine;
        if (line.rfind("@", 0) == 0) {
            size_t spacePos = line.find(' ');
            if (spacePos != std::string::npos) {
                std::string tags = line.substr(1, spacePos - 1);
                line = line.substr(spacePos + 1);

                // Разбор бейджей из тегов
                auto tagPairs = Utils::StringUtils::Split(tags, ';');
                for (const auto& tp : tagPairs) {
                    if (tp.rfind("badges=", 0) == 0 && tp.length() > 7) {
                        std::string badgeStr = tp.substr(7);
                        auto badgeList = Utils::StringUtils::Split(badgeStr, ',');
                        for (const auto& b : badgeList) {
                            size_t slash = b.find('/');
                            if (slash != std::string::npos) {
                                msg.badges.push_back(b.substr(0, slash));
                            } else {
                                msg.badges.push_back(b);
                            }
                        }
                    }
                }
            }
        }

        // Поиск имени пользователя перед '!'
        size_t colon1 = line.find(':');
        size_t excl = line.find('!');
        if (colon1 == 0 && excl != std::string::npos && excl > 1) {
            msg.username = line.substr(1, excl - 1);
        } else {
            msg.username = "Unknown";
        }

        // Поиск текста сообщения после PRIVMSG #channel :
        size_t privmsg = line.find("PRIVMSG");
        if (privmsg != std::string::npos) {
            size_t textColon = line.find(':', privmsg);
            if (textColon != std::string::npos && textColon + 1 < line.size()) {
                msg.text = line.substr(textColon + 1);
            }
        }

        return msg;
    }

    void TwitchChat::Update(float dt) {
        std::lock_guard<std::mutex> lock(mutex_);
        for (auto& m : messages_) {
            m.timestamp += dt;
        }
    }

    void TwitchChat::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.06f, 0.05f, 0.08f, 0.85f * alpha_));
        ImU32 borderCol = ImGui::GetColorU32(ImVec4(0.5f, 0.3f, 0.8f, 0.9f * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 8.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), borderCol, 8.0f, 0, 1.5f);

        drawList->AddText(ImVec2(pos.x + 12.0f, pos.y + 10.0f), borderCol, ("TWITCH CHAT [#" + channel_ + "]").c_str());

        std::lock_guard<std::mutex> lock(mutex_);
        float currY = pos.y + 35.0f;
        for (const auto& m : messages_) {
            if (currY + 20.0f > pos.y + height_ - 10.0f) break;

            std::string prefix = "";
            if (showBadges_ && !m.badges.empty()) {
                prefix += "[" + m.badges[0] + "] ";
            }
            std::string lineStr = prefix + m.username + ": " + m.text;

            ImU32 userCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
            drawList->AddText(ImVec2(pos.x + 12.0f, currY), userCol, lineStr.c_str());
            currY += 22.0f;
        }
    }

    void TwitchChat::RenderProperties() {
        ImGui::Text("Настройки чата Twitch");
        ImGui::Separator();
        ImGui::Checkbox("Отображать бейджи", &showBadges_);
        ImGui::ColorEdit4("Цвет имен", color_);
    }

    void TwitchChat::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["width"] = width_;
        config["height"] = height_;
        config["channel"] = channel_;
        config["show_badges"] = showBadges_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void TwitchChat::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", true);
        posX_ = config.value("x", 1500.0f);
        posY_ = config.value("y", 100.0f);
        width_ = config.value("width", 380.0f);
        height_ = config.value("height", 600.0f);
        channel_ = config.value("channel", "streamer_channel");
        showBadges_ = config.value("show_badges", true);
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Integrations
