#ifndef GAMEOVERLAY_PLUGIN_API_H
#define GAMEOVERLAY_PLUGIN_API_H

// ==============================================================================
// GameOverlay Pro — PluginAPI.h
// Экспортируемый API для Lua-плагинов: отрисовка текста и примитивов,
// получение метрик системы и выполнение HTTP GET запросов.
// ==============================================================================

#include "third_party/sol/sol.hpp"
#include <string>

namespace GameOverlay::Plugins {

    class PluginAPI {
    public:
        static void RegisterAPI(sol::state& lua);

        // API методы для отрисовки из Lua
        static void DrawText(const std::string& text, float x, float y, float r, float g, float b, float a);
        static void DrawRect(float x, float y, float w, float h, float r, float g, float b, float a);

        // Получение системных метрик для плагинов
        static float GetCpuUsage();
        static float GetGpuUsage();
        static float GetCurrentFps();

        // Выполнение простого HTTP GET (через libcurl или заглушку)
        static std::string HttpGet(const std::string& url);
    };

} // namespace GameOverlay::Plugins

#endif // GAMEOVERLAY_PLUGIN_API_H
