#ifndef GAMEOVERLAY_OBS_WEBSOCKET_H
#define GAMEOVERLAY_OBS_WEBSOCKET_H

// ==============================================================================
// GameOverlay Pro — OBSWebSocket.h
// Интеграция с OBS Studio через OBS-WebSocket: старт/стоп записи, смена
// сцен и мониторинг битрейта трансляции поверх игры.
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>
#include <vector>

namespace GameOverlay::Integrations {

    class OBSWebSocket : public Widgets::IWidget {
    public:
        OBSWebSocket();
        ~OBSWebSocket() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        bool Connect(const std::string& address = "ws://127.0.0.1:4455", const std::string& password = "");
        void Disconnect();

        void StartRecording();
        void StopRecording();
        void SetCurrentScene(const std::string& sceneName);

        bool IsRecording() const { return recording_; }
        bool IsStreaming() const { return streaming_; }
        const std::string& GetCurrentScene() const { return currentScene_; }

    private:
        std::string address_ = "ws://127.0.0.1:4455";
        std::string password_;
        bool connected_ = false;
        bool recording_ = false;
        bool streaming_ = true;
        std::string currentScene_ = "Scene - Gameplay";
        std::vector<std::string> availableScenes_ = { "Scene - Gameplay", "Scene - Just Chatting", "Scene - BRB" };
    };

} // namespace GameOverlay::Integrations

#endif // GAMEOVERLAY_OBS_WEBSOCKET_H
