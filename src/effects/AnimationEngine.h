#ifndef GAMEOVERLAY_ANIMATION_ENGINE_H
#define GAMEOVERLAY_ANIMATION_ENGINE_H

// ==============================================================================
// GameOverlay Pro — AnimationEngine.h
// Движок анимаций для виджетов и интерфейса: Fade In/Out, Slide, Scale, Bounce,
// Пульсация и Glow-эффекты с поддержкой easing-функций.
// ==============================================================================

#include <string>
#include <map>
#include <functional>

namespace GameOverlay::Effects {

    enum class EasingType {
        Linear,
        EaseInQuad,
        EaseOutQuad,
        EaseInOutQuad,
        Bounce,
        Pulse
    };

    struct AnimationState {
        float startValue = 0.0f;
        float targetValue = 1.0f;
        float currentValue = 0.0f;
        float duration = 1.0f;
        float elapsed = 0.0f;
        EasingType easing = EasingType::Linear;
        bool active = false;
        bool loop = false;
        std::function<void()> onComplete = nullptr;
    };

    class AnimationEngine {
    public:
        static AnimationEngine& GetInstance();

        void Update(float dt);

        void StartAnimation(const std::string& animId, float startVal, float targetVal, float durationSec,
                            EasingType easing = EasingType::EaseOutQuad, bool loop = false,
                            std::function<void()> onComplete = nullptr);

        void StopAnimation(const std::string& animId);
        bool IsActive(const std::string& animId) const;
        float GetValue(const std::string& animId, float defaultVal = 1.0f) const;

        static float ApplyEasing(float t, EasingType type);

    private:
        AnimationEngine() = default;
        ~AnimationEngine() = default;

        std::map<std::string, AnimationState> animations_;
    };

} // namespace GameOverlay::Effects

#endif // GAMEOVERLAY_ANIMATION_ENGINE_H
