#ifndef GAMEOVERLAY_PROPERTY_PANEL_H
#define GAMEOVERLAY_PROPERTY_PANEL_H

// ==============================================================================
// GameOverlay Pro — PropertyPanel.h
// Панель свойств визуального редактора: редактирование координат, размеров,
// прозрачности, привязки к мониторам и параметров выбранного виджета.
// ==============================================================================

#include "widgets/IWidget.h"
#include <memory>

namespace GameOverlay::Editor {

    class PropertyPanel {
    public:
        static PropertyPanel& GetInstance();

        // Отрисовывает окно свойств для текущего выбранного виджета
        void Render();

    private:
        PropertyPanel() = default;
        ~PropertyPanel() = default;
    };

} // namespace GameOverlay::Editor

#endif // GAMEOVERLAY_PROPERTY_PANEL_H
