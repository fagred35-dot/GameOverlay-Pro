// ==============================================================================
// GameOverlay Pro — InputManager.cpp
// Реализация управления прозрачностью для мыши (Click-Through / Interactive)
// ==============================================================================

#include "core/InputManager.h"
#include "utils/Logger.h"

namespace GameOverlay::Core {

    InputManager& InputManager::GetInstance() {
        static InputManager instance;
        return instance;
    }

    void InputManager::Initialize(HWND hwnd) {
        hwnd_ = hwnd;
        isInteractive_ = false;
        SetInteractiveMode(false); // Устанавливаем режим click-through при старте
        Utils::Logger::GetInstance().Info("InputManager инициализирован в режиме Click-Through");
    }

    void InputManager::SetInteractiveMode(bool interactive) {
        isInteractive_ = interactive;

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        if (hwnd_) {
            LONG exStyle = GetWindowLongA((HWND)hwnd_, GWL_EXSTYLE);
            if (interactive) {
                // В интерактивном режиме удаляем WS_EX_TRANSPARENT, чтобы окно принимало клики мыши
                exStyle &= ~WS_EX_TRANSPARENT;
            } else {
                // В режиме Click-Through добавляем WS_EX_TRANSPARENT — клики проходят сквозь оверлей
                exStyle |= WS_EX_TRANSPARENT;
            }
            SetWindowLongA((HWND)hwnd_, GWL_EXSTYLE, exStyle);
        }
#endif

        Utils::Logger::GetInstance().Info(std::string("Режим ввода переключен на: ") +
                                          (interactive ? "Интерактивный (Interactive)" : "Прозрачный для кликов (Click-Through)"));
    }

    void InputManager::ToggleInteractiveMode() {
        SetInteractiveMode(!isInteractive_);
    }

} // namespace GameOverlay::Core
