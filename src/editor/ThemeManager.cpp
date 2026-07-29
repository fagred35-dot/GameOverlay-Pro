// ==============================================================================
// GameOverlay Pro — ThemeManager.cpp
// Реализация загрузки тем из JSON и применения стилей ImGui
// ==============================================================================

#include "editor/ThemeManager.h"
#include "utils/Logger.h"
#include <fstream>

namespace GameOverlay::Editor {

    ThemeManager& ThemeManager::GetInstance() {
        static ThemeManager instance;
        return instance;
    }

    ThemeManager::ThemeManager() {
        defaultTheme_ = CreateDefaultDarkTheme();
        themes_["dark"] = defaultTheme_;
        themes_["neon"] = CreateDefaultNeonTheme();
        themes_["minimal"] = CreateDefaultMinimalTheme();

        for (const auto& [name, _] : themes_) {
            themeNames_.push_back(name);
        }
    }

    ThemeProfile ThemeManager::CreateDefaultDarkTheme() {
        ThemeProfile tp;
        tp.name = "dark";
        tp.author = "GameOverlay Pro";
        tp.description = "Стандартная тёмная тема";
        tp.windowRounding = 8.0f;
        tp.frameRounding = 4.0f;
        tp.borderSize = 1.0f;
        tp.alpha = 0.90f;
        tp.colors["primary"] = ThemeColor(0.12f, 0.12f, 0.14f, 0.90f);
        tp.colors["secondary"] = ThemeColor(0.18f, 0.18f, 0.22f, 0.85f);
        tp.colors["accent"] = ThemeColor(0.35f, 0.55f, 0.95f, 1.0f);
        tp.colors["text"] = ThemeColor(0.92f, 0.92f, 0.95f, 1.0f);
        tp.colors["border"] = ThemeColor(0.28f, 0.28f, 0.35f, 0.60f);
        return tp;
    }

    ThemeProfile ThemeManager::CreateDefaultNeonTheme() {
        ThemeProfile tp;
        tp.name = "neon";
        tp.author = "GameOverlay Pro";
        tp.description = "Киберпанк неоновая тема";
        tp.windowRounding = 10.0f;
        tp.frameRounding = 6.0f;
        tp.borderSize = 2.0f;
        tp.alpha = 0.85f;
        tp.colors["primary"] = ThemeColor(0.06f, 0.04f, 0.12f, 0.90f);
        tp.colors["secondary"] = ThemeColor(0.12f, 0.08f, 0.22f, 0.85f);
        tp.colors["accent"] = ThemeColor(1.00f, 0.15f, 0.80f, 1.0f);
        tp.colors["text"] = ThemeColor(0.95f, 0.95f, 1.00f, 1.0f);
        tp.colors["border"] = ThemeColor(0.00f, 1.00f, 0.90f, 0.90f);
        return tp;
    }

    ThemeProfile ThemeManager::CreateDefaultMinimalTheme() {
        ThemeProfile tp;
        tp.name = "minimal";
        tp.author = "GameOverlay Pro";
        tp.description = "Минималистичный светлый стиль";
        tp.windowRounding = 4.0f;
        tp.frameRounding = 2.0f;
        tp.borderSize = 0.5f;
        tp.alpha = 0.75f;
        tp.colors["primary"] = ThemeColor(0.10f, 0.10f, 0.10f, 0.75f);
        tp.colors["secondary"] = ThemeColor(0.15f, 0.15f, 0.15f, 0.70f);
        tp.colors["accent"] = ThemeColor(0.80f, 0.80f, 0.80f, 1.0f);
        tp.colors["text"] = ThemeColor(0.90f, 0.90f, 0.90f, 1.0f);
        tp.colors["border"] = ThemeColor(0.30f, 0.30f, 0.30f, 0.40f);
        return tp;
    }

    void ThemeManager::LoadThemesFromDirectory(const std::string& themesDir) {
        std::vector<std::string> files = {
            themesDir + "/dark.json",
            themesDir + "/neon.json",
            themesDir + "/minimal.json"
        };

        for (const auto& fp : files) {
            std::ifstream file(fp);
            if (!file.is_open()) continue;

            try {
                std::string content((std::istreambuf_iterator<char>(file)),
                                    std::istreambuf_iterator<char>());
                auto j = nlohmann::json::parse(content);
                ThemeProfile tp;
                tp.name = j.value("theme_name", "custom");
                tp.author = j.value("author", "Unknown");
                tp.description = j.value("description", "");

                if (j.contains("ui")) {
                    auto ui = j["ui"];
                    tp.windowRounding = ui.value("window_rounding", 6.0f);
                    tp.frameRounding = ui.value("frame_rounding", 4.0f);
                    tp.borderSize = ui.value("border_size", 1.0f);
                    tp.alpha = ui.value("alpha", 0.90f);
                }

                if (j.contains("colors")) {
                    for (auto& [k, v] : j["colors"].items()) {
                        if (v.is_array() && v.size() >= 4) {
                            tp.colors[k] = ThemeColor(
                                v[0].get<float>(),
                                v[1].get<float>(),
                                v[2].get<float>(),
                                v[3].get<float>()
                            );
                        }
                    }
                }

                themes_[tp.name] = tp;
                bool found = false;
                for (const auto& name : themeNames_) {
                    if (name == tp.name) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    themeNames_.push_back(tp.name);
                }
                Utils::Logger::GetInstance().Info("Загружена тема оформления: " + tp.name);
            } catch (const std::exception& e) {
                Utils::Logger::GetInstance().Error("Ошибка разбора темы " + fp + ": " + e.what());
            }
        }
    }

    bool ThemeManager::ApplyTheme(const std::string& themeName) {
        auto it = themes_.find(themeName);
        if (it == themes_.end()) {
            Utils::Logger::GetInstance().Warn("Тема не найдена: " + themeName);
            return false;
        }

        currentThemeName_ = themeName;
        const ThemeProfile& tp = it->second;

        // В реальном ImGui здесь задаются Style.WindowRounding, FrameRounding, Colors[ImGuiCol_...]
        Utils::Logger::GetInstance().Info("Применена тема UI: " + themeName + " (" + tp.description + ")");
        return true;
    }

    bool ThemeManager::ExportTheme(const std::string& filePath, const ThemeProfile& theme) {
        nlohmann::json j;
        j["theme_name"] = theme.name;
        j["author"] = theme.author;
        j["description"] = theme.description;

        nlohmann::json ui = nlohmann::json::object();
        ui["window_rounding"] = theme.windowRounding;
        ui["frame_rounding"] = theme.frameRounding;
        ui["border_size"] = theme.borderSize;
        ui["alpha"] = theme.alpha;
        j["ui"] = ui;

        nlohmann::json colors = nlohmann::json::object();
        for (const auto& [name, c] : theme.colors) {
            nlohmann::json arr = nlohmann::json::array();
            arr.push_back(c.r);
            arr.push_back(c.g);
            arr.push_back(c.b);
            arr.push_back(c.a);
            colors[name] = arr;
        }
        j["colors"] = colors;

        std::ofstream file(filePath, std::ios::out | std::ios::trunc);
        if (!file.is_open()) {
            Utils::Logger::GetInstance().Error("Не удалось сохранить файл темы: " + filePath);
            return false;
        }
        file << j.dump(2);
        file.close();
        Utils::Logger::GetInstance().Info("Тема экспортирована в файл: " + filePath);
        return true;
    }

    const std::vector<std::string>& ThemeManager::GetAvailableThemeNames() const {
        return themeNames_;
    }

    const ThemeProfile& ThemeManager::GetCurrentTheme() const {
        auto it = themes_.find(currentThemeName_);
        if (it != themes_.end()) {
            return it->second;
        }
        return defaultTheme_;
    }

    std::string ThemeManager::GetCurrentThemeName() const {
        return currentThemeName_;
    }

} // namespace GameOverlay::Editor
