// ==============================================================================
// GameOverlay Pro — ShadowRenderer.cpp
// Реализация отрисовки теней и свечения вокруг виджетов
// ==============================================================================

#include "effects/ShadowRenderer.h"
#include <algorithm>

namespace GameOverlay::Effects {

    void ShadowRenderer::DrawRectShadow(ImDrawList* drawList, const ImVec2& minPos, const ImVec2& maxPos,
                                        ImU32 color, float rounding, float shadowSize, const ImVec2& offset) {
        if (!drawList || shadowSize <= 0.0f) {
            return;
        }

        // Извлекаем альфа-канал цвета
        unsigned int alpha = (color >> 24) & 0xFF;
        if (alpha == 0) return;

        int steps = std::max(2, static_cast<int>(shadowSize / 2.0f));
        float alphaStep = static_cast<float>(alpha) / static_cast<float>(steps + 1);

        for (int i = steps; i >= 1; --i) {
            float expand = static_cast<float>(i) * (shadowSize / static_cast<float>(steps));
            unsigned int currentAlpha = static_cast<unsigned int>(alphaStep * (steps - i + 1));
            ImU32 stepColor = (color & 0x00FFFFFF) | (currentAlpha << 24);

            ImVec2 pMin(minPos.x + offset.x - expand, minPos.y + offset.y - expand);
            ImVec2 pMax(maxPos.x + offset.x + expand, maxPos.y + offset.y + expand);

            drawList->AddRectFilled(pMin, pMax, stepColor, rounding + expand);
        }
    }

    void ShadowRenderer::DrawGlowRect(ImDrawList* drawList, const ImVec2& minPos, const ImVec2& maxPos,
                                      ImU32 glowColor, float rounding, float glowRadius) {
        DrawRectShadow(drawList, minPos, maxPos, glowColor, rounding, glowRadius, ImVec2(0.0f, 0.0f));
    }

} // namespace GameOverlay::Effects
