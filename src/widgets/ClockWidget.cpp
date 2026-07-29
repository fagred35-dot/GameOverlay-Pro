// ==============================================================================
// GameOverlay Pro — ClockWidget.cpp
// Реализация виджета часов и даты поверх экрана
// ==============================================================================

#include "widgets/ClockWidget.h"
#include "utils/Logger.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace GameOverlay::Widgets {

    ClockWidget::ClockWidget()
        : IWidget("clock", "Системные часы (Clock & Date)") {
        posX_ = 1700.0f;
        posY_ = 30.0f;
        width_ = 160.0f;
        height_ = 50.0f;
        color_[0] = 0.95f; color_[1] = 0.95f; color_[2] = 0.95f; color_[3] = 0.95f;
    }

    void ClockWidget::Init() {
        Utils::Logger::GetInstance().Info("Инициализирован ClockWidget [format24h=" +
                                          std::string(format24h_ ? "yes" : "no") + "]");
    }

    void ClockWidget::Update(float dt) {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now) + tzOffsetHours_ * 3600;
        std::tm tm_buf{};
#if defined(_MSC_VER)
        localtime_s(&tm_buf, &t);
#else
        localtime_r(&t, &tm_buf);
#endif

        std::stringstream ssTime;
        if (format24h_) {
            ssTime << std::put_time(&tm_buf, "%H:%M:%S");
        } else {
            ssTime << std::put_time(&tm_buf, "%I:%M:%S %p");
        }
        timeStr_ = ssTime.str();

        if (showDate_) {
            std::stringstream ssDate;
            ssDate << std::put_time(&tm_buf, "%Y-%m-%d");
            dateStr_ = ssDate.str();
        }
    }

    void ClockWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 textCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.10f, 0.70f * alpha_));

        float actualHeight = showDate_ ? height_ + 20.0f : height_;
        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + actualHeight), bgCol, 6.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + actualHeight), textCol, 6.0f, 0, 1.0f);

        drawList->AddText(ImVec2(pos.x + 20.0f, pos.y + 16.0f), textCol, timeStr_.c_str());

        if (showDate_) {
            drawList->AddText(ImVec2(pos.x + 20.0f, pos.y + 36.0f), textCol, dateStr_.c_str());
        }
    }

    void ClockWidget::RenderProperties() {
        ImGui::Text("Настройки часов");
        ImGui::Separator();
        ImGui::Checkbox("Формат 24 часа", &format24h_);
        ImGui::Checkbox("Отображать дату", &showDate_);
        ImGui::SliderInt("Смещение часового пояса", &tzOffsetHours_, -12, 12);
        ImGui::ColorEdit4("Цвет текста", color_);
    }

    void ClockWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["format_24h"] = format24h_;
        config["show_date"] = showDate_;
        config["tz_offset"] = tzOffsetHours_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void ClockWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", true);
        posX_ = config.value("x", 1700.0f);
        posY_ = config.value("y", 30.0f);
        format24h_ = config.value("format_24h", true);
        showDate_ = config.value("show_date", false);
        tzOffsetHours_ = config.value("tz_offset", 0);
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Widgets
