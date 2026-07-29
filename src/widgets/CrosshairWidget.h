#ifndef GAMEOVERLAY_CROSSHAIR_WIDGET_H
#define GAMEOVERLAY_CROSSHAIR_WIDGET_H

// ==============================================================================
// GameOverlay Pro — CrosshairWidget.h
// Виджет игрового прицела поверх экрана. Поддерживает стили: Точка (Dot),
// Крест (Cross), Круг (Circle) и пользовательский PNG.
// Полная настройка цвета, размера, зазора (gap), толщины линий и контура.
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>

namespace GameOverlay::Widgets {

    enum class CrosshairStyle {
        Dot = 0,
        Cross,
        Circle,
        CustomPNG
    };

    class CrosshairWidget : public IWidget {
    public:
        CrosshairWidget();
        ~CrosshairWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        // Управление стилями и параметрами
        CrosshairStyle GetStyle() const { return style_; }
        void SetStyle(CrosshairStyle style) { style_ = style; }

        float GetSize() const { return size_; }
        void SetSize(float size) { size_ = size; }

        float GetGap() const { return gap_; }
        void SetGap(float gap) { gap_ = gap; }

        float GetThickness() const { return thickness_; }
        void SetThickness(float thickness) { thickness_ = thickness; }

        bool HasOutline() const { return outline_; }
        void SetOutline(bool outline) { outline_ = outline; }

        const std::string& GetCustomPngPath() const { return customPngPath_; }
        void SetCustomPngPath(const std::string& path) { customPngPath_ = path; }

    private:
        void DrawOutlineLine(ImDrawList* drawList, const ImVec2& p1, const ImVec2& p2, ImU32 color, ImU32 outlineCol, float thickness);

        CrosshairStyle style_ = CrosshairStyle::Cross;
        float size_ = 14.0f;
        float gap_ = 4.0f;
        float thickness_ = 2.0f;
        bool outline_ = true;
        float outlineColor_[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
        std::string customPngPath_ = "assets/crosshairs/custom.png";
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_CROSSHAIR_WIDGET_H
