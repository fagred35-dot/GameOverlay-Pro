# ==============================================================================
# GameOverlay Pro - CMakeLists.txt
# Конфигурация сборки для C++17/20 оверлея под Windows (с поддержкой кроссплатформенных тестов)
# ==============================================================================

cmake_minimum_required(VERSION 3.16)
project(GameOverlayPro
    VERSION 1.0.0
    DESCRIPTION "Модульный геймерский оверлей Always-On-Top без инжектов и хуков"
    LANGUAGES CXX
)

# Используем C++17 (совместимо с C++20 компиляторами)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Опции сборки
option(GAMEOVERLAY_BUILD_TESTS "Сборка автоматических модульных тестов" ON)
option(GAMEOVERLAY_MOCK_WINAPI "Использовать кроссплатформенные заглушки для тестирования без WinAPI/DX11" OFF)

if(NOT WIN32)
    message(STATUS "Сборка на POSIX-системе: активируем режим GAMEOVERLAY_MOCK_WINAPI для тестов")
    set(GAMEOVERLAY_MOCK_WINAPI ON)
endif()

# Подключение заголовочных файлов
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)

# Список всех исходных файлов приложения
set(GAMEOVERLAY_SOURCES
    # Главная точка входа
    src/main.cpp

    # Ядро (core)
    src/core/Application.cpp
    src/core/OverlayWindow.cpp
    src/core/Renderer.cpp
    src/core/ConfigManager.cpp
    src/core/HotkeyManager.cpp
    src/core/InputManager.cpp
    src/core/ProfileManager.cpp

    # Виджеты (widgets)
    src/widgets/WidgetManager.cpp
    src/widgets/CrosshairWidget.cpp
    src/widgets/TimerWidget.cpp
    src/widgets/StopwatchWidget.cpp
    src/widgets/AlarmWidget.cpp
    src/widgets/ClockWidget.cpp
    src/widgets/FPSWidget.cpp
    src/widgets/SystemMonitorWidget.cpp
    src/widgets/KeyboardWidget.cpp
    src/widgets/MacroWidget.cpp
    src/widgets/NotesWidget.cpp
    src/widgets/KillCounterWidget.cpp
    src/widgets/CalculatorWidget.cpp

    # Интеграции (integrations)
    src/integrations/TwitchChat.cpp
    src/integrations/YouTubeChat.cpp
    src/integrations/StreamAlerts.cpp
    src/integrations/DiscordRPC.cpp
    src/integrations/OBSWebSocket.cpp
    src/integrations/SpotifyWidget.cpp

    # Визуальный редактор и менеджер тем (editor)
    src/editor/VisualEditor.cpp
    src/editor/PropertyPanel.cpp
    src/editor/ThemeManager.cpp
    src/editor/MonitorSelector.cpp

    # Плагины (plugins)
    src/plugins/LuaEngine.cpp
    src/plugins/PluginAPI.cpp
    src/plugins/PluginManager.cpp

    # Визуальные эффекты (effects)
    src/effects/AnimationEngine.cpp
    src/effects/BlurEffect.cpp
    src/effects/ShadowRenderer.cpp

    # Аналитика и отчеты (analytics)
    src/analytics/SessionLogger.cpp
    src/analytics/CSVExporter.cpp
    src/analytics/SessionReport.cpp

    # Утилиты (utils)
    src/utils/Logger.cpp
    src/utils/StringUtils.cpp
    src/utils/MathUtils.cpp
)

# Главный исполняемый файл приложения
add_executable(GameOverlayPro ${GAMEOVERLAY_SOURCES})

# Определение препроцессора
if(GAMEOVERLAY_MOCK_WINAPI)
    target_compile_definitions(GameOverlayPro PRIVATE GAMEOVERLAY_MOCK_WINAPI=1)
else()
    target_compile_definitions(GameOverlayPro PRIVATE GAMEOVERLAY_WIN32=1)
    # При сборке под Windows подключаем системные библиотеки DirectX 11, WinAPI и PDH
    if(WIN32)
        target_link_libraries(GameOverlayPro PRIVATE
            d3d11
            dxgi
            d3dcompiler
            dwmapi
            pdh
            user32
            gdi32
            shell32
            winmm
            ws2_32
        )
    endif()
endif()

# Поиск пакетов vcpkg (если установлены и доступны)
find_package(nlohmann_json QUIET)
if(nlohmann_json_FOUND)
    target_link_libraries(GameOverlayPro PRIVATE nlohmann_json::nlohmann_json)
endif()

find_package(imgui QUIET)
if(imgui_FOUND)
    target_link_libraries(GameOverlayPro PRIVATE imgui::imgui)
endif()

# Настройка тестов
if(GAMEOVERLAY_BUILD_TESTS)
    enable_testing()
    
    set(TEST_SOURCES
        tests/test_main.cpp
        tests/test_config.cpp
        tests/test_widgets.cpp
        tests/test_analytics.cpp
        tests/test_plugins.cpp

        # Линкуем с исходниками модулей (без src/main.cpp)
        src/core/ConfigManager.cpp
        src/core/ProfileManager.cpp
        src/core/HotkeyManager.cpp
        src/core/InputManager.cpp
        src/core/OverlayWindow.cpp
        src/core/Renderer.cpp
        src/core/Application.cpp

        src/widgets/WidgetManager.cpp
        src/widgets/CrosshairWidget.cpp
        src/widgets/TimerWidget.cpp
        src/widgets/StopwatchWidget.cpp
        src/widgets/AlarmWidget.cpp
        src/widgets/ClockWidget.cpp
        src/widgets/FPSWidget.cpp
        src/widgets/SystemMonitorWidget.cpp
        src/widgets/KeyboardWidget.cpp
        src/widgets/MacroWidget.cpp
        src/widgets/NotesWidget.cpp
        src/widgets/KillCounterWidget.cpp
        src/widgets/CalculatorWidget.cpp

        src/integrations/TwitchChat.cpp
        src/integrations/YouTubeChat.cpp
        src/integrations/StreamAlerts.cpp
        src/integrations/DiscordRPC.cpp
        src/integrations/OBSWebSocket.cpp
        src/integrations/SpotifyWidget.cpp

        src/editor/VisualEditor.cpp
        src/editor/PropertyPanel.cpp
        src/editor/ThemeManager.cpp
        src/editor/MonitorSelector.cpp

        src/plugins/LuaEngine.cpp
        src/plugins/PluginAPI.cpp
        src/plugins/PluginManager.cpp

        src/effects/AnimationEngine.cpp
        src/effects/BlurEffect.cpp
        src/effects/ShadowRenderer.cpp

        src/analytics/SessionLogger.cpp
        src/analytics/CSVExporter.cpp
        src/analytics/SessionReport.cpp

        src/utils/Logger.cpp
        src/utils/StringUtils.cpp
        src/utils/MathUtils.cpp
    )

    add_executable(GameOverlayPro_Tests ${TEST_SOURCES})
    if(GAMEOVERLAY_MOCK_WINAPI)
        target_compile_definitions(GameOverlayPro_Tests PRIVATE GAMEOVERLAY_MOCK_WINAPI=1)
    else()
        target_compile_definitions(GameOverlayPro_Tests PRIVATE GAMEOVERLAY_WIN32=1)
        if(WIN32)
            target_link_libraries(GameOverlayPro_Tests PRIVATE
                d3d11 dxgi d3dcompiler dwmapi pdh user32 gdi32 shell32 winmm ws2_32
            )
        endif()
    endif()
    
    add_test(NAME AllTests COMMAND GameOverlayPro_Tests)
endif()
