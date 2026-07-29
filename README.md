# GameOverlay Pro

**GameOverlay Pro** — модульный профессиональный геймерский оверлей на **C++17/20**, работающий как отдельное прозрачное окно Always-On-Top поверх любых игр (включая полноэкранные режимы).

---

## 🔐 Безопасность и античиты (EAC, BattlEye, Vanguard)
Оверлей спроектирован с соблюдением требований безопасности соревновательных онлайн-игр:
- **Нет инжектов (Zero DLL Injection):** Приложение не внедряет DLL в адресное пространство игрового процесса.
- **Нет хуков графики (Zero Hooking):** Никаких перехватов DirectX/OpenGL/Vulkan API игрового процесса.
- **Нет чтения памяти (No Memory Reading):** Приложение не читает и не модифицирует оперативную память игры.
- **Собственный Swap Chain:** Отрисовка происходит в собственном прозрачном окне WinAPI (`WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST`) через аппаратный DirectX 11.

---

## 🚀 Ключевые возможности

- **Высокая производительность:**
  - Потребление CPU `< 1%`, оперативной памяти `< 50 МБ`.
  - Рендеринг по флагу изменений (**Dirty Flag**), регулируемый лимит кадров оверлея (30/60 FPS).
- **Визуальный интерактивный редактор (`Ctrl+Shift+E`):**
  - Drag & Drop перемещение и изменение размера виджетов.
  - Привязка к сетке (**Snap-to-Grid**) и краям экрана (**Snap-to-Edge**).
  - 4 выдвижные панели (Top, Bottom, Left, Right) со скругленными рамками ImGui.
  - Панель свойств выбранного виджета (Property Panel).
- **Click-Through режим (`Ctrl+Shift+T`):**
  - Мгновенное переключение между сквозным для кликов мыши режимом (`WS_EX_TRANSPARENT`) и интерактивным управлением.
- **Модульная система виджетов (`IWidget`):**
  - **CrosshairWidget:** Прицелы (Точка, Крест, Круг, пользовательский PNG с альфа-каналом, настройка размера, зазора и контура).
  - **FPSWidget:** Счетчик FPS, средний, мин/макс, 1% Low, 0.1% Low, время кадра (Frametime) и график кадровой частоты.
  - **SystemMonitorWidget:** Мониторинг CPU (через PDH), GPU, VRAM, RAM (`GlobalMemoryStatusEx`) и сети (пинг, скорость).
  - **TimerWidget & StopwatchWidget:** Таймеры обратного отсчета со звуковыми оповещениями (`miniaudio`) и секундомер с кругами (Laps).
  - **AlarmWidget & ClockWidget:** Будильник и часы с датой и часовыми поясами.
  - **KeyboardWidget:** Экранная клавиатура (W, A, S, D, Space, мышь LMB/RMB) для стримов.
  - **MacroWidget:** Быстрые макросы с задержками и привязками.
  - **NotesWidget & CalculatorWidget:** Экранные заметки и мини-калькулятор.
  - **KillCounterWidget:** Счетчик киллов/смертей и расчет K/D Ratio по горячим клавишам (`Alt+K`, `Alt+D`, `Alt+R`).
- **Стриминг и интеграции:**
  - **Защита от захвата OBS (`SetWindowDisplayAffinity` / `WDA_EXCLUDEFROMCAPTURE`):** Опция скрытия оверлея на стриме.
  - **TwitchChat & YouTubeChat:** Подключение через WebSocket и REST API, отображение сообщений, бейджей и суперчатов.
  - **StreamAlerts:** Очередь анимированных алертов для донатов, подписок и рейдов со звуковым сопровождением.
  - **DiscordRPC & SpotifyWidget:** Голосовой чат Discord поверх экрана и виджет «Now Playing».
  - **OBSWebSocket:** Управление записью и сменой сцен OBS прямо из игры.
- **Конфигурация и профили:**
  - Полное хранение конфигурации, координат и свойств в формате **JSON** (`nlohmann/json`).
  - Мгновенное переключение профилей (`FPS_Gaming`, `Streaming`, `Desktop`).
  - Менеджер тем и скинов (`dark.json`, `neon.json`, `minimal.json`).
- **Анимации и эффекты:**
  - Движок анимаций с easing-функциями (Fade In/Out, Slide, Scale, Bounce, Пульсация).
  - Размытие фона **DWM Acrylic / Mica**.
  - Отрисовка теней и свечения под виджетами (**ShadowRenderer**).
- **Аналитика сессии (`SessionLogger`):**
  - Логирование FPS, просадок (1% / 0.1% Low) и событий (киллы, смерти, алерты).
  - Генерация итогового отчета игровой сессии (**SessionReport**) и экспорт в **CSV** (**CSVExporter**).
- **Lua-плагины (`Sol2` / `Lua 5.4`):**
  - Подключение пользовательских виджетов из директории `/plugins` с доступом к `OverlayAPI`.

---

## 📂 Архитектура проекта

```text
/GameOverlayPro
├── CMakeLists.txt              # Сборка проекта CMake (Windows / Linux тесты)
├── vcpkg.json                  # Зависимости vcpkg (imgui, nlohmann-json, sol2, curl, ...)
├── Makefile                    # Сборка и запуск тестов на Linux
├── config/
│   ├── default_config.json     # Конфигурация по умолчанию и настройки профилей
│   └── themes/                 # Цветовые темы (dark.json, neon.json, minimal.json)
├── plugins/                    # Lua-плагины (example_compass.lua, now_playing.lua)
├── assets/                     # Графика прицелов, шрифты, звуковые файлы алертов
├── src/
│   ├── main.cpp                # Точка входа приложения
│   ├── core/                   # Ядро: Application, OverlayWindow, Renderer, HotkeyManager, InputManager, ConfigManager, ProfileManager, PlatformHeaders
│   ├── widgets/                # Виджеты: IWidget, WidgetManager, CrosshairWidget, FPSWidget, SystemMonitorWidget, TimerWidget, ...
│   ├── integrations/           # Интеграции: TwitchChat, YouTubeChat, StreamAlerts, DiscordRPC, OBSWebSocket, SpotifyWidget
│   ├── editor/                 # Редактор: VisualEditor, PropertyPanel, ThemeManager, MonitorSelector
│   ├── plugins/                # Движок плагинов: LuaEngine, PluginAPI, PluginManager
│   ├── effects/                # Эффекты: AnimationEngine, BlurEffect, ShadowRenderer
│   ├── analytics/              # Аналитика: SessionLogger, CSVExporter, SessionReport
│   └── utils/                  # Утилиты: Logger, StringUtils, MathUtils
└── tests/                      # Модульные тесты (test_config, test_widgets, test_analytics, test_plugins)
```

---

## ⌨️ Горячие клавиши по умолчанию

| Комбинация | Функция |
| :--- | :--- |
| `Ctrl+Shift+E` | Включение/отключение интерактивного режима визуального редактора |
| `Ctrl+Shift+T` | Переключение режима прозрачности для кликов мыши (Click-Through) |
| `Ctrl+Shift+O` | Скрыть / показать весь оверлей |
| `Alt+K` | Добавить килл в счетчик K/D |
| `Alt+D` | Добавить смерть в счетчик K/D |
| `Alt+R` | Сбросить счетчик K/D |

---

## 🛠 Сборка проекта

### 1. Windows (CMake + vcpkg + Visual Studio / MSVC)
```bash
# Конфигурация проекта с использованием vcpkg
cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=[путь_к_vcpkg]/scripts/buildsystems/vcpkg.cmake

# Сборка Release-версии
cmake --build build --config Release
```

### 2. Сборка и запуск тестов на Linux / POSIX (через Makefile)
В проект встроены совместимые платформенные заголовки для автономного тестирования логики, виджетов, конфигурации и аналитики без необходимости в WinAPI/DirectX:
```bash
# Сборка и запуск всех автоматических модульных тестов
make test

# Сборка исполняемого файла
make app
```
