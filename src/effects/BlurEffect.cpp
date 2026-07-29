// ==============================================================================
// GameOverlay Pro — BlurEffect.cpp
// Реализация размытия DWM для прозрачных окон под Windows
// ==============================================================================

#include "effects/BlurEffect.h"
#include "utils/Logger.h"

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
#include <dwmapi.h>
#pragma comment(lib, "dwmapi.lib")

// Константы DWM для Windows 10/11
#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif
#ifndef DWMWA_SYSTEMBACKDROP_TYPE
#define DWMWA_SYSTEMBACKDROP_TYPE 38
#endif

#endif

namespace GameOverlay::Effects {

    bool BlurEffect::ApplyBlur(HWND hwnd, BlurMode mode, COLORREF /*tintColor*/, unsigned char /*alpha*/) {
        if (!hwnd) {
            return false;
        }

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        if (mode == BlurMode::None) {
            RemoveBlur(hwnd);
            return true;
        }

        if (mode == BlurMode::BlurBehind) {
            DWM_BLURBEHIND bb = {0};
            bb.dwFlags = DWM_BB_ENABLE;
            bb.fEnable = TRUE;
            bb.hRgnBlur = NULL;
            HRESULT hr = DwmEnableBlurBehindWindow((HWND)hwnd, &bb);
            if (SUCCEEDED(hr)) {
                Utils::Logger::GetInstance().Info("DWM BlurBehind успешно включен для окна оверлея");
                return true;
            } else {
                Utils::Logger::GetInstance().Warn("Не удалось включить DWM BlurBehind");
                return false;
            }
        } else if (mode == BlurMode::Mica || mode == BlurMode::Acrylic) {
            int backdropType = (mode == BlurMode::Mica) ? 2 : 3; // 2=Mica, 3=Acrylic в Win11
            HRESULT hr = DwmSetWindowAttribute((HWND)hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdropType, sizeof(backdropType));
            if (SUCCEEDED(hr)) {
                Utils::Logger::GetInstance().Info("DWM SystemBackdrop (" + std::to_string(backdropType) + ") применен к окну");
                return true;
            }
        }
#else
        Utils::Logger::GetInstance().Info("[Mock] BlurEffect::ApplyBlur вызван (режим=" +
                                          std::to_string(static_cast<int>(mode)) + ")");
#endif
        return true;
    }

    void BlurEffect::RemoveBlur(HWND hwnd) {
        if (!hwnd) return;

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        DWM_BLURBEHIND bb = {0};
        bb.dwFlags = DWM_BB_ENABLE;
        bb.fEnable = FALSE;
        DwmEnableBlurBehindWindow((HWND)hwnd, &bb);
        int backdropType = 1; // Auto/None
        DwmSetWindowAttribute((HWND)hwnd, DWMWA_SYSTEMBACKDROP_TYPE, &backdropType, sizeof(backdropType));
#else
        Utils::Logger::GetInstance().Info("[Mock] BlurEffect::RemoveBlur вызван");
#endif
    }

} // namespace GameOverlay::Effects
