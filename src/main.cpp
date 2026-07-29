// ==============================================================================
// GameOverlay Pro — main.cpp
// Точка входа в приложение: инициализация Always-On-Top прозрачного окна
// DirectX 11 + Dear ImGui, запуск главного цикла оверлея и корректное
// завершение сессии.
// ==============================================================================

#include "core/Application.h"
#include "utils/Logger.h"
#include <iostream>
#include <string>
#include <exception>

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
#include <windows.h>
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    int argc = __argc;
    char** argv = __argv;
#else
int main(int argc, char* argv[]) {
#endif
    try {
        std::string configPath = "config/default_config.json";

        // Обработка параметров командной строки
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--config" && i + 1 < argc) {
                configPath = argv[++i];
            } else if (arg == "--help" || arg == "-h") {
                std::cout << "GameOverlay Pro v1.0.0 (Always-On-Top C++17/20 Overlay)\n"
                          << "Использование: GameOverlayPro [--config <путь_к_json>]\n"
                          << "Хоткеи:\n"
                          << "  Ctrl+Shift+E — Переключение в интерактивный режим редактора\n"
                          << "  Ctrl+Shift+T — Переключение режима Click-Through (прозрачность мыши)\n"
                          << "  Ctrl+Shift+O — Скрыть/показать оверлей\n";
                return 0;
            }
        }

        // Запуск главного класса приложения
        auto& app = GameOverlay::Core::Application::GetInstance();
        if (!app.Initialize(configPath)) {
            std::cerr << "Критическая ошибка: не удалось инициализировать GameOverlay Pro" << std::endl;
            return -1;
        }

        // Запуск главного цикла рендеринга и обработки сообщений
        app.Run();

        // Корректное освобождение ресурсов при выходе
        app.Shutdown();

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Неперехваченное исключение в main(): " << e.what() << std::endl;
        GameOverlay::Utils::Logger::GetInstance().Critical(std::string("Unhandled exception: ") + e.what());
        return -2;
    } catch (...) {
        std::cerr << "Неизвестная ошибка приложения." << std::endl;
        return -3;
    }
}
