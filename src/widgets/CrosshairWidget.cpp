// ==============================================================================
// GameOverlay Pro — CrosshairWidget.cpp
// Реализация отрисовки различных типов прицела в центре экрана
// ==============================================================================

#include "widgets/CrosshairWidget.h"
#include "utils/Logger.h"

namespace GameOverlay::Widgets {

    CrosshairWidget::CrosshairWidget()
        : IWidget("crosshair", "Игровой прицел (Crosshair)") {
        posX_ = 960.0f;
        posY_ = 540.0f;
        width_ = 64.0f;
        height_ = 64.0f;
        color_[0] = 0.0f; color_[1] = 1.0f; color_[2] = 0.0f; color_[3] = 0.95f; // зелёный прицел по умолчанию
    }

    void CrosshairWidget::Init() {
        Utils::Logger::GetInstance().Info("Инициализирован CrosshairWidget [style=" +
                                          std::to_string(static_cast<int>(style_)) + "]");
    }

    void CrosshairWidget::Update(float dt) {
        // Прицел обычно статичен, анимации могут применяться при стрельбе или hover
    }

    void CrosshairWidget::DrawOutlineLine(ImDrawList* drawList, const ImVec2& p1, const ImVec2& p2,
                                          ImU32 color, ImU32 outlineCol, float thickness) {
        if (!drawList) return;
        if (outline_) {
            drawList->AddLine(p1, p2, outlineCol, thickness + 2.0f);
        }
        drawList->AddLine(p1, p2, color, thickness);
    }

    void CrosshairWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 center(posX_, posY_);
        ImU32 col = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 outlineCol = ImGui::GetColorU32(ImVec4(outlineColor_[0], outlineColor_[1], outlineColor_[2], outlineColor_[3] * alpha_));

        switch (style_) {
            case CrosshairStyle::Dot: {
                float radius = size_ / 4.0f;
                if (outline_) {
                    drawList->AddCircleFilled(center, radius + 1.0f, outlineCol, 16);
                }
                drawList->AddCircleFilled(center, radius, col, 16);
                break;
            }
            case CrosshairStyle::Cross: {
                // Горизонтальные и вертикальные линии
                DrawOutlineLine(drawList, ImVec2(center.x - size_, center.y), ImVec2(center.x - gap_, center.y), col, outlineCol, thickness_);
                DrawOutlineLine(drawList, ImVec2(center.x + gap_, center.y), ImVec2(center.x + size_, center.y), col, outlineCol, thickness_);
                DrawOutlineLine(drawList, ImVec2(center.x, center.y - size_), ImVec2(center.x, center.y - gap_), col, outlineCol, thickness_);
                DrawOutlineLine(drawList, ImVec2(center.x, center.y + gap_), ImVec2(center.x, center.y + size_), col, outlineCol, thickness_);
                break;
            }
            case CrosshairStyle::Circle: {
                if (outline_) {
                    drawList->AddCircle(center, size_, outlineCol, 24, thickness_ + 2.0f);
                }
                drawList->AddCircle(center, size_, col, 24, thickness_);
                break;
            }
            case CrosshairStyle::CustomPNG: {
                // В реальном DX11 здесь отрисовывается текстура из shader resource view
                drawList->AddRect(ImVec2(center.x - size_, center.y - size_),
                                  ImVec2(center.x + size_, center.y + size_), col, 0.0f, 0, thickness_);
                drawList->AddText(ImVec2(center.x - size_, center.y - size_ - 15), col, "PNG");
                break;
            }
        }
    }

    void CrosshairWidget::RenderProperties() {
        ImGui::Text("Настройки прицела");
        ImGui::Separator();

        int currentStyle = static_cast<int>(style_);
        if (ImGui::SliderInt("Стиль (0=Точка,1=Крест,2=Круг,3=PNG)", &currentStyle, 0, 3)) {
            style_ = static_cast<CrosshairStyle>(currentStyle);
        }

        ImGui::SliderFloat("Размер", &size_, 4.0f, 64.0f, "%.1f");
        ImGui::SliderFloat("Зазор (Gap)", &gap_, 0.0f, 20.0f, "%.1f");
        ImGui::SliderFloat("Толщина", &thickness_, 1.0f, 10.0f, "%.1f");
        ImGui::Checkbox("Контур (Outline)", &outline_);
        ImGui::ColorEdit4("Цвет прицела", color_);
        ImGui::ColorEdit4("Цвет контура", outlineColor_);
    }

    void CrosshairWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["style"] = static_cast<int>(style_);
        config["x"] = posX_;
        config["y"] = posY_;
        config["size"] = size_;
        config["gap"] = gap_;
        config["thickness"] = thickness_;
        config["outline"] = outline_;
        config["custom_png"] = customPngPath_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["outline_color"] = { outlineColor_[0], outlineColor_[1], outlineColor_[2], outlineColor_[3] };
        config["monitor_id"] = monitorId_;
    }

    void CrosshairWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", true);
        style_ = static_cast<CrosshairStyle>(config.value("style", 1));
        posX_ = config.value("x", 960.0f);
        posY_ = config.value("y", 540.0f);
        size_ = config.value("size", 14.0f);
        gap_ = config.value("gap", 4.0f);
        thickness_ = config.value("thickness", 2.0f);
        outline_ = config.value("outline", true);
        customPngPath_ = config.value("custom_png", "assets/crosshairs/custom.png");
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
        if (config.contains("outline_color") && config["outline_color"].is_array() && config["outline_color"].size() >= 4) {
            outlineColor_[0] = config["outline_color"][0].get<float>();
            outlineColor_[1] = config["outline_color"][1].get<float>();
            outlineColor_[2] = config["outline_color"][2].get<float>();
            outlineColor_[3] = config["outline_color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Widgets
