#ifndef GAMEOVERLAY_PLUGIN_MANAGER_H
#define GAMEOVERLAY_PLUGIN_MANAGER_H

// ==============================================================================
// GameOverlay Pro — PluginManager.h
// Менеджер плагинов: сканирование директории /plugins, автоматическое
// подключение, горячая перезагрузка и контроль выполнения скриптов.
// ==============================================================================

#include <string>
#include <vector>

namespace GameOverlay::Plugins {

    struct PluginMetadata {
        std::string name;
        std::string filePath;
        bool loaded = false;
    };

    class PluginManager {
    public:
        static PluginManager& GetInstance();

        // Поиск скриптов в указанной директории и их загрузка
        void ScanAndLoadPlugins(const std::string& pluginsDir = "plugins");
        
        void UnloadAllPlugins();
        void ReloadAllPlugins();

        const std::vector<PluginMetadata>& GetDiscoveredPlugins() const { return discoveredPlugins_; }

    private:
        PluginManager() = default;
        ~PluginManager() = default;

        std::vector<PluginMetadata> discoveredPlugins_;
        std::string currentDir_ = "plugins";
    };

} // namespace GameOverlay::Plugins

#endif // GAMEOVERLAY_PLUGIN_MANAGER_H
