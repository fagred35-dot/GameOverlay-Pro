@echo off
chcp 65001 > nul
echo ==============================================================================
echo       Сборка GameOverlay Pro под Windows (DirectX 11 + Dear ImGui)
echo ==============================================================================

if not exist "build" mkdir build

echo [1/3] Конфигурация проекта CMake...
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
if %ERRORLEVEL% neq 0 (
    echo [ОШИБКА] Ошибка конфигурации CMake!
    pause
    exit /b 1
)

echo [2/3] Компиляция C++17/20 исполняемого файла GameOverlayPro.exe...
cmake --build build --config Release --parallel
if %ERRORLEVEL% neq 0 (
    echo [ОШИБКА] Ошибка сборки проекта!
    pause
    exit /b 1
)

echo [3/3] Подготовка релизного каталога GameOverlayPro_Release...
if not exist "GameOverlayPro_Release" mkdir GameOverlayPro_Release
copy /Y build\Release\GameOverlayPro.exe GameOverlayPro_Release\ 2>nul || copy /Y build\GameOverlayPro.exe GameOverlayPro_Release\
xcopy /Y /E /I config GameOverlayPro_Release\config
xcopy /Y /E /I plugins GameOverlayPro_Release\plugins
xcopy /Y /E /I assets GameOverlayPro_Release\assets
copy /Y README.md GameOverlayPro_Release\

echo.
echo ==============================================================================
echo   [УСПЕХ] Сборка GameOverlayPro.exe завершена!
echo   Файлы находятся в папке: GameOverlayPro_Release
echo ==============================================================================
pause
