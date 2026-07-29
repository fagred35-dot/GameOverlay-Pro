// ==============================================================================
// GameOverlay Pro — Application.cpp
// Реализация главного цикла приложения и инициализации всех подсистем
// ==============================================================================

#include "core/Application.h"
#include "core/OverlayWindow.h"
#include "core/Renderer.h"
#include "core/ConfigManager.h"
#include "core/HotkeyManager.h"
#include "core/InputManager.h"
#include "core/ProfileManager.h"

#include "widgets/WidgetManager.h"
#include "widgets/CrosshairWidget.h"
#include "widgets/FPSWidget.h"
#include "widgets/SystemMonitorWidget.h"
#include "widgets/TimerWidget.h"
#include "widgets/StopwatchWidget.h"
#include "widgets/AlarmWidget.h"
#include "widgets/ClockWidget.h"
#include "widgets/KeyboardWidget.h"
#include "widgets/MacroWidget.h"
#include "widgets/NotesWidget.h"
#include "widgets/KillCounterWidget.h"
#include "widgets/CalculatorWidget.h"

#include "integrations/TwitchChat.h"
#include "integrations/YouTubeChat.h"
#include "integrations/StreamAlerts.h"
#include "integrations/DiscordRPC.h"
#include "integrations/OBSWebSocket.h"
#include "integrations/SpotifyWidget.h"

#include "editor/VisualEditor.h"
#include "editor/MonitorSelector.h"
#include "plugins/PluginManager.h"
#include "plugins/LuaEngine.h"
#include "effects/AnimationEngine.h"
#include "effects/BlurEffect.h"
#include "analytics/SessionLogger.h"
#include "utils/Logger.h"

namespace GameOverlay::Core {

    Application& Application::GetInstance() {
        static Application instance;
        return instance;
    }

    Application::~Application() {
        Shutdown();
    }

    void Application::RegisterAllWidgets() {
        auto& wm = Widgets::WidgetManager::GetInstance();
        wm.Clear();

        // Основные виджеты
        wm.RegisterWidget(std::make_shared<Widgets::CrosshairWidget>());
        wm.RegisterWidget(std::make_shared<Widgets::FPSWidget>());
        wm.RegisterWidget(std::make_shared<Widgets::SystemMonitorWidget>());
        wm.RegisterWidget(std::make_shared<Widgets::TimerWidget>());
        wm.RegisterWidget(std::make_shared<Widgets::StopwatchWidget>());
        wm.RegisterWidget(std::make_shared<Widgets::AlarmWidget>());
        wm.RegisterWidget(std::make_shared<Widgets::ClockWidget>());
        wm.RegisterWidget(std::make_shared<Widgets::KeyboardWidget>());
        wm.RegisterWidget(std::make_shared<Widgets::MacroWidget>());
        wm.RegisterWidget(std::make_shared<Widgets::NotesWidget>());
        wm.RegisterWidget(std::make_shared<Widgets::KillCounterWidget>());
        wm.RegisterWidget(std::make_shared<Widgets::CalculatorWidget>());

        // Виджеты-интеграции
        wm.RegisterWidget(std::make_shared<Integrations::TwitchChat>());
        wm.RegisterWidget(std::make_shared<Integrations::YouTubeChat>());
        wm.RegisterWidget(std::make_shared<Integrations::StreamAlerts>());
        wm.RegisterWidget(std::make_shared<Integrations::DiscordRPC>());
        wm.RegisterWidget(std::make_shared<Integrations::OBSWebSocket>());
        wm.RegisterWidget(std::make_shared<Integrations::SpotifyWidget>());

        Utils::Logger::GetInstance().Info("Зарегистрировано всех встроенных виджетов: " +
                                          std::to_string(wm.GetAllWidgets().size()));
    }

    void Application::RegisterGlobalHotkeys() {
        const auto& appConf = ConfigManager::GetInstance().GetAppConfig();
        auto& hm = HotkeyManager::GetInstance();

        // Ctrl+Shift+E -> Режим редактора
        hm.RegisterHotkey("toggle_editor", appConf.hotkeyEditor, []() {
            Editor::VisualEditor::GetInstance().ToggleEditor();
            bool isEd = Editor::VisualEditor::GetInstance().IsEditorActive();
            InputManager::GetInstance().SetInteractiveMode(isEd);
        });

        // Ctrl+Shift+T -> Переключение Click-Through в интерактивный режим
        hm.RegisterHotkey("toggle_click_through", appConf.hotkeyClickThrough, []() {
            InputManager::GetInstance().ToggleInteractiveMode();
        });

        // Ctrl+Shift+O -> Скрытие/показ всего оверлея
        hm.RegisterHotkey("toggle_overlay", appConf.hotkeyToggleOverlay, [this]() {
            ToggleOverlayVisible();
        });

        // Хоткеи счетчика киллов
        hm.RegisterHotkey("kill_add_kill", "Alt+K", []() {
            auto w = Widgets::WidgetManager::GetInstance().GetWidget("kill_counter");
            if (w && w->IsEnabled()) {
                auto kc = std::dynamic_pointer_cast<Widgets::KillCounterWidget>(w);
                if (kc) kc->AddKill();
            }
        });

        hm.RegisterHotkey("kill_add_death", "Alt+D", []() {
            auto w = Widgets::WidgetManager::GetInstance().GetWidget("kill_counter");
            if (w && w->IsEnabled()) {
                auto kc = std::dynamic_pointer_cast<Widgets::KillCounterWidget>(w);
                if (kc) kc->AddDeath();
            }
        });

        hm.RegisterHotkey("kill_reset", "Alt+R", []() {
            auto w = Widgets::WidgetManager::GetInstance().GetWidget("kill_counter");
            if (w && w->IsEnabled()) {
                auto kc = std::dynamic_pointer_cast<Widgets::KillCounterWidget>(w);
                if (kc) kc->Reset();
            }
        });
    }

    bool Application::Initialize(const std::string& configPath) {
        if (initialized_) {
            return true;
        }

        Utils::Logger::GetInstance().Initialize("gameoverlay.log", Utils::LogLevel::DEBUG);
        Utils::Logger::GetInstance().Info("=== Запуск GameOverlay Pro ===");

        // 1. Загрузка конфигурации JSON
        ConfigManager::GetInstance().LoadConfig(configPath);
        const auto& appConf = ConfigManager::GetInstance().GetAppConfig();

        // 2. Сканирование мониторов системы
        Editor::MonitorSelector::GetInstance().RefreshMonitors();

        // 3. Создание прозрачного WinAPI окна
        if (!OverlayWindow::GetInstance().Create("GameOverlay Pro (Always-On-Top)", 1920, 1080)) {
            return false;
        }
        OverlayWindow::GetInstance().SetHideFromCapture(appConf.hideFromCapture);

        HWND hwnd = OverlayWindow::GetInstance().GetHWND();
        InputManager::GetInstance().Initialize(hwnd);
        HotkeyManager::GetInstance().Initialize(hwnd);

        // 4. Инициализация DX11 + Dear ImGui
        if (!Renderer::GetInstance().Initialize(hwnd, 1920, 1080)) {
            return false;
        }

        // 5. Регистрация виджетов, хоткеев и профилей
        RegisterAllWidgets();
        RegisterGlobalHotkeys();

        // Применяем профиль по умолчанию
        ProfileManager::GetInstance().SwitchProfile(appConf.defaultProfile);

        // 6. Инициализация визуального редактора и плагинов
        Editor::VisualEditor::GetInstance().Init();
        Plugins::PluginManager::GetInstance().ScanAndLoadPlugins("plugins");

        running_ = true;
        initialized_ = true;
        Utils::Logger::GetInstance().Info("Инициализация GameOverlay Pro успешно завершена!");
        return true;
    }

    void Application::SetOverlayVisible(bool visible) {
        overlayVisible_ = visible;
        Utils::Logger::GetInstance().Info(std::string("Оверлей: ") + (visible ? "ОТОБРАЖАЕТСЯ" : "СКРЫТ"));
        Widgets::WidgetManager::GetInstance().SetDirty(true);
    }

    void Application::ToggleOverlayVisible() {
        SetOverlayVisible(!overlayVisible_);
    }

    void Application::CheckAutoHideLogic() {
        // Автоматическое скрытие: проверка смены кадров или имени активного окна (например, в меню загрузки)
        // В продакшен-режиме здесь анализируется заголовок переднего окна (GetForegroundWindow)
    }

    void Application::Run() {
        if (!initialized_) {
            return;
        }

        const auto& appConf = ConfigManager::GetInstance().GetAppConfig();

        while (running_) {
            if (!OverlayWindow::GetInstance().ProcessMessages()) {
                break;
            }

            CheckAutoHideLogic();

            float dt = Renderer::GetInstance().GetLastFrameTimeSeconds();
            Effects::AnimationEngine::GetInstance().Update(dt);

            if (overlayVisible_) {
                Widgets::WidgetManager::GetInstance().UpdateAll(dt);
                Plugins::LuaEngine::GetInstance().UpdateAll(dt);
                Editor::VisualEditor::GetInstance().Update(dt);

                // Оптимизация: рендер только при Dirty flag или если активен редактор
                bool isDirty = Widgets::WidgetManager::GetInstance().IsDirty();
                bool isEditor = Editor::VisualEditor::GetInstance().IsEditorActive();

                if (isDirty || isEditor) {
                    Renderer::GetInstance().BeginFrame();
                    Widgets::WidgetManager::GetInstance().RenderAll(isEditor);
                    Plugins::LuaEngine::GetInstance().RenderAll();

                    if (isEditor) {
                        Editor::VisualEditor::GetInstance().Render();
                    }

                    Renderer::GetInstance().EndFrame(appConf.fpsLimit);
                    Widgets::WidgetManager::GetInstance().SetDirty(false);
                }
            }
        }
    }

    void Application::Shutdown() {
        if (!initialized_) {
            return;
        }

        Utils::Logger::GetInstance().Info("Начато завершение работы GameOverlay Pro...");

        // Сохранение изменений в конфиг перед выходом
        ProfileManager::GetInstance().SaveWidgetsToCurrentProfile();
        ConfigManager::GetInstance().SaveConfig();

        Analytics::SessionLogger::GetInstance().EndSession();

        Plugins::PluginManager::GetInstance().UnloadAllPlugins();
        Plugins::LuaEngine::GetInstance().Shutdown();

        HotkeyManager::GetInstance().Shutdown();
        Renderer::GetInstance().Shutdown();
        OverlayWindow::GetInstance().Destroy();

        running_ = false;
        initialized_ = false;
        Utils::Logger::GetInstance().Info("GameOverlay Pro успешно завершил работу.");
        Utils::Logger::GetInstance().Shutdown();
    }

} // namespace GameOverlay::Core
