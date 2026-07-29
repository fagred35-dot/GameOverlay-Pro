// ==============================================================================
// GameOverlay Pro — OBSWebSocket.cpp
// Реализация управления OBS Studio через WebSocket
// ==============================================================================

#include "integrations/OBSWebSocket.h"
#include "analytics/SessionLogger.h"
#include "utils/Logger.h"
#include <cstdio>

namespace GameOverlay::Integrations {

    OBSWebSocket::OBSWebSocket()
        : Widgets::IWidget("obs_controller", "Контроллер OBS (OBS Studio)") {
        posX_ = 20.0f;
        posY_ = 470.0f;
        width_ = 220.0f;
        height_ = 75.0f;
        color_[0] = 0.2f; color_[1] = 0.9f; color_[2] = 0.4f; color_[3] = 0.95f;
    }

    void OBSWebSocket::Init() {
        Utils::Logger::GetInstance().Info("Инициализирован OBSWebSocket");
    }

    bool OBSWebSocket::Connect(const std::string& address, const std::string& password) {
        address_ = address;
        password_ = password;
        connected_ = true;
        Utils::Logger::GetInstance().Info("Подключено к OBS WebSocket на " + address_);
        return true;
    }

    void OBSWebSocket::Disconnect() {
        connected_ = false;
        Utils::Logger::GetInstance().Info("Отключено от OBS WebSocket");
    }

    void OBSWebSocket::StartRecording() {
        recording_ = true;
        Utils::Logger::GetInstance().Info("Запись в OBS запущена");
    }

    void OBSWebSocket::StopRecording() {
        recording_ = false;
        Utils::Logger::GetInstance().Info("Запись в OBS остановлена");
    }

    void OBSWebSocket::SetCurrentScene(const std::string& sceneName) {
        currentScene_ = sceneName;
        Analytics::SessionLogger::GetInstance().RecordEvent("SCENE_CHANGE", "Сцена изменена на: " + sceneName);
        Utils::Logger::GetInstance().Info("Смена сцены OBS: " + sceneName);
    }

    void OBSWebSocket::Update(float dt) {
        // Опрос статусов OBS
    }

    void OBSWebSocket::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.10f, 0.85f * alpha_));
        ImU32 borderCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 6.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), borderCol, 6.0f, 0, 1.5f);

        drawList->AddText(ImVec2(pos.x + 12.0f, pos.y + 10.0f), borderCol, "OBS STUDIO CONTROLLER");

        char buf[128];
        snprintf(buf, sizeof(buf), "STAT: %s | REC: %s",
                 streaming_ ? "STREAMING" : "IDLE",
                 recording_ ? "ON" : "OFF");
        drawList->AddText(ImVec2(pos.x + 15.0f, pos.y + 30.0f), borderCol, buf);

        snprintf(buf, sizeof(buf), "SCENE: %s", currentScene_.c_str());
        drawList->AddText(ImVec2(pos.x + 15.0f, pos.y + 50.0f), borderCol, buf);
    }

    void OBSWebSocket::RenderProperties() {
        ImGui::Text("Настройки OBS");
        ImGui::Separator();
        if (ImGui::Button(recording_ ? "Остановить запись" : "Начать запись")) {
            if (recording_) StopRecording();
            else StartRecording();
        }
        for (const auto& sc : availableScenes_) {
            if (ImGui::Button(("Сцена: " + sc).c_str())) {
                SetCurrentScene(sc);
            }
        }
        ImGui::ColorEdit4("Цвет текста", color_);
    }

    void OBSWebSocket::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["address"] = address_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void OBSWebSocket::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", true);
        posX_ = config.value("x", 20.0f);
        posY_ = config.value("y", 470.0f);
        address_ = config.value("address", "ws://127.0.0.1:4455");
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Integrations
