#ifndef GAMEOVERLAY_STREAM_ALERTS_H
#define GAMEOVERLAY_STREAM_ALERTS_H

// ==============================================================================
// GameOverlay Pro — StreamAlerts.h
// Интеграция с сервисами алертов (StreamElements, Streamlabs, DonationAlerts).
// Очередь анимированных уведомлений (донаты, сабы, рейды) со звуками.
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>
#include <vector>
#include <mutex>

namespace GameOverlay::Integrations {

    struct StreamAlert {
        std::string type; // "DONATION", "SUBSCRIBER", "RAID", "FOLLOW"
        std::string sender;
        std::string message;
        std::string amount;
        float durationSec = 5.0f;
    };

    class StreamAlerts : public Widgets::IWidget {
    public:
        StreamAlerts();
        ~StreamAlerts() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        void TriggerAlert(const std::string& type, const std::string& sender,
                          const std::string& message = "", const std::string& amount = "");

        bool HasActiveAlert() const { return activeAlertValid_; }

    private:
        void PlayAlertSound();

        std::vector<StreamAlert> alertQueue_;
        StreamAlert currentAlert_;
        bool activeAlertValid_ = false;
        float activeTimeRemaining_ = 0.0f;
        std::string soundPath_ = "assets/sounds/alert.wav";
        mutable std::mutex mutex_;
    };

} // namespace GameOverlay::Integrations

#endif // GAMEOVERLAY_STREAM_ALERTS_H
