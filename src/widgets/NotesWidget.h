#ifndef GAMEOVERLAY_NOTES_WIDGET_H
#define GAMEOVERLAY_NOTES_WIDGET_H

// ==============================================================================
// GameOverlay Pro — NotesWidget.h
// Виджет заметок поверх экрана: отображение произвольного текста, планов на
// стрим, списка задач или напоминаний.
// ==============================================================================

#include "widgets/IWidget.h"
#include <string>

namespace GameOverlay::Widgets {

    class NotesWidget : public IWidget {
    public:
        NotesWidget();
        ~NotesWidget() override = default;

        void Init() override;
        void Update(float dt) override;
        void Render() override;
        void RenderProperties() override;

        void SaveConfig(nlohmann::json& config) const override;
        void LoadConfig(const nlohmann::json& config) override;

        const std::string& GetText() const { return text_; }
        void SetText(const std::string& text) { text_ = text; }

    private:
        std::string text_ = "Заметки на сессию:\n1. Проверить билд\n2. Протестировать PDH\n3. Запустить стрим";
        float fontSize_ = 16.0f;
    };

} // namespace GameOverlay::Widgets

#endif // GAMEOVERLAY_NOTES_WIDGET_H
