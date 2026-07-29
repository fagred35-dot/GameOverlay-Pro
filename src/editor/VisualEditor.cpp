// ==============================================================================
// GameOverlay Pro — VisualEditor.cpp
// Реализация визуального редактора, панелей и привязки (Snap-to-Grid/Edge)
// ==============================================================================

#include "editor/VisualEditor.h"
#include "editor/PropertyPanel.h"
#include "editor/MonitorSelector.h"
#include "editor/ThemeManager.h"
#include "widgets/WidgetManager.h"
#include "core/ProfileManager.h"
#include "analytics/SessionLogger.h"
#include "analytics/SessionReport.h"
#include "utils/Logger.h"
#include <cmath>
#include <algorithm>

namespace GameOverlay::Editor {

    VisualEditor& VisualEditor::GetInstance() {
        static VisualEditor instance;
        return instance;
    }

    void VisualEditor::Init() {
        active_ = false;
        Utils::Logger::GetInstance().Info("Инициализирован VisualEditor (хоткей: Ctrl+Shift+E)");
    }

    void VisualEditor::SetEditorActive(bool active) {
        if (active_ == active) return;
        active_ = active;
        Utils::Logger::GetInstance().Info(std::string("Режим редактора ") +
                                          (active_ ? "ВКЛЮЧЕН (Интерактивный режим)" : "ВЫКЛЮЧЕН (Click-through)"));
        Widgets::WidgetManager::GetInstance().SetDirty(true);
    }

    void VisualEditor::ToggleEditor() {
        SetEditorActive(!active_);
    }

    void VisualEditor::ApplySnapping(float& x, float& y, float width, float height, int monitorId) const {
        if (snapToGrid_ && gridSize_ > 1.0f) {
            x = std::round(x / gridSize_) * gridSize_;
            y = std::round(y / gridSize_) * gridSize_;
        }

        if (snapToEdge_) {
            const auto& mon = MonitorSelector::GetInstance().GetMonitor(monitorId);
            float left = static_cast<float>(mon.bounds.left);
            float top = static_cast<float>(mon.bounds.top);
            float right = static_cast<float>(mon.bounds.right);
            float bottom = static_cast<float>(mon.bounds.bottom);

            // Привязка к левому/правому краю
            if (std::abs(x - left) <= snapDistance_) x = left;
            if (std::abs((x + width) - right) <= snapDistance_) x = right - width;

            // Привязка к верхнему/нижнему краю
            if (std::abs(y - top) <= snapDistance_) y = top;
            if (std::abs((y + height) - bottom) <= snapDistance_) y = bottom - height;
        }
    }

    void VisualEditor::Update(float dt) {
        if (!active_) return;
        HandleWidgetDragging();
    }

    void VisualEditor::HandleWidgetDragging() {
        // В реальном цикле ImGui здесь проверяется IsItemHovered() && IsMouseDragging(0)
        // и координаты виджета обновляются с вызовом ApplySnapping
    }

    void VisualEditor::RenderGrid(ImDrawList* drawList) {
        if (!drawList || !snapToGrid_ || gridSize_ <= 4.0f) return;

        ImU32 gridCol = ImGui::GetColorU32(ImVec4(0.3f, 0.3f, 0.4f, 0.2f));
        for (float x = 0.0f; x <= 1920.0f; x += gridSize_) {
            drawList->AddLine(ImVec2(x, 0.0f), ImVec2(x, 1080.0f), gridCol, 1.0f);
        }
        for (float y = 0.0f; y <= 1080.0f; y += gridSize_) {
            drawList->AddLine(ImVec2(0.0f, y), ImVec2(1920.0f, y), gridCol, 1.0f);
        }
    }

    void VisualEditor::RenderTopPanel() {
        if (!topPanelOpen_) return;

        ImGui::SetNextWindowPos(ImVec2(300.0f, 10.0f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(1320.0f, 45.0f), ImGuiCond_FirstUseEver);

        if (ImGui::Begin("Верхняя панель управления (Top Bar)", nullptr, 0)) {
            ImGui::Text("РЕЖИМ РЕДАКТОРА");
            ImGui::SameLine();
            ImGui::Separator();
            ImGui::SameLine();

            // Выбор профиля
            ImGui::Text("Профиль:");
            ImGui::SameLine();
            auto profiles = Core::ProfileManager::GetInstance().GetAvailableProfileNames();
            std::string currProf = Core::ProfileManager::GetInstance().GetCurrentProfileName();
            for (const auto& p : profiles) {
                ImGui::SameLine();
                if (ImGui::Button((p + (p == currProf ? " [X]" : "")).c_str())) {
                    Core::ProfileManager::GetInstance().SwitchProfile(p);
                }
            }

            ImGui::SameLine();
            ImGui::Separator();
            ImGui::SameLine();
            ImGui::Checkbox("Привязка к сетке (Snap)", &snapToGrid_);
            ImGui::SameLine();
            ImGui::Checkbox("Привязка к краям", &snapToEdge_);
        }
        ImGui::End();
    }

    void VisualEditor::RenderBottomPanel() {
        if (!bottomPanelOpen_) return;

        ImGui::SetNextWindowPos(ImVec2(300.0f, 1020.0f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(1320.0f, 50.0f), ImGuiCond_FirstUseEver);

        if (ImGui::Begin("Нижняя панель (Session Stats & Quick Tools)", nullptr, 0)) {
            float dur = Analytics::SessionLogger::GetInstance().GetSessionDuration();
            ImGui::Text("Сессия: %.1f с | Событий: %d",
                        dur,
                        static_cast<int>(Analytics::SessionLogger::GetInstance().GetEvents().size()));
            ImGui::SameLine();
            ImGui::Separator();
            ImGui::SameLine();
            if (ImGui::Button("Сгенерировать отчёт")) {
                auto report = Analytics::SessionReport::GenerateReport(
                    Analytics::SessionLogger::GetInstance().GetSamples(),
                    Analytics::SessionLogger::GetInstance().GetEvents()
                );
                std::string txt = Analytics::SessionReport::FormatReportText(report);
                Utils::Logger::GetInstance().Info(txt);
            }
        }
        ImGui::End();
    }

    void VisualEditor::RenderLeftPanel() {
        if (!leftPanelOpen_) return;

        ImGui::SetNextWindowPos(ImVec2(10.0f, 60.0f), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(280.0f, 950.0f), ImGuiCond_FirstUseEver);

        if (ImGui::Begin("Панель виджетов (Left Toolbox)", nullptr, 0)) {
            ImGui::Text("Реестр виджетов оверлея");
            ImGui::Separator();

            const auto& widgets = Widgets::WidgetManager::GetInstance().GetAllWidgets();
            for (const auto& w : widgets) {
                bool enabled = w->IsEnabled();
                if (ImGui::Checkbox(w->GetName().c_str(), &enabled)) {
                    w->SetEnabled(enabled);
                    Widgets::WidgetManager::GetInstance().SetDirty(true);
                }
                ImGui::SameLine();
                if (ImGui::Button(("Выбрать##" + w->GetId()).c_str())) {
                    Widgets::WidgetManager::GetInstance().SetSelectedWidget(w->GetId());
                }
            }
        }
        ImGui::End();
    }

    void VisualEditor::RenderRightPanel() {
        if (!rightPanelOpen_) return;
        PropertyPanel::GetInstance().Render();
    }

    void VisualEditor::Render() {
        if (!active_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        RenderGrid(drawList);

        // Отрисовка 4 выдвижных панелей
        RenderTopPanel();
        RenderBottomPanel();
        RenderLeftPanel();
        RenderRightPanel();
    }

} // namespace GameOverlay::Editor
