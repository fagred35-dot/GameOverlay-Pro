// ==============================================================================
// GameOverlay Pro — test_config.cpp
// Модульные тесты менеджера конфигурации и переключения профилей JSON
// ==============================================================================

#include "core/ConfigManager.h"
#include "core/ProfileManager.h"
#include "editor/ThemeManager.h"
#include <iostream>
#include <cassert>

bool run_config_tests() {
    std::cout << "[Test] Запуск тестов ConfigManager и ProfileManager..." << std::endl;

    auto& cm = GameOverlay::Core::ConfigManager::GetInstance();
    bool loaded = cm.LoadConfig("config/default_config.json");
    assert(loaded && "Не удалось загрузить config/default_config.json");

    const auto& appConf = cm.GetAppConfig();
    assert(appConf.fpsLimit == 60 && "FPS Limit по умолчанию должен быть 60");
    assert(appConf.hideFromCapture == true && "Hide from capture должно быть true");
    assert(appConf.theme == "dark" && "Тема по умолчанию должна быть dark");

    auto& pm = GameOverlay::Core::ProfileManager::GetInstance();
    auto profNames = pm.GetAvailableProfileNames();
    assert(!profNames.empty() && "Список профилей не должен быть пустым");

    bool swRes = pm.SwitchProfile("Streaming");
    assert(swRes && "Переключение на профиль Streaming должно завершаться успешно");
    assert(pm.GetCurrentProfileName() == "Streaming");

    swRes = pm.SwitchProfile("FPS_Gaming");
    assert(swRes && "Переключение на профиль FPS_Gaming должно завершаться успешно");
    assert(pm.GetCurrentProfileName() == "FPS_Gaming");

    auto& tm = GameOverlay::Editor::ThemeManager::GetInstance();
    assert(tm.ApplyTheme("neon") && "Применение темы neon должно быть успешным");
    assert(tm.GetCurrentThemeName() == "neon");

    std::cout << "[Test] -> Тесты ConfigManager и ProfileManager прошли УСПЕШНО!" << std::endl;
    return true;
}
