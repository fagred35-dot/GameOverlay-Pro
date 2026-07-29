#ifndef GAMEOVERLAY_HOTKEY_MANAGER_H
#define GAMEOVERLAY_HOTKEY_MANAGER_H

// ==============================================================================
// GameOverlay Pro — HotkeyManager.h
// Менеджер глобальных горячих клавиш (через WinAPI RegisterHotKey).
// Регистрирует комбинации (Ctrl+Shift+E для редактора, Ctrl+Shift+T для
// переключения click-through, Alt+K/Alt+D/Alt+R для счетчика киллов) и
// направляет события в соответствующие модули.
// ==============================================================================

#include "core/PlatformHeaders.h"
#include <string>
#include <map>
#include <functional>

namespace GameOverlay::Core {

    struct HotkeyBinding {
        int id = 0;
        std::string hotkeyStr;
        UINT modifiers = 0;
        UINT vkCode = 0;
        std::function<void()> callback;
    };

    class HotkeyManager {
    public:
        static HotkeyManager& GetInstance();

        void Initialize(HWND hwnd);
        void Shutdown();

        bool RegisterHotkey(const std::string& name, const std::string& hotkeyStr, std::function<void()> callback);
        void UnregisterHotkey(const std::string& name);

        // Обработка сообщения WM_HOTKEY от цикла сообщений WinAPI
        bool HandleHotkeyMessage(WPARAM wParam, LPARAM lParam);

        static bool ParseHotkeyString(const std::string& str, UINT& outMods, UINT& outVk);

    private:
        HotkeyManager() = default;
        ~HotkeyManager() = default;

        HWND hwnd_ = nullptr;
        std::map<std::string, HotkeyBinding> bindings_;
        std::map<int, std::string> idToName_;
        int nextId_ = 1000;
        bool initialized_ = false;
    };

} // namespace GameOverlay::Core

#endif // GAMEOVERLAY_HOTKEY_MANAGER_H
