#ifndef GAMEOVERLAY_PROFILE_MANAGER_H
#define GAMEOVERLAY_PROFILE_MANAGER_H

// ==============================================================================
// GameOverlay Pro — ProfileManager.h
// Управление профилями настроек (FPS_Gaming, Streaming, Desktop).
// Горячее переключение между наборами виджетов и конфигурациями.
// ==============================================================================

#include "third_party/nlohmann/json.hpp"
#include <string>
#include <map>
#include <vector>

namespace GameOverlay::Core {

    struct ProfileData {
        std::string name;
        std::string description;
        nlohmann::json widgetsConfig;
    };

    class ProfileManager {
    public:
        static ProfileManager& GetInstance();

        void LoadProfilesFromJson(const nlohmann::json& profilesJson);
        nlohmann::json SaveProfilesToJson() const;

        bool SwitchProfile(const std::string& profileName);
        void ApplyCurrentProfileToWidgets();
        void SaveWidgetsToCurrentProfile();

        const std::string& GetCurrentProfileName() const { return currentProfileName_; }
        std::vector<std::string> GetAvailableProfileNames() const;
        const ProfileData& GetProfile(const std::string& name) const;

    private:
        ProfileManager() = default;
        ~ProfileManager() = default;

        std::map<std::string, ProfileData> profiles_;
        std::string currentProfileName_ = "FPS_Gaming";
        ProfileData fallbackProfile_;
    };

} // namespace GameOverlay::Core

#endif // GAMEOVERLAY_PROFILE_MANAGER_H
