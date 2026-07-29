# ==============================================================================
# GameOverlay Pro - Makefile (Для автономной сборки и тестирования на Linux)
# На Windows используется CMake + vcpkg (CMakeLists.txt).
# ==============================================================================

CXX ?= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -I. -Isrc -Ithird_party -DGAMEOVERLAY_MOCK_WINAPI=1 -g

# Все исходные файлы для тестирования (без main.cpp)
CORE_SRCS = \
	src/core/Application.cpp \
	src/core/OverlayWindow.cpp \
	src/core/Renderer.cpp \
	src/core/ConfigManager.cpp \
	src/core/HotkeyManager.cpp \
	src/core/InputManager.cpp \
	src/core/ProfileManager.cpp

WIDGET_SRCS = \
	src/widgets/WidgetManager.cpp \
	src/widgets/CrosshairWidget.cpp \
	src/widgets/TimerWidget.cpp \
	src/widgets/StopwatchWidget.cpp \
	src/widgets/AlarmWidget.cpp \
	src/widgets/ClockWidget.cpp \
	src/widgets/FPSWidget.cpp \
	src/widgets/SystemMonitorWidget.cpp \
	src/widgets/KeyboardWidget.cpp \
	src/widgets/MacroWidget.cpp \
	src/widgets/NotesWidget.cpp \
	src/widgets/KillCounterWidget.cpp \
	src/widgets/CalculatorWidget.cpp

INTEGRATION_SRCS = \
	src/integrations/TwitchChat.cpp \
	src/integrations/YouTubeChat.cpp \
	src/integrations/StreamAlerts.cpp \
	src/integrations/DiscordRPC.cpp \
	src/integrations/OBSWebSocket.cpp \
	src/integrations/SpotifyWidget.cpp

EDITOR_SRCS = \
	src/editor/VisualEditor.cpp \
	src/editor/PropertyPanel.cpp \
	src/editor/ThemeManager.cpp \
	src/editor/MonitorSelector.cpp

PLUGIN_SRCS = \
	src/plugins/LuaEngine.cpp \
	src/plugins/PluginAPI.cpp \
	src/plugins/PluginManager.cpp

EFFECT_SRCS = \
	src/effects/AnimationEngine.cpp \
	src/effects/BlurEffect.cpp \
	src/effects/ShadowRenderer.cpp

ANALYTIC_SRCS = \
	src/analytics/SessionLogger.cpp \
	src/analytics/CSVExporter.cpp \
	src/analytics/SessionReport.cpp

UTIL_SRCS = \
	src/utils/Logger.cpp \
	src/utils/StringUtils.cpp \
	src/utils/MathUtils.cpp

TEST_SRCS = \
	tests/test_main.cpp \
	tests/test_config.cpp \
	tests/test_widgets.cpp \
	tests/test_analytics.cpp \
	tests/test_plugins.cpp

ALL_SRCS = $(CORE_SRCS) $(WIDGET_SRCS) $(INTEGRATION_SRCS) $(EDITOR_SRCS) $(PLUGIN_SRCS) $(EFFECT_SRCS) $(ANALYTIC_SRCS) $(UTIL_SRCS)
ALL_TEST_SRCS = $(ALL_SRCS) $(TEST_SRCS)
ALL_MAIN_SRCS = $(ALL_SRCS) src/main.cpp

TEST_BIN = build/GameOverlayPro_Tests
MAIN_BIN = build/GameOverlayPro

.PHONY: all test clean app

all: test app

$(TEST_BIN): $(ALL_TEST_SRCS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(ALL_TEST_SRCS) -o $(TEST_BIN)

$(MAIN_BIN): $(ALL_MAIN_SRCS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(ALL_MAIN_SRCS) -o $(MAIN_BIN)

app: $(MAIN_BIN)

test: $(TEST_BIN)
	@echo "==============================================================="
	@echo " Запуск GameOverlayPro_Tests..."
	@echo "==============================================================="
	@./$(TEST_BIN)

clean:
	rm -rf build *.log *.csv test_metrics.csv test_events.csv gameoverlay.log gameoverlay_test.log
