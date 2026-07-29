// ==============================================================================
// GameOverlay Pro — ProfileManager.cpp
// Реализация загрузки профилей и горячего переключения конфигураций
// ==============================================================================

#include "core/ProfileManager.h"
#include "widgets/WidgetManager.h"
#include "analytics/SessionLogger.h"
#include "utils/Logger.h"

namespace GameOverlay::Core {

    ProfileManager& ProfileManager::GetInstance() {
        static ProfileManager instance;
        return instance;
    }

    void ProfileManager::LoadProfilesFromJson(const nlohmann::json& profilesJson) {
        profiles_.clear();
        if (!profilesJson.is_object()) {
            return;
        }

        for (auto& [key, val] : profilesJson.items()) {
            ProfileData pd;
            pd.name = val.value("name", key);
            pd.description = val.value("description", "");
            if (val.contains("widgets")) {
                pd.widgetsConfig = val["widgets"];
            }
            profiles_[key] = pd;
        }

        Utils::Logger::GetInstance().Info("Загружено профилей: " + std::to_string(profiles_.size()));
    }

    nlohmann::json ProfileManager::SaveProfilesToJson() const {
        nlohmann::json j = nlohmann::json::object();
        for (const auto& [key, pd] : profiles_) {
            nlohmann::json pj = nlohmann::json::object();
            pj["name"] = pd.name;
            pj["description"] = pd.description;
            pj["widgets"] = pd.widgetsConfig;
            j[key] = pj;
        }
        return j;
    }

    bool ProfileManager::SwitchProfile(const std::string& profileName) {
        auto it = profiles_.find(profileName);
        if (it == profiles_.end()) {
            Utils::Logger::GetInstance().Warn("Профиль не найден: " + profileName);
            return false;
        }

        // Сохраняем настройки текущего профиля перед сменой
        SaveWidgetsToCurrentProfile();

        currentProfileName_ = profileName;
        ApplyCurrentProfileToWidgets();

        // Запускаем новую сессию аналитики для данного профиля
        Analytics::SessionLogger::GetInstance().StartSession(profileName);

        Utils::Logger::GetInstance().Info("Активный профиль переключен на: " + profileName);
        return true;
    }

    void ProfileManager::ApplyCurrentProfileToWidgets() {
        auto it = profiles_.find(currentProfileName_);
        if (it == profiles_.end()) {
            return;
        }

        const auto& wConfig = it->second.widgetsConfig;
        const auto& widgets = Widgets::WidgetManager::GetInstance().GetAllWidgets();

        for (const auto& w : widgets) {
            std::string id = w->GetId();
            if (wConfig.contains(id)) {
                w->LoadConfig(wConfig[id]);
            } else {
                w->SetEnabled(false);
            }
        }

        Widgets::WidgetManager::GetInstance().SortByZIndex();
        Widgets::WidgetManager::GetInstance().SetDirty(true);
    }

    void ProfileManager::SaveWidgetsToCurrentProfile() {
        auto it = profiles_.find(currentProfileName_);
        if (it == profiles_.end()) {
            ProfileData pd;
            pd.name = currentProfileName_;
            profiles_[currentProfileName_] = pd;
            it = profiles_.find(currentProfileName_);
        }

        nlohmann::json wConfig = nlohmann::json::object();
        const auto& widgets = Widgets::WidgetManager::GetInstance().GetAllWidgets();
        for (const auto& w : widgets) {
            nlohmann::json item = nlohmann::json::object();
            w->SaveConfig(item);
            wConfig[w->GetId()] = item;
        }

        it->second.widgetsConfig = wConfig;
    }

    std::vector<std::string> ProfileManager::GetAvailableProfileNames() const {
        std::vector<std::string> names;
        for (const auto& [key, _] : profiles_) {
            names.push_back(key);
        }
        return names;
    }

    const ProfileData& ProfileManager::GetProfile(const std::string& name) const {
        auto it = profiles_.find(name);
        if (it != profiles_.end()) {
            return it->second;
        }
        return fallbackProfile_;
    }

} // namespace GameOverlay::Core
