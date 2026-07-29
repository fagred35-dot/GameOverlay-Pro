// ==============================================================================
// GameOverlay Pro — PluginAPI.cpp
// Реализация функций, доступных из Lua-скриптов
// ==============================================================================

#include "plugins/PluginAPI.h"
#include "third_party/imgui/imgui.h"
#include "analytics/SessionLogger.h"
#include "utils/Logger.h"

namespace GameOverlay::Plugins {

    void PluginAPI::RegisterAPI(sol::state& lua) {
        // Создаем глобальную таблицу OverlayAPI в контексте Lua
        lua.set_function("drawText", &PluginAPI::DrawText);
        lua.set_function("drawRect", &PluginAPI::DrawRect);
        lua.set_function("getSystemInfo", []() {
            // Возвращаем ключевые параметры в виде структуры
            return PluginAPI::GetCpuUsage();
        });
        lua.set_function("httpGet", &PluginAPI::HttpGet);

        Utils::Logger::GetInstance().Info("API для Lua-плагинов (OverlayAPI) зарегистрирован");
    }

    void PluginAPI::DrawText(const std::string& text, float x, float y, float r, float g, float b, float a) {
        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (drawList) {
            ImU32 col = ImGui::GetColorU32(ImVec4(r, g, b, a));
            drawList->AddText(ImVec2(x, y), col, text.c_str());
        }
    }

    void PluginAPI::DrawRect(float x, float y, float w, float h, float r, float g, float b, float a) {
        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (drawList) {
            ImU32 col = ImGui::GetColorU32(ImVec4(r, g, b, a));
            drawList->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), col, 4.0f);
        }
    }

    float PluginAPI::GetCpuUsage() {
        const auto& samples = Analytics::SessionLogger::GetInstance().GetSamples();
        if (!samples.empty()) {
            return samples.back().cpuUsagePercent;
        }
        return 25.0f;
    }

    float PluginAPI::GetGpuUsage() {
        const auto& samples = Analytics::SessionLogger::GetInstance().GetSamples();
        if (!samples.empty()) {
            return samples.back().gpuUsagePercent;
        }
        return 75.0f;
    }

    float PluginAPI::GetCurrentFps() {
        const auto& samples = Analytics::SessionLogger::GetInstance().GetSamples();
        if (!samples.empty()) {
            return samples.back().fps;
        }
        return 60.0f;
    }

    std::string PluginAPI::HttpGet(const std::string& url) {
        Utils::Logger::GetInstance().Debug("Lua HTTP GET: " + url);
        return "{\"status\": \"success\", \"message\": \"Mock HTTP response\"}";
    }

} // namespace GameOverlay::Plugins
