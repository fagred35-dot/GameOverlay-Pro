#ifndef GAMEOVERLAY_IWIDGET_H
#define GAMEOVERLAY_IWIDGET_H

// ==============================================================================
// GameOverlay Pro — IWidget.h
// Базовый интерфейс для всех визуальных виджетов оверлея.
// Обеспечивает единый жизненный цикл (Init / Update / Render), поддержку
// свойств в визуальном редакторе и сериализацию/десериализацию в JSON.
// ==============================================================================

#include "third_party/nlohmann/json.hpp"
#include "third_party/imgui/imgui.h"
#include <string>

namespace GameOverlay::Widgets {

    class IWidget {
    public:
        IWidget(std::string id, std::string name)
            : id_(std::move(id)), name_(std::move(name)) {}

        virtual ~IWidget() = default;

        // Жизненный цикл виджета
        virtual void Init() = 0;
        virtual void Update(float dt) = 0;
        virtual void Render() = 0;

        // Отрисовка элементов управления свойствами в PropertyPanel (Режим редактора)
        virtual void RenderProperties() = 0;

        // Сериализация и десериализация настроек
        virtual void SaveConfig(nlohmann::json& config) const = 0;
        virtual void LoadConfig(const nlohmann::json& config) = 0;

        // Геттеры и сеттеры общих параметров виджета
        const std::string& GetId() const { return id_; }
        const std::string& GetName() const { return name_; }

        bool IsEnabled() const { return enabled_; }
        void SetEnabled(bool enabled) { enabled_ = enabled; }

        float GetPosX() const { return posX_; }
        void SetPosX(float x) { posX_ = x; }

        float GetPosY() const { return posY_; }
        void SetPosY(float y) { posY_ = y; }

        float GetWidth() const { return width_; }
        void SetWidth(float w) { width_ = w; }

        float GetHeight() const { return height_; }
        void SetHeight(float h) { height_ = h; }

        float GetAlpha() const { return alpha_; }
        void SetAlpha(float alpha) { alpha_ = alpha; }

        const float* GetColor() const { return color_; }
        void SetColor(float r, float g, float b, float a = 1.0f) {
            color_[0] = r; color_[1] = g; color_[2] = b; color_[3] = a;
        }

        int GetMonitorId() const { return monitorId_; }
        void SetMonitorId(int monitorId) { monitorId_ = monitorId; }

        int GetZIndex() const { return zIndex_; }
        void SetZIndex(int zIndex) { zIndex_ = zIndex; }

        // Состояние в режиме визуального редактора
        bool IsHovered() const { return isHovered_; }
        void SetHovered(bool hovered) { isHovered_ = hovered; }

        bool IsSelected() const { return isSelected_; }
        void SetSelected(bool selected) { isSelected_ = selected; }

        bool IsDragging() const { return isDragging_; }
        void SetDragging(bool dragging) { isDragging_ = dragging; }

    protected:
        std::string id_;
        std::string name_;
        bool enabled_ = true;
        float posX_ = 100.0f;
        float posY_ = 100.0f;
        float width_ = 200.0f;
        float height_ = 100.0f;
        float alpha_ = 1.0f;
        float color_[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        int monitorId_ = 0;
        int zIndex_ = 0;

        bool isHovered_ = false;
        bool isSelected_ = false;
        bool isDragging_ = false;
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_IWIDGET_H
