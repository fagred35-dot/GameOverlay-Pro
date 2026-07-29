// ==============================================================================
// GameOverlay Pro — WidgetManager.cpp
// Реализация реестра виджетов, Z-сортировки и управления жизненным циклом
// ==============================================================================

#include "widgets/WidgetManager.h"
#include "utils/Logger.h"
#include <algorithm>

namespace GameOverlay::Widgets {

    WidgetManager& WidgetManager::GetInstance() {
        static WidgetManager instance;
        return instance;
    }

    void WidgetManager::InitAll() {
        for (auto& w : widgets_) {
            w->Init();
        }
        SortByZIndex();
        isDirty_ = true;
        Utils::Logger::GetInstance().Info("Инициализировано виджетов: " + std::to_string(widgets_.size()));
    }

    void WidgetManager::UpdateAll(float dt) {
        for (auto& w : widgets_) {
            if (w->IsEnabled()) {
                w->Update(dt);
            }
        }
        // В реальном оверлее dirty устанавливается, если изменились данные или алерты
        isDirty_ = true;
    }

    void WidgetManager::RenderAll(bool interactiveMode) {
        for (auto& w : widgets_) {
            if (w->IsEnabled()) {
                w->Render();
            }
        }
    }

    void WidgetManager::RegisterWidget(std::shared_ptr<IWidget> widget) {
        if (!widget) return;
        // Проверяем на дубликаты
        for (auto& w : widgets_) {
            if (w->GetId() == widget->GetId()) {
                w = widget;
                SortByZIndex();
                isDirty_ = true;
                return;
            }
        }
        widgets_.push_back(std::move(widget));
        SortByZIndex();
        isDirty_ = true;
    }

    void WidgetManager::UnregisterWidget(const std::string& id) {
        auto it = std::remove_if(widgets_.begin(), widgets_.end(),
            [&id](const std::shared_ptr<IWidget>& w) { return w->GetId() == id; });
        if (it != widgets_.end()) {
            widgets_.erase(it, widgets_.end());
            isDirty_ = true;
        }
    }

    std::shared_ptr<IWidget> WidgetManager::GetWidget(const std::string& id) const {
        for (const auto& w : widgets_) {
            if (w->GetId() == id) {
                return w;
            }
        }
        return nullptr;
    }

    const std::vector<std::shared_ptr<IWidget>>& WidgetManager::GetAllWidgets() const {
        return widgets_;
    }

    std::shared_ptr<IWidget> WidgetManager::GetSelectedWidget() const {
        return selectedWidget_;
    }

    void WidgetManager::SetSelectedWidget(const std::string& id) {
        for (auto& w : widgets_) {
            bool sel = (w->GetId() == id);
            w->SetSelected(sel);
            if (sel) {
                selectedWidget_ = w;
            }
        }
        if (id.empty()) {
            selectedWidget_ = nullptr;
        }
        isDirty_ = true;
    }

    void WidgetManager::SortByZIndex() {
        std::stable_sort(widgets_.begin(), widgets_.end(),
            [](const std::shared_ptr<IWidget>& a, const std::shared_ptr<IWidget>& b) {
                return a->GetZIndex() < b->GetZIndex();
            });
    }

    void WidgetManager::Clear() {
        widgets_.clear();
        selectedWidget_ = nullptr;
        isDirty_ = true;
    }

} // namespace GameOverlay::Widgets
