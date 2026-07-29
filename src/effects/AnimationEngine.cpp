// ==============================================================================
// GameOverlay Pro — AnimationEngine.cpp
// Реализация анимаций и интерполяций с различными easing-функциями
// ==============================================================================

#include "effects/AnimationEngine.h"
#include "utils/MathUtils.h"
#include <cmath>

namespace GameOverlay::Effects {

    AnimationEngine& AnimationEngine::GetInstance() {
        static AnimationEngine instance;
        return instance;
    }

    void AnimationEngine::Update(float dt) {
        for (auto& [id, state] : animations_) {
            if (!state.active) {
                continue;
            }

            state.elapsed += dt;
            float t = (state.duration > 0.0f) ? (state.elapsed / state.duration) : 1.0f;

            if (t >= 1.0f) {
                if (state.loop) {
                    state.elapsed = 0.0f;
                    t = 0.0f;
                } else {
                    t = 1.0f;
                    state.active = false;
                }
            }

            float easedT = ApplyEasing(t, state.easing);
            state.currentValue = Utils::MathUtils::Lerp(state.startValue, state.targetValue, easedT);

            if (!state.active && state.onComplete) {
                state.onComplete();
            }
        }
    }

    void AnimationEngine::StartAnimation(const std::string& animId, float startVal, float targetVal,
                                         float durationSec, EasingType easing, bool loop,
                                         std::function<void()> onComplete) {
        AnimationState state;
        state.startValue = startVal;
        state.targetValue = targetVal;
        state.currentValue = startVal;
        state.duration = durationSec;
        state.elapsed = 0.0f;
        state.easing = easing;
        state.active = true;
        state.loop = loop;
        state.onComplete = std::move(onComplete);

        animations_[animId] = std::move(state);
    }

    void AnimationEngine::StopAnimation(const std::string& animId) {
        auto it = animations_.find(animId);
        if (it != animations_.end()) {
            it->second.active = false;
        }
    }

    bool AnimationEngine::IsActive(const std::string& animId) const {
        auto it = animations_.find(animId);
        return (it != animations_.end() && it->second.active);
    }

    float AnimationEngine::GetValue(const std::string& animId, float defaultVal) const {
        auto it = animations_.find(animId);
        if (it != animations_.end()) {
            return it->second.currentValue;
        }
        return defaultVal;
    }

    float AnimationEngine::ApplyEasing(float t, EasingType type) {
        t = Utils::MathUtils::Clamp(t, 0.0f, 1.0f);
        switch (type) {
            case EasingType::Linear:
                return t;
            case EasingType::EaseInQuad:
                return t * t;
            case EasingType::EaseOutQuad:
                return t * (2.0f - t);
            case EasingType::EaseInOutQuad:
                return (t < 0.5f) ? (2.0f * t * t) : (-1.0f + (4.0f - 2.0f * t) * t);
            case EasingType::Bounce: {
                // Имитация отскока
                if (t < (1.0f / 2.75f)) {
                    return (7.5625f * t * t);
                } else if (t < (2.0f / 2.75f)) {
                    float post = t - (1.5f / 2.75f);
                    return (7.5625f * post * post + 0.75f);
                } else if (t < (2.5f / 2.75f)) {
                    float post = t - (2.25f / 2.75f);
                    return (7.5625f * post * post + 0.9375f);
                } else {
                    float post = t - (2.625f / 2.75f);
                    return (7.5625f * post * post + 0.984375f);
                }
            }
            case EasingType::Pulse:
                // Синусоидальная пульсация от 0 до 1 и обратно
                return 0.5f * (1.0f - std::cos(t * 6.2831853f));
            default:
                return t;
        }
    }

} // namespace GameOverlay::Effects
