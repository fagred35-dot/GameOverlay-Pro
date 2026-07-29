// ==============================================================================
// GameOverlay Pro — PropertyPanel.cpp
// Реализация графического интерфейса панели свойств ImGui
// ==============================================================================

#include "editor/PropertyPanel.h"
#include "widgets/WidgetManager.h"
#include "editor/MonitorSelector.h"
#include "utils/Logger.h"

namespace GameOverlay::Editor {

    PropertyPanel& PropertyPanel::GetInstance() {
        static PropertyPanel instance;
        return instance;
    }

    void PropertyPanel::Render() {
        auto widget = Widgets::WidgetManager::GetInstance().GetSelectedWidget();
        if (!widget) {
            return;
        }

        ImGui::SetNextWindowPos(ImVec2(1600.0f, 60.0f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(300.0f, 500.0f), ImGuiCond_FirstUseEver);

        if (ImGui::Begin("Панель свойств", nullptr, 0)) {
            ImGui::Text("Виджет: %s", widget->GetName().c_str());
            ImGui::Text("ID:     %s", widget->GetId().c_str());
            ImGui::Separator();

            bool enabled = widget->IsEnabled();
            if (ImGui::Checkbox("Включен", &enabled)) {
                widget->SetEnabled(enabled);
                Widgets::WidgetManager::GetInstance().SetDirty(true);
            }

            float x = widget->GetPosX();
            float y = widget->GetPosY();
            bool posChanged = false;
            if (ImGui::SliderFloat("Позиция X", &x, 0.0f, 3840.0f, "%.0f")) posChanged = true;
            if (ImGui::SliderFloat("Позиция Y", &y, 0.0f, 2160.0f, "%.0f")) posChanged = true;
            if (posChanged) {
                widget->SetPosX(x);
                widget->SetPosY(y);
                Widgets::WidgetManager::GetInstance().SetDirty(true);
            }

            float w = widget->GetWidth();
            float h = widget->GetHeight();
            bool sizeChanged = false;
            if (ImGui::SliderFloat("Ширина", &w, 20.0f, 1920.0f, "%.0f")) sizeChanged = true;
            if (ImGui::SliderFloat("Высота", &h, 20.0f, 1080.0f, "%.0f")) sizeChanged = true;
            if (sizeChanged) {
                widget->SetWidth(w);
                widget->SetHeight(h);
                Widgets::WidgetManager::GetInstance().SetDirty(true);
            }

            float alpha = widget->GetAlpha();
            if (ImGui::SliderFloat("Прозрачность", &alpha, 0.1f, 1.0f, "%.2f")) {
                widget->SetAlpha(alpha);
                Widgets::WidgetManager::GetInstance().SetDirty(true);
            }

            int monId = widget->GetMonitorId();
            if (ImGui::SliderInt("Монитор", &monId, 0, 3)) {
                widget->SetMonitorId(monId);
                Widgets::WidgetManager::GetInstance().SetDirty(true);
            }

            int zIdx = widget->GetZIndex();
            if (ImGui::SliderInt("Слой (Z-Order)", &zIdx, -10, 10)) {
                widget->SetZIndex(zIdx);
                Widgets::WidgetManager::GetInstance().SortByZIndex();
                Widgets::WidgetManager::GetInstance().SetDirty(true);
            }

            ImGui::Separator();
            // Отрисовка специфичных свойств виджета
            widget->RenderProperties();
        }
        ImGui::End();
    }

} // namespace GameOverlay::Editor
