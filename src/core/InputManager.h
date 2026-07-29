#ifndef GAMEOVERLAY_INPUT_MANAGER_H
#define GAMEOVERLAY_INPUT_MANAGER_H

// ==============================================================================
// GameOverlay Pro — InputManager.h
// Управление вводом и переключением режима Click-through (прозрачность для
// кликов мыши через флаг WS_EX_TRANSPARENT) / Интерактивный режим.
// ==============================================================================

#include "core/PlatformHeaders.h"

namespace GameOverlay::Core {

    class InputManager {
    public:
        static InputManager& GetInstance();

        void Initialize(HWND hwnd);

        bool IsInteractiveMode() const { return isInteractive_; }
        void SetInteractiveMode(bool interactive);
        void ToggleInteractiveMode();

    private:
        InputManager() = default;
        ~InputManager() = default;

        HWND hwnd_ = nullptr;
        bool isInteractive_ = false; // по умолчанию Click-Through (неинтерактивный)
    };

} // namespace GameOverlay::Core

#endif // GAMEOVERLAY_INPUT_MANAGER_H
