// ==============================================================================
// GameOverlay Pro — MathUtils.cpp
// Реализация математических утилит и статистических функций
// ==============================================================================

#include "utils/MathUtils.h"
#include <algorithm>
#include <cmath>

namespace GameOverlay::Utils {

    float MathUtils::Lerp(float a, float b, float t) {
        return a + t * (b - a);
    }

    float MathUtils::SmoothStep(float edge0, float edge1, float x) {
        float t = Clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
        return t * t * (3.0f - 2.0f * t);
    }

    float MathUtils::Distance(float x1, float y1, float x2, float y2) {
        float dx = x2 - x1;
        float dy = y2 - y1;
        return std::sqrt(dx * dx + dy * dy);
    }

    float MathUtils::CalculatePercentile(const std::vector<float>& values, float percent) {
        if (values.empty()) {
            return 0.0f;
        }

        std::vector<float> sorted = values;
        std::sort(sorted.begin(), sorted.end());

        // Для 1% Low мы берем значение на позиции, соответствующей percent % от начала
        float index = (percent / 100.0f) * static_cast<float>(sorted.size() - 1);
        size_t idx = static_cast<size_t>(index);
        
        return sorted[idx];
    }

} // namespace GameOverlay::Utils
