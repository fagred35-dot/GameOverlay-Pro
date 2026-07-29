// ==============================================================================
// GameOverlay Pro — test_widgets.cpp
// Модульные тесты виджетов: реестр, сортировка по Z, расчеты FPS и перцентилей
// ==============================================================================

#include "widgets/WidgetManager.h"
#include "widgets/CrosshairWidget.h"
#include "widgets/FPSWidget.h"
#include "widgets/TimerWidget.h"
#include "widgets/StopwatchWidget.h"
#include "widgets/KillCounterWidget.h"
#include "widgets/CalculatorWidget.h"
#include <iostream>
#include <cassert>
#include <memory>
#include <cmath>

bool run_widgets_tests() {
    std::cout << "[Test] Запуск тестов виджетов (Widgets & Statistics)..." << std::endl;

    auto& wm = GameOverlay::Widgets::WidgetManager::GetInstance();
    wm.Clear();

    auto crosshair = std::make_shared<GameOverlay::Widgets::CrosshairWidget>();
    crosshair->SetZIndex(5);
    wm.RegisterWidget(crosshair);

    auto fpsCounter = std::make_shared<GameOverlay::Widgets::FPSWidget>();
    fpsCounter->SetZIndex(1);
    wm.RegisterWidget(fpsCounter);

    assert(wm.GetAllWidgets().size() == 2 && "В реестре должно быть 2 виджета");
    assert(wm.GetAllWidgets()[0]->GetId() == "fps_counter" && "Z-сортировка: fps_counter (Z=1) должен быть первым");
    assert(wm.GetAllWidgets()[1]->GetId() == "crosshair" && "Z-сортировка: crosshair (Z=5) должен быть вторым");

    // Тест расчета статистики и перцентилей в FPSWidget
    fpsCounter->Init();
    for (int i = 0; i < 100; ++i) {
        // кадровое время 16.67 мс ~ 60 FPS
        fpsCounter->PushFrameTime(0.01667f);
    }
    // Симулируем несколько тяжелых просадок кадра (100 мс -> 10 FPS)
    fpsCounter->PushFrameTime(0.1f);
    fpsCounter->PushFrameTime(0.1f);

    assert(fpsCounter->GetMaxFps() >= 59.0f && "Max FPS должен быть около 60");
    assert(fpsCounter->GetMinFps() <= 11.0f && "Min FPS при просадке должен упасть до ~10");
    assert(fpsCounter->GetFps1Low() < fpsCounter->GetAvgFps() && "1% Low FPS должен быть ниже среднего FPS");

    // Тест счетчика киллов и K/D
    auto kc = std::make_shared<GameOverlay::Widgets::KillCounterWidget>();
    kc->Init();
    kc->AddKill();
    kc->AddKill();
    kc->AddKill();
    kc->AddDeath();
    assert(kc->GetKills() == 3);
    assert(kc->GetDeaths() == 1);
    assert(std::fabs(kc->GetKdRatio() - 3.0f) < 0.001f && "K/D ratio должен быть 3.0");

    // Тест мини-калькулятора
    auto calc = std::make_shared<GameOverlay::Widgets::CalculatorWidget>();
    calc->Init();
    calc->InputChar('1');
    calc->InputChar('2');
    calc->InputChar('+');
    calc->InputChar('8');
    calc->Evaluate();
    assert(calc->GetDisplay() == "20" && "12 + 8 должно равняться 20");

    std::cout << "[Test] -> Тесты виджетов прошли УСПЕШНО!" << std::endl;
    return true;
}
