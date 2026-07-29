// ==============================================================================
// GameOverlay Pro — test_main.cpp
// Главный файл запуска автоматических модульных тестов GameOverlay Pro
// (Конфигурация, виджеты, аналитика, Lua плагины и математика).
// ==============================================================================

#include "utils/Logger.h"
#include <iostream>
#include <exception>

// Объявления тестовых функций из отдельных файлов
extern bool run_config_tests();
extern bool run_widgets_tests();
extern bool run_analytics_tests();
extern bool run_plugins_tests();

int main() {
    std::cout << "===============================================================" << std::endl;
    std::cout << "   ЗАПУСК АВТОМАТИЧЕСКИХ МОДУЛЬНЫХ ТЕСТОВ GAMEOVERLAY PRO     " << std::endl;
    std::cout << "===============================================================" << std::endl;

    try {
        GameOverlay::Utils::Logger::GetInstance().Initialize("gameoverlay_test.log", GameOverlay::Utils::LogLevel::DEBUG);

        int passed = 0;
        int total = 4;

        if (run_config_tests()) passed++;
        if (run_widgets_tests()) passed++;
        if (run_analytics_tests()) passed++;
        if (run_plugins_tests()) passed++;

        std::cout << "===============================================================" << std::endl;
        if (passed == total) {
            std::cout << " [УСПЕХ] ВСЕ ТЕСТЫ ПРОЙДЕНЫ (" << passed << "/" << total << ")" << std::endl;
            std::cout << "===============================================================" << std::endl;
            GameOverlay::Utils::Logger::GetInstance().Shutdown();
            return 0;
        } else {
            std::cerr << " [ОШИБКА] ПРОЙДЕНО ТОЛЬКО " << passed << " ИЗ " << total << " ТЕСТОВ!" << std::endl;
            std::cout << "===============================================================" << std::endl;
            GameOverlay::Utils::Logger::GetInstance().Shutdown();
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "Критическая ошибка при выполнении тестов: " << e.what() << std::endl;
        return -1;
    } catch (...) {
        std::cerr << "Неизвестная ошибка при выполнении тестов." << std::endl;
        return -2;
    }
}
