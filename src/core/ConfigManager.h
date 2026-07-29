#ifndef GAMEOVERLAY_CONFIG_MANAGER_H
#define GAMEOVERLAY_CONFIG_MANAGER_H

// ==============================================================================
// GameOverlay Pro — ConfigManager.h
// Менеджер конфигурации: загрузка и сохранение настроек, хоткеев и профилей
// в формат JSON (config.json) с использованием nlohmann/json.
// ==============================================================================

#include "third_party/nlohmann/json.hpp"
#include <string>

namespace GameOverlay::Core {

    struct AppConfig {
        std::string version = "1.0.0";
        int fpsLimit = 60;
        bool hideFromCapture = true;
        std::string defaultProfile = "FPS_Gaming";
        std::string theme = "dark";
        std::string hotkeyEditor = "Ctrl+Shift+E";
        std::string hotkeyClickThrough = "Ctrl+Shift+T";
        std::string hotkeyToggleOverlay = "Ctrl+Shift+O";
    };

    class ConfigManager {
    public:
        static ConfigManager& GetInstance();

        bool LoadConfig(const std::string& filePath = "config/default_config.json");
        bool SaveConfig(const std::string& filePath = "config/default_config.json");

        const AppConfig& GetAppConfig() const { return appConfig_; }
        void SetAppConfig(const AppConfig& conf) { appConfig_ = conf; }

        const nlohmann::json& GetRawJson() const { return rawJson_; }

    private:
        ConfigManager() = default;
        ~ConfigManager() = default;

        AppConfig appConfig_;
        nlohmann::json rawJson_;
        std::string loadedFilePath_ = "config/default_config.json";
    };

} // namespace GameOverlay::Core

#endif // GAMEOVERLAY_CONFIG_MANAGER_H
