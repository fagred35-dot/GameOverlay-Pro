#ifndef GAMEOVERLAY_THEME_MANAGER_H
#define GAMEOVERLAY_THEME_MANAGER_H

// ==============================================================================
// GameOverlay Pro — ThemeManager.h
// Управление цветовыми темами и скинами интерфейса ImGui.
// Загрузка из файлов JSON (dark.json, neon.json, minimal.json), сохранение
// и экспорт пользовательских тем.
// ==============================================================================

#include "third_party/nlohmann/json.hpp"
#include "third_party/imgui/imgui.h"
#include <string>
#include <map>
#include <vector>

namespace GameOverlay::Editor {

    struct ThemeColor {
        float r = 1.0f, g = 1.0f, b = 1.0f, a = 1.0f;
        ThemeColor() = default;
        ThemeColor(float _r, float _g, float _b, float _a = 1.0f) : r(_r), g(_g), b(_b), a(_a) {}
        
        ImVec4 ToImVec4() const { return ImVec4(r, g, b, a); }
    };

    struct ThemeProfile {
        std::string name;
        std::string author;
        std::string description;
        float windowRounding = 6.0f;
        float frameRounding = 4.0f;
        float borderSize = 1.0f;
        float alpha = 0.90f;
        std::map<std::string, ThemeColor> colors;
    };

    class ThemeManager {
    public:
        static ThemeManager& GetInstance();

        // Загружает доступные темы из каталога config/themes/
        void LoadThemesFromDirectory(const std::string& themesDir = "config/themes");

        // Применяет тему с указанным именем к текущему контексту ImGui
        bool ApplyTheme(const std::string& themeName);

        // Сохраняет/экспортирует текущую тему в JSON файл
        bool ExportTheme(const std::string& filePath, const ThemeProfile& theme);

        const std::vector<std::string>& GetAvailableThemeNames() const;
        const ThemeProfile& GetCurrentTheme() const;
        std::string GetCurrentThemeName() const;

        static ThemeProfile CreateDefaultDarkTheme();
        static ThemeProfile CreateDefaultNeonTheme();
        static ThemeProfile CreateDefaultMinimalTheme();

    private:
        ThemeManager();
        ~ThemeManager() = default;

        std::map<std::string, ThemeProfile> themes_;
        std::vector<std::string> themeNames_;
        std::string currentThemeName_ = "dark";
        ThemeProfile defaultTheme_;
    };

} // namespace GameOverlay::Editor

#endif // GAMEOVERLAY_THEME_MANAGER_H
