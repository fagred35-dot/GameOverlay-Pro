// ==============================================================================
// GameOverlay Pro — NotesWidget.cpp
// Реализация отрисовки экранных заметок и стикеров
// ==============================================================================

#include "widgets/NotesWidget.h"
#include "utils/Logger.h"

namespace GameOverlay::Widgets {

    NotesWidget::NotesWidget()
        : IWidget("notes", "Экранные заметки (Sticky Notes)") {
        posX_ = 1500.0f;
        posY_ = 120.0f;
        width_ = 320.0f;
        height_ = 180.0f;
        color_[0] = 1.0f; color_[1] = 0.95f; color_[2] = 0.6f; color_[3] = 0.9f;
    }

    void NotesWidget::Init() {
        Utils::Logger::GetInstance().Info("Инициализирован NotesWidget");
    }

    void NotesWidget::Update(float dt) {
        // Заметки статичны до изменения пользователем в редакторе
    }

    void NotesWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 textCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.12f, 0.12f, 0.14f, 0.85f * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 6.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), textCol, 6.0f, 0, 1.0f);

        drawList->AddText(ImVec2(pos.x + 12.0f, pos.y + 12.0f), textCol, text_.c_str());
    }

    void NotesWidget::RenderProperties() {
        ImGui::Text("Настройки заметок");
        ImGui::Separator();
        // В редакторе можно менять текст через поле ввода
        ImGui::SliderFloat("Размер шрифта", &fontSize_, 10.0f, 32.0f);
        ImGui::ColorEdit4("Цвет заметок", color_);
    }

    void NotesWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["width"] = width_;
        config["height"] = height_;
        config["text"] = text_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void NotesWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", true);
        posX_ = config.value("x", 1500.0f);
        posY_ = config.value("y", 120.0f);
        width_ = config.value("width", 320.0f);
        height_ = config.value("height", 180.0f);
        text_ = config.value("text", "Заметки на сессию:\n1. Проверить билд");
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Widgets
