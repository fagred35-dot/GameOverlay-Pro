#ifndef GAMEOVERLAY_BLUR_EFFECT_H
#define GAMEOVERLAY_BLUR_EFFECT_H

// ==============================================================================
// GameOverlay Pro — BlurEffect.h
// Эффекты размытия фона (DWM Acrylic / Mica / BlurBehind) под прозрачным
// окном оверлея в Windows 10/11.
// ==============================================================================

#include "core/PlatformHeaders.h"

namespace GameOverlay::Effects {

    enum class BlurMode {
        None = 0,
        BlurBehind,
        Acrylic,
        Mica
    };

    class BlurEffect {
    public:
        // Включение/выключение размытия под окном оверлея
        static bool ApplyBlur(HWND hwnd, BlurMode mode, COLORREF tintColor = 0x00000000, unsigned char alpha = 180);
        
        static void RemoveBlur(HWND hwnd);
    };

} // namespace GameOverlay::Effects

#endif // GAMEOVERLAY_BLUR_EFFECT_H
