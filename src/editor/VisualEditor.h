#ifndef GAMEOVERLAY_VISUAL_EDITOR_H
#define GAMEOVERLAY_VISUAL_EDITOR_H

// ==============================================================================
// GameOverlay Pro — VisualEditor.h
// Интерактивный режим визуального редактора (вызывается по Ctrl+Shift+E).
// Обеспечивает перетаскивание виджетов мышью (Drag & Drop), привязку к сетке
// (Snap-to-Grid) и краям экрана (Snap-to-Edge), а также 4 выдвижные панели
// (Top, Bottom, Left, Right) со скругленными рамками.
// ==============================================================================

#include "widgets/IWidget.h"
#include <memory>
#include <string>

namespace GameOverlay::Editor {

    class VisualEditor {
    public:
        static VisualEditor& GetInstance();

        void Init();
        void Update(float dt);
        void Render();

        bool IsEditorActive() const { return active_; }
        void SetEditorActive(bool active);
        void ToggleEditor();

        // Функции привязки координат (Snapping)
        void ApplySnapping(float& x, float& y, float width, float height, int monitorId) const;

        bool IsSnapToGrid() const { return snapToGrid_; }
        void SetSnapToGrid(bool snap) { snapToGrid_ = snap; }

        float GetGridSize() const { return gridSize_; }
        void SetGridSize(float size) { gridSize_ = size; }

    private:
        VisualEditor() = default;
        ~VisualEditor() = default;

        void RenderGrid(ImDrawList* drawList);
        void RenderTopPanel();
        void RenderBottomPanel();
        void RenderLeftPanel();
        void RenderRightPanel();
        void HandleWidgetDragging();

        bool active_ = false;
        bool snapToGrid_ = true;
        bool snapToEdge_ = true;
        float gridSize_ = 20.0f;
        float snapDistance_ = 15.0f;

        // Состояние выдвижных панелей
        bool topPanelOpen_ = true;
        bool bottomPanelOpen_ = true;
        bool leftPanelOpen_ = true;
        bool rightPanelOpen_ = true;
    };

} // namespace GameOverlay::Editor

#endif // GAMEOVERLAY_VISUAL_EDITOR_H
