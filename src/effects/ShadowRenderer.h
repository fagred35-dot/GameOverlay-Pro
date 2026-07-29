#ifndef GAMEOVERLAY_SHADOW_RENDERER_H
#define GAMEOVERLAY_SHADOW_RENDERER_H

// ==============================================================================
// GameOverlay Pro — ShadowRenderer.h
// Рендерер теней и свечений для виджетов (отрисовка размытого контура с
// использованием ImDrawList).
// ==============================================================================

#include "third_party/imgui/imgui.h"

namespace GameOverlay::Effects {

    class ShadowRenderer {
    public:
        // Рисует мягкую тень под прямоугольником виджета
        static void DrawRectShadow(ImDrawList* drawList, const ImVec2& minPos, const ImVec2& maxPos,
                                   ImU32 color, float rounding = 4.0f, float shadowSize = 8.0f,
                                   const ImVec2& offset = ImVec2(2.0f, 2.0f));

        // Рисует свечение вокруг текста или иконки
        static void DrawGlowRect(ImDrawList* drawList, const ImVec2& minPos, const ImVec2& maxPos,
                                 ImU32 glowColor, float rounding = 6.0f, float glowRadius = 6.0f);
    };

} // namespace GameOverlay::Effects

#endif // GAMEOVERLAY_SHADOW_RENDERER_H
