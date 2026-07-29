// ==============================================================================
// GameOverlay Pro — PluginManager.cpp
// Реализация обнаружения и управления загруженными плагинами
// ==============================================================================

#include "plugins/PluginManager.h"
#include "plugins/LuaEngine.h"
#include "utils/Logger.h"
#include <fstream>

namespace GameOverlay::Plugins {

    PluginManager& PluginManager::GetInstance() {
        static PluginManager instance;
        return instance;
    }

    void PluginManager::ScanAndLoadPlugins(const std::string& pluginsDir) {
        currentDir_ = pluginsDir;
        discoveredPlugins_.clear();

        // Проверяем наличие стандартных плагинов в каталоге
        std::vector<std::pair<std::string, std::string>> knownPlugins = {
            {"example_compass", pluginsDir + "/example_compass.lua"},
            {"now_playing", pluginsDir + "/now_playing.lua"}
        };

        for (const auto& [name, path] : knownPlugins) {
            std::ifstream file(path);
            if (file.is_open()) {
                file.close();
                PluginMetadata meta;
                meta.name = name;
                meta.filePath = path;
                meta.loaded = LuaEngine::GetInstance().LoadScript(name, path);
                discoveredPlugins_.push_back(meta);
            } else {
                Utils::Logger::GetInstance().Warn("Плагин не найден на диске: " + path);
            }
        }

        Utils::Logger::GetInstance().Info("Сканирование плагинов завершено. Обнаружено: " +
                                          std::to_string(discoveredPlugins_.size()));
    }

    void PluginManager::UnloadAllPlugins() {
        for (auto& meta : discoveredPlugins_) {
            if (meta.loaded) {
                LuaEngine::GetInstance().UnloadScript(meta.name);
                meta.loaded = false;
            }
        }
        discoveredPlugins_.clear();
    }

    void PluginManager::ReloadAllPlugins() {
        Utils::Logger::GetInstance().Info("Запущена горячая перезагрузка плагинов...");
        UnloadAllPlugins();
        ScanAndLoadPlugins(currentDir_);
    }

} // namespace GameOverlay::Plugins
