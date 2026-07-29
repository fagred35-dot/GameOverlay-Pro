#ifndef GAMEOVERLAY_OVERLAY_WINDOW_H
#define GAMEOVERLAY_OVERLAY_WINDOW_H

// ==============================================================================
// GameOverlay Pro — OverlayWindow.h
// Создание прозрачного окна WinAPI со стилями:
// WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST.
// Поддерживает скрытие от захвата стрима (SetWindowDisplayAffinity)
// и безопасную работу с античитами (без хуков и инжектов в память).
// ==============================================================================

#include "core/PlatformHeaders.h"
#include <string>

namespace GameOverlay::Core {

    class OverlayWindow {
    public:
        static OverlayWindow& GetInstance();

        bool Create(const std::string& title = "GameOverlay Pro (Always-On-Top)", int width = 1920, int height = 1080);
        void Destroy();

        // Обработка очереди сообщений WinAPI. Возвращает false при выходе из приложения.
        bool ProcessMessages();

        // Включение/отключение скрытия от захвата OBS (через SetWindowDisplayAffinity)
        void SetHideFromCapture(bool hide);
        bool IsHiddenFromCapture() const { return hiddenFromCapture_; }

        HWND GetHWND() const { return hwnd_; }
        int GetWidth() const { return width_; }
        int GetHeight() const { return height_; }

    private:
        OverlayWindow() = default;
        ~OverlayWindow();

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
#endif

        HWND hwnd_ = nullptr;
        int width_ = 1920;
        int height_ = 1080;
        bool hiddenFromCapture_ = false;
        bool created_ = false;
    };

} // namespace GameOverlay::Core

#endif // GAMEOVERLAY_OVERLAY_WINDOW_H
