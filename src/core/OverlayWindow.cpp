// ==============================================================================
// GameOverlay Pro — OverlayWindow.cpp
// Реализация WinAPI прозрачного окна Always-On-Top и защиты от захвата
// ==============================================================================

#include "core/OverlayWindow.h"
#include "core/HotkeyManager.h"
#include "core/InputManager.h"
#include "utils/Logger.h"

namespace GameOverlay::Core {

    OverlayWindow& OverlayWindow::GetInstance() {
        static OverlayWindow instance;
        return instance;
    }

    OverlayWindow::~OverlayWindow() {
        Destroy();
    }

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
    LRESULT CALLBACK OverlayWindow::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        // Обработка глобальных горячих клавиш
        if (uMsg == WM_HOTKEY) {
            if (HotkeyManager::GetInstance().HandleHotkeyMessage(wParam, lParam)) {
                return 0;
            }
        }

        switch (uMsg) {
            case WM_DESTROY:
                PostQuitMessage(0);
                return 0;
            default:
                return DefWindowProc(hwnd, uMsg, wParam, lParam);
        }
    }
#endif

    bool OverlayWindow::Create(const std::string& title, int width, int height) {
        if (created_) {
            return true;
        }

        width_ = width;
        height_ = height;

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        HINSTANCE hInstance = GetModuleHandle(NULL);
        const char* className = "GameOverlayPro_LayeredWindow";

        WNDCLASSEXA wc = {0};
        wc.cbSize = sizeof(WNDCLASSEXA);
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = hInstance;
        wc.hCursor = LoadCursor(NULL, IDC_ARROW);
        wc.lpszClassName = className;

        RegisterClassExA(&wc);

        DWORD exStyle = WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW;
        DWORD style = WS_POPUP | WS_VISIBLE;

        hwnd_ = CreateWindowExA(
            exStyle,
            className,
            title.c_str(),
            style,
            0, 0, width_, height_,
            NULL, NULL, hInstance, NULL
        );

        if (!hwnd_) {
            Utils::Logger::GetInstance().Critical("Ошибка создания WinAPI окна оверлея");
            return false;
        }

        // Задаем прозрачность по умолчанию через SetLayeredWindowAttributes
        SetLayeredWindowAttributes((HWND)hwnd_, 0, 255, LWA_ALPHA);
#else
        // В кроссплатформенном режиме создаем заглушку окна
        hwnd_ = (HWND)0x12345678;
#endif

        created_ = true;
        Utils::Logger::GetInstance().Info("Прозрачное окно оверлея создано: " + title +
                                          " (" + std::to_string(width_) + "x" + std::to_string(height_) + ")");
        return true;
    }

    void OverlayWindow::Destroy() {
        if (!created_) return;

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        if (hwnd_) {
            DestroyWindow((HWND)hwnd_);
            hwnd_ = nullptr;
        }
#endif
        created_ = false;
        Utils::Logger::GetInstance().Info("Окно оверлея уничтожено");
    }

    bool OverlayWindow::ProcessMessages() {
#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        MSG msg = {0};
        while (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                return false;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
#endif
        return true;
    }

    void OverlayWindow::SetHideFromCapture(bool hide) {
        hiddenFromCapture_ = hide;

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        if (hwnd_) {
            DWORD affinity = hide ? WDA_EXCLUDEFROMCAPTURE : WDA_NONE;
            SetWindowDisplayAffinity((HWND)hwnd_, affinity);
        }
#endif

        Utils::Logger::GetInstance().Info(std::string("Защита от захвата OBS (SetWindowDisplayAffinity): ") +
                                          (hide ? "ВКЛЮЧЕНА (WDA_EXCLUDEFROMCAPTURE)" : "ОТКЛЮЧЕНА (WDA_NONE)"));
    }

} // namespace GameOverlay::Core
