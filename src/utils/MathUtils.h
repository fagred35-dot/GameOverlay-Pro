#ifndef GAMEOVERLAY_MATH_UTILS_H
#define GAMEOVERLAY_MATH_UTILS_H

// ==============================================================================
// GameOverlay Pro — MathUtils.h
// Математические функции для анимаций, интерполяции, расчета перцентилей
// (1% low, 0.1% low FPS) и геометрии виджетов.
// ==============================================================================

#include <vector>
#include <algorithm>
#include <cmath>

namespace GameOverlay::Utils {

    class MathUtils {
    public:
        template <typename T>
        static T Clamp(T val, T minVal, T maxVal) {
            if (val < minVal) return minVal;
            if (val > maxVal) return maxVal;
            return val;
        }

        // Линейная интерполяция
        static float Lerp(float a, float b, float t);

        // Сглаженная интерполяция
        static float SmoothStep(float edge0, float edge1, float x);

        // Расчет расстояния между двумя точками (x1, y1) и (x2, y2)
        static float Distance(float x1, float y1, float x2, float y2);

        // Расчет перцентиля (например, для 1% low или 0.1% low FPS)
        // percent: от 0.0 до 100.0 (например, 1.0 для 1% low)
        static float CalculatePercentile(const std::vector<float>& values, float percent);
    };

} // namespace GameOverlay::Utils

#endif // GAMEOVERLAY_MATH_UTILS_H
