#ifndef GAMEOVERLAY_APPLICATION_H
#define GAMEOVERLAY_APPLICATION_H

// ==============================================================================
// GameOverlay Pro — Application.h
// Главный класс приложения: управление инициализацией модулей, регистрация
// всех виджетов и интеграций, обработка главного цикла (с автоскрытием и
// оптимизацией Dirty Flag), и корректное завершение работы (RAII/Shutdown).
// ==============================================================================

#include "core/PlatformHeaders.h"
#include <string>
#include <memory>

namespace GameOverlay::Core {

    class Application {
    public:
        static Application& GetInstance();

        bool Initialize(const std::string& configPath = "config/default_config.json");
        void Run();
        void Shutdown();

        bool IsRunning() const { return running_; }
        void RequestExit() { running_ = false; }

        // Проверка активности оверлея (автоскрытие в меню / при загрузке)
        bool IsOverlayVisible() const { return overlayVisible_; }
        void SetOverlayVisible(bool visible);
        void ToggleOverlayVisible();

    private:
        Application() = default;
        ~Application();

        void RegisterAllWidgets();
        void RegisterGlobalHotkeys();
        void CheckAutoHideLogic();

        bool running_ = false;
        bool overlayVisible_ = true;
        bool initialized_ = false;
    };

} // namespace GameOverlay::Core

#endif // GAMEOVERLAY_APPLICATION_H
