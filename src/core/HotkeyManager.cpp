// ==============================================================================
// GameOverlay Pro — HotkeyManager.cpp
// Реализация регистрации и обработки глобальных горячих клавиш
// ==============================================================================

#include "core/HotkeyManager.h"
#include "utils/Logger.h"
#include "utils/StringUtils.h"
#include <algorithm>

namespace GameOverlay::Core {

    HotkeyManager& HotkeyManager::GetInstance() {
        static HotkeyManager instance;
        return instance;
    }

    void HotkeyManager::Initialize(HWND hwnd) {
        hwnd_ = hwnd;
        initialized_ = true;
        Utils::Logger::GetInstance().Info("HotkeyManager инициализирован");
    }

    void HotkeyManager::Shutdown() {
        if (!initialized_) return;

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        for (const auto& [name, bind] : bindings_) {
            if (hwnd_) {
                UnregisterHotKey(hwnd_, bind.id);
            }
        }
#endif
        bindings_.clear();
        idToName_.clear();
        initialized_ = false;
        Utils::Logger::GetInstance().Info("HotkeyManager завершил работу");
    }

    bool HotkeyManager::ParseHotkeyString(const std::string& str, UINT& outMods, UINT& outVk) {
        outMods = 0;
        outVk = 0;

        auto tokens = Utils::StringUtils::Split(str, '+');
        if (tokens.empty()) return false;

        for (size_t i = 0; i < tokens.size() - 1; ++i) {
            std::string mod = Utils::StringUtils::ToUpper(Utils::StringUtils::Trim(tokens[i]));
            if (mod == "CTRL" || mod == "CONTROL") outMods |= MOD_CONTROL;
            else if (mod == "ALT") outMods |= MOD_ALT;
            else if (mod == "SHIFT") outMods |= MOD_SHIFT;
            else if (mod == "WIN") outMods |= MOD_WIN;
        }

        std::string key = Utils::StringUtils::ToUpper(Utils::StringUtils::Trim(tokens.back()));
        if (key.size() == 1 && key[0] >= 'A' && key[0] <= 'Z') {
            outVk = static_cast<UINT>(key[0]);
        } else if (key.size() == 1 && key[0] >= '0' && key[0] <= '9') {
            outVk = static_cast<UINT>(key[0]);
        } else if (key == "F1") outVk = 0x70;
        else if (key == "F2") outVk = 0x71;
        else if (key == "F3") outVk = 0x72;
        else if (key == "F4") outVk = 0x73;
        else if (key == "F5") outVk = 0x74;
        else if (key == "F6") outVk = 0x75;
        else if (key == "F7") outVk = 0x76;
        else if (key == "F8") outVk = 0x77;
        else if (key == "F9") outVk = 0x78;
        else if (key == "F10") outVk = 0x79;
        else if (key == "F11") outVk = 0x7A;
        else if (key == "F12") outVk = 0x7B;
        else {
            outVk = 0x41; // 'A' fallback
        }

        return true;
    }

    bool HotkeyManager::RegisterHotkey(const std::string& name, const std::string& hotkeyStr, std::function<void()> callback) {
        if (!initialized_) {
            Utils::Logger::GetInstance().Warn("HotkeyManager::RegisterHotkey вызван до инициализации");
            return false;
        }

        UINT mods = 0;
        UINT vk = 0;
        if (!ParseHotkeyString(hotkeyStr, mods, vk)) {
            Utils::Logger::GetInstance().Error("Неверный формат строки хоткея: " + hotkeyStr);
            return false;
        }

        int id = nextId_++;
        HotkeyBinding bind;
        bind.id = id;
        bind.hotkeyStr = hotkeyStr;
        bind.modifiers = mods;
        bind.vkCode = vk;
        bind.callback = std::move(callback);

#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
        if (hwnd_) {
            BOOL res = ::RegisterHotKey(hwnd_, id, mods | MOD_NOREPEAT, vk);
            if (!res) {
                Utils::Logger::GetInstance().Warn("Не удалось зарегистрировать системный хоткей: " + hotkeyStr);
                return false;
            }
        }
#endif

        bindings_[name] = bind;
        idToName_[id] = name;
        Utils::Logger::GetInstance().Info("Зарегистрирован хоткей: " + name + " -> " + hotkeyStr);
        return true;
    }

    void HotkeyManager::UnregisterHotkey(const std::string& name) {
        auto it = bindings_.find(name);
        if (it != bindings_.end()) {
#if defined(_WIN32) && !defined(GAMEOVERLAY_MOCK_WINAPI)
            if (hwnd_) {
                ::UnregisterHotKey(hwnd_, it->second.id);
            }
#endif
            idToName_.erase(it->second.id);
            bindings_.erase(it);
            Utils::Logger::GetInstance().Info("Удален хоткей: " + name);
        }
    }

    bool HotkeyManager::HandleHotkeyMessage(WPARAM wParam, LPARAM /*lParam*/) {
        int id = static_cast<int>(wParam);
        auto it = idToName_.find(id);
        if (it != idToName_.end()) {
            const std::string& name = it->second;
            auto bindIt = bindings_.find(name);
            if (bindIt != bindings_.end() && bindIt->second.callback) {
                Utils::Logger::GetInstance().Debug("Сработал хоткей: " + name + " (" + bindIt->second.hotkeyStr + ")");
                bindIt->second.callback();
                return true;
            }
        }
        return false;
    }

} // namespace GameOverlay::Core
