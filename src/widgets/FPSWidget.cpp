// ==============================================================================
// GameOverlay Pro — FPSWidget.cpp
// Реализация счетчика FPS, расчета 1% Low / 0.1% Low и построения графика
// ==============================================================================

#include "widgets/FPSWidget.h"
#include "utils/MathUtils.h"
#include "utils/Logger.h"
#include <numeric>
#include <algorithm>

namespace GameOverlay::Widgets {

    FPSWidget::FPSWidget()
        : IWidget("fps_counter", "Счетчик FPS (FPS & Frametime)") {
        posX_ = 20.0f;
        posY_ = 20.0f;
        width_ = 220.0f;
        height_ = 90.0f;
        color_[0] = 1.0f; color_[1] = 0.9f; color_[2] = 0.2f; color_[3] = 1.0f; // жёлто-золотистый
        fpsHistory_.reserve(historySize_);
        frametimeHistory_.reserve(historySize_);
    }

    void FPSWidget::Init() {
        fpsHistory_.clear();
        frametimeHistory_.clear();
        Utils::Logger::GetInstance().Info("Инициализирован FPSWidget [history=" + std::to_string(historySize_) + "]");
    }

    void FPSWidget::PushFrameTime(float dt) {
        if (dt <= 0.0001f) {
            dt = 0.0001f;
        }

        frametimeMs_ = dt * 1000.0f;
        currentFps_ = 1.0f / dt;

        if (fpsHistory_.size() >= historySize_) {
            fpsHistory_.erase(fpsHistory_.begin());
            frametimeHistory_.erase(frametimeHistory_.begin());
        }

        fpsHistory_.push_back(currentFps_);
        frametimeHistory_.push_back(frametimeMs_);

        RecalculateStats();
    }

    void FPSWidget::Update(float dt) {
        PushFrameTime(dt);
    }

    void FPSWidget::RecalculateStats() {
        if (fpsHistory_.empty()) {
            return;
        }

        float sum = 0.0f;
        minFps_ = fpsHistory_[0];
        maxFps_ = fpsHistory_[0];

        for (float val : fpsHistory_) {
            sum += val;
            if (val < minFps_) minFps_ = val;
            if (val > maxFps_) maxFps_ = val;
        }

        avgFps_ = sum / static_cast<float>(fpsHistory_.size());
        fps1Low_ = Utils::MathUtils::CalculatePercentile(fpsHistory_, 1.0f);
        fps01Low_ = Utils::MathUtils::CalculatePercentile(fpsHistory_, 0.1f);
    }

    void FPSWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 textColor = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.10f, 0.70f * alpha_));

        // Фоновая плашка
        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 6.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), textColor, 6.0f, 0, 1.0f);

        // Текст FPS и Frametime
        char buffer[128];
        snprintf(buffer, sizeof(buffer), "FPS: %.0f (%.1f ms)", currentFps_, frametimeMs_);
        drawList->AddText(ImVec2(pos.x + 10.0f, pos.y + 8.0f), textColor, buffer);

        if (showMinMax_) {
            snprintf(buffer, sizeof(buffer), "AVG: %.0f | MIN: %.0f | MAX: %.0f", avgFps_, minFps_, maxFps_);
            drawList->AddText(ImVec2(pos.x + 10.0f, pos.y + 26.0f), textColor, buffer);
        }

        if (show01Low_) {
            snprintf(buffer, sizeof(buffer), "1%% Low: %.0f | 0.1%% Low: %.0f", fps1Low_, fps01Low_);
            drawList->AddText(ImVec2(pos.x + 10.0f, pos.y + 44.0f), textColor, buffer);
        }

        if (showGraph_ && !fpsHistory_.empty()) {
            // График FPS (отрисовка через ImGui::PlotLines в окне редактора или полилинии в DrawList)
            float graphTop = pos.y + 64.0f;
            float graphHeight = height_ - 70.0f;
            float stepX = (width_ - 20.0f) / static_cast<float>(std::max((size_t)1, fpsHistory_.size() - 1));

            for (size_t i = 1; i < fpsHistory_.size(); ++i) {
                float v1 = Utils::MathUtils::Clamp(fpsHistory_[i - 1] / 144.0f, 0.0f, 1.0f);
                float v2 = Utils::MathUtils::Clamp(fpsHistory_[i] / 144.0f, 0.0f, 1.0f);
                ImVec2 p1(pos.x + 10.0f + static_cast<float>(i - 1) * stepX, graphTop + graphHeight * (1.0f - v1));
                ImVec2 p2(pos.x + 10.0f + static_cast<float>(i) * stepX, graphTop + graphHeight * (1.0f - v2));
                drawList->AddLine(p1, p2, textColor, 1.5f);
            }
        }
    }

    void FPSWidget::RenderProperties() {
        ImGui::Text("Настройки счетчика FPS");
        ImGui::Separator();
        ImGui::Checkbox("Отображать график", &showGraph_);
        ImGui::Checkbox("Отображать AVG / MIN / MAX", &showMinMax_);
        ImGui::Checkbox("Отображать 1%% / 0.1%% Low", &show01Low_);
        ImGui::ColorEdit4("Цвет текста", color_);
    }

    void FPSWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["show_graph"] = showGraph_;
        config["show_min_max"] = showMinMax_;
        config["show_01_low"] = show01Low_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void FPSWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", true);
        posX_ = config.value("x", 20.0f);
        posY_ = config.value("y", 20.0f);
        showGraph_ = config.value("show_graph", true);
        showMinMax_ = config.value("show_min_max", true);
        show01Low_ = config.value("show_01_low", true);
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Widgets
