// ==============================================================================
// GameOverlay Pro — CalculatorWidget.cpp
// Реализация логики мини-калькулятора для игровых расчётов
// ==============================================================================

#include "widgets/CalculatorWidget.h"
#include "utils/Logger.h"
#include <cstdlib>
#include <cstdio>

namespace GameOverlay::Widgets {

    CalculatorWidget::CalculatorWidget()
        : IWidget("calculator", "Мини-калькулятор (Calculator)") {
        posX_ = 1500.0f;
        posY_ = 400.0f;
        width_ = 180.0f;
        height_ = 75.0f;
        color_[0] = 0.85f; color_[1] = 0.85f; color_[2] = 0.85f; color_[3] = 0.95f;
    }

    void CalculatorWidget::Init() {
        Clear();
        Utils::Logger::GetInstance().Info("Инициализирован CalculatorWidget");
    }

    void CalculatorWidget::Update(float dt) {
        // Управляется пользовательским вводом в интерактивном режиме
    }

    void CalculatorWidget::Clear() {
        display_ = "0";
        operand1_ = 0.0;
        operation_ = ' ';
        newEntry_ = true;
    }

    void CalculatorWidget::InputChar(char c) {
        if (c >= '0' && c <= '9') {
            if (newEntry_ || display_ == "0") {
                display_ = std::string(1, c);
                newEntry_ = false;
            } else {
                display_ += c;
            }
        } else if (c == '.') {
            if (display_.find('.') == std::string::npos) {
                display_ += '.';
                newEntry_ = false;
            }
        } else if (c == '+' || c == '-' || c == '*' || c == '/') {
            operand1_ = std::atof(display_.c_str());
            operation_ = c;
            newEntry_ = true;
        } else if (c == '=' || c == '\n') {
            Evaluate();
        }
    }

    void CalculatorWidget::Evaluate() {
        if (operation_ == ' ') return;
        double operand2 = std::atof(display_.c_str());
        double res = 0.0;
        switch (operation_) {
            case '+': res = operand1_ + operand2; break;
            case '-': res = operand1_ - operand2; break;
            case '*': res = operand1_ * operand2; break;
            case '/': res = (operand2 != 0.0) ? (operand1_ / operand2) : 0.0; break;
        }

        char buf[64];
        snprintf(buf, sizeof(buf), "%.4f", res);
        display_ = buf;
        // Убираем лишние нули в дробной части
        while (display_.size() > 1 && display_.back() == '0') {
            display_.pop_back();
        }
        if (!display_.empty() && display_.back() == '.') {
            display_.pop_back();
        }

        operand1_ = res;
        operation_ = ' ';
        newEntry_ = true;
    }

    void CalculatorWidget::Render() {
        if (!enabled_) return;

        ImDrawList* drawList = ImGui::GetWindowDrawList();
        if (!drawList) return;

        ImVec2 pos(posX_, posY_);
        ImU32 textCol = ImGui::GetColorU32(ImVec4(color_[0], color_[1], color_[2], color_[3] * alpha_));
        ImU32 bgCol = ImGui::GetColorU32(ImVec4(0.08f, 0.08f, 0.10f, 0.75f * alpha_));

        drawList->AddRectFilled(pos, ImVec2(pos.x + width_, pos.y + height_), bgCol, 4.0f);
        drawList->AddRect(pos, ImVec2(pos.x + width_, pos.y + height_), textCol, 4.0f, 0, 1.0f);

        drawList->AddText(ImVec2(pos.x + 10.0f, pos.y + 10.0f), textCol, "КАЛЬКУЛЯТОР:");
        drawList->AddText(ImVec2(pos.x + 15.0f, pos.y + 35.0f), textCol, display_.c_str());
    }

    void CalculatorWidget::RenderProperties() {
        ImGui::Text("Настройки калькулятора");
        ImGui::Separator();
        if (ImGui::Button("C (Сброс)")) Clear();
        ImGui::ColorEdit4("Цвет цифр", color_);
    }

    void CalculatorWidget::SaveConfig(nlohmann::json& config) const {
        config["enabled"] = enabled_;
        config["x"] = posX_;
        config["y"] = posY_;
        config["color"] = { color_[0], color_[1], color_[2], color_[3] };
        config["monitor_id"] = monitorId_;
    }

    void CalculatorWidget::LoadConfig(const nlohmann::json& config) {
        enabled_ = config.value("enabled", false);
        posX_ = config.value("x", 1500.0f);
        posY_ = config.value("y", 400.0f);
        monitorId_ = config.value("monitor_id", 0);

        if (config.contains("color") && config["color"].is_array() && config["color"].size() >= 4) {
            color_[0] = config["color"][0].get<float>();
            color_[1] = config["color"][1].get<float>();
            color_[2] = config["color"][2].get<float>();
            color_[3] = config["color"][3].get<float>();
        }
    }

} // namespace GameOverlay::Widgets
