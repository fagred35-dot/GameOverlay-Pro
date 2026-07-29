// ==============================================================================
// GameOverlay Pro — test_plugins.cpp
// Модульные тесты LuaEngine (Sol2), PluginAPI и PluginManager
// ==============================================================================

#include "plugins/LuaEngine.h"
#include "plugins/PluginManager.h"
#include <iostream>
#include <cassert>

bool run_plugins_tests() {
    std::cout << "[Test] Запуск тестов LuaEngine и плагинов..." << std::endl;

    auto& engine = GameOverlay::Plugins::LuaEngine::GetInstance();
    engine.Initialize();

    // Тестируем загрузку встроенных Lua скриптов
    bool loadedCompass = engine.LoadScript("example_compass", "plugins/example_compass.lua");
    assert(loadedCompass && "Плагин example_compass.lua должен успешно загружаться");

    bool loadedNowPlaying = engine.LoadScript("now_playing", "plugins/now_playing.lua");
    assert(loadedNowPlaying && "Плагин now_playing.lua должен успешно загружаться");

    // Вызываем обновление и рендер в тестовом режиме
    engine.UpdateAll(0.016f);
    engine.RenderAll();

    auto& pm = GameOverlay::Plugins::PluginManager::GetInstance();
    pm.ScanAndLoadPlugins("plugins");
    assert(!pm.GetDiscoveredPlugins().empty() && "Менеджер плагинов должен находить скрипты");

    pm.UnloadAllPlugins();
    assert(pm.GetDiscoveredPlugins().empty() && "После выгрузки список должен быть пустым");

    std::cout << "[Test] -> Тесты плагинов и Lua-движка прошли УСПЕШНО!" << std::endl;
    return true;
}
