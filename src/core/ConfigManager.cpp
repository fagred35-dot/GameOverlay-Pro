// ==============================================================================
// GameOverlay Pro — ConfigManager.cpp
// Реализация загрузки и сохранения JSON конфигурации (nlohmann/json)
// ==============================================================================

#include "core/ConfigManager.h"
#include "core/ProfileManager.h"
#include "editor/ThemeManager.h"
#include "utils/Logger.h"
#include <fstream>

namespace GameOverlay::Core {

    ConfigManager& ConfigManager::GetInstance() {
        static ConfigManager instance;
        return instance;
    }

    bool ConfigManager::LoadConfig(const std::string& filePath) {
        loadedFilePath_ = filePath;
        std::ifstream file(filePath);
        if (!file.is_open()) {
            Utils::Logger::GetInstance().Warn("Не удалось открыть файл конфигурации: " + filePath + ". Используются значения по умолчанию.");
            return false;
        }

        try {
            std::string content((std::istreambuf_iterator<char>(file)),
                                std::istreambuf_iterator<char>());
            rawJson_ = nlohmann::json::parse(content);

            if (rawJson_.contains("app")) {
                auto app = rawJson_["app"];
                appConfig_.version = app.value("version", "1.0.0");
                appConfig_.fpsLimit = app.value("fps_limit", 60);
                appConfig_.hideFromCapture = app.value("hide_from_capture", true);
                appConfig_.defaultProfile = app.value("default_profile", "FPS_Gaming");
                appConfig_.theme = app.value("theme", "dark");

                if (app.contains("hotkeys")) {
                    auto hk = app["hotkeys"];
                    appConfig_.hotkeyEditor = hk.value("toggle_editor", "Ctrl+Shift+E");
                    appConfig_.hotkeyClickThrough = hk.value("toggle_click_through", "Ctrl+Shift+T");
                    appConfig_.hotkeyToggleOverlay = hk.value("toggle_overlay", "Ctrl+Shift+O");
                }
            }

            // Загрузка тем оформления
            Editor::ThemeManager::GetInstance().LoadThemesFromDirectory("config/themes");
            Editor::ThemeManager::GetInstance().ApplyTheme(appConfig_.theme);

            // Загрузка профилей
            if (rawJson_.contains("profiles")) {
                ProfileManager::GetInstance().LoadProfilesFromJson(rawJson_["profiles"]);
            }

            Utils::Logger::GetInstance().Info("Конфигурация успешно загружена из файла: " + filePath);
            return true;
        } catch (const std::exception& e) {
            Utils::Logger::GetInstance().Error("Ошибка синтаксиса JSON в файле " + filePath + ": " + e.what());
            return false;
        }
    }

    bool ConfigManager::SaveConfig(const std::string& filePath) {
        std::string targetPath = filePath.empty() ? loadedFilePath_ : filePath;

        try {
            nlohmann::json app = nlohmann::json::object();
            app["version"] = appConfig_.version;
            app["fps_limit"] = appConfig_.fpsLimit;
            app["hide_from_capture"] = appConfig_.hideFromCapture;
            app["default_profile"] = appConfig_.defaultProfile;
            app["theme"] = appConfig_.theme;

            nlohmann::json hk = nlohmann::json::object();
            hk["toggle_editor"] = appConfig_.hotkeyEditor;
            hk["toggle_click_through"] = appConfig_.hotkeyClickThrough;
            hk["toggle_overlay"] = appConfig_.hotkeyToggleOverlay;
            app["hotkeys"] = hk;

            rawJson_["app"] = app;
            rawJson_["profiles"] = ProfileManager::GetInstance().SaveProfilesToJson();

            std::ofstream file(targetPath, std::ios::out | std::ios::trunc);
            if (!file.is_open()) {
                Utils::Logger::GetInstance().Error("Не удалось записать конфигурацию в файл: " + targetPath);
                return false;
            }
            file << rawJson_.dump(2);
            file.close();

            Utils::Logger::GetInstance().Info("Конфигурация успешно сохранена: " + targetPath);
            return true;
        } catch (const std::exception& e) {
            Utils::Logger::GetInstance().Error("Ошибка сохранения JSON конфигурации: " + std::string(e.what()));
            return false;
        }
    }

} // namespace GameOverlay::Core
