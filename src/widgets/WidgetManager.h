#ifndef GAMEOVERLAY_WIDGET_MANAGER_H
#define GAMEOVERLAY_WIDGET_MANAGER_H

// ==============================================================================
// GameOverlay Pro — WidgetManager.h
// Менеджер виджетов: регистрация, управление Z-order, видимость,
// проверка изменений (Dirty Flag) для экономии ресурсов GPU/CPU.
// ==============================================================================

#include "widgets/IWidget.h"
#include <vector>
#include <memory>
#include <string>

namespace GameOverlay::Widgets {

    class WidgetManager {
    public:
        static WidgetManager& GetInstance();

        void InitAll();
        void UpdateAll(float dt);
        void RenderAll(bool interactiveMode);

        void RegisterWidget(std::shared_ptr<IWidget> widget);
        void UnregisterWidget(const std::string& id);

        std::shared_ptr<IWidget> GetWidget(const std::string& id) const;
        const std::vector<std::shared_ptr<IWidget>>& GetAllWidgets() const;

        std::shared_ptr<IWidget> GetSelectedWidget() const;
        void SetSelectedWidget(const std::string& id);

        // Флаг изменения состояния (Dirty flag) для рендера только при обновлениях
        bool IsDirty() const { return isDirty_; }
        void SetDirty(bool dirty = true) { isDirty_ = dirty; }

        // Сортирует виджеты по Z-order
        void SortByZIndex();

        void Clear();

    private:
        WidgetManager() = default;
        ~WidgetManager() = default;

        std::vector<std::shared_ptr<IWidget>> widgets_;
        std::shared_ptr<IWidget> selectedWidget_ = nullptr;
        bool isDirty_ = true;
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_WIDGET_MANAGER_H
