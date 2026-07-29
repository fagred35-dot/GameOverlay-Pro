// ==============================================================================
// GameOverlay Pro — LuaEngine.cpp
// Реализация загрузчика Lua и вызова функций жизненного цикла плагинов
// ==============================================================================

#include "plugins/LuaEngine.h"
#include "plugins/PluginAPI.h"
#include "utils/Logger.h"

namespace GameOverlay::Plugins {

    LuaEngine& LuaEngine::GetInstance() {
        static LuaEngine instance;
        return instance;
    }

    void LuaEngine::Initialize() {
        if (initialized_) return;

        lua_.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string, sol::lib::table);
        PluginAPI::RegisterAPI(lua_);

        initialized_ = true;
        Utils::Logger::GetInstance().Info("LuaEngine инициализирован");
    }

    void LuaEngine::Shutdown() {
        if (!initialized_) return;

        for (auto& [name, script] : scripts_) {
            if (script && script->shutdownFunc.valid()) {
                try {
                    script->shutdownFunc();
                } catch (...) {}
            }
        }
        scripts_.clear();
        initialized_ = false;
        Utils::Logger::GetInstance().Info("LuaEngine завершил работу");
    }

    bool LuaEngine::LoadScript(const std::string& name, const std::string& filePath) {
        if (!initialized_) {
            Initialize();
        }

        auto inst = std::make_shared<LuaScriptInstance>();
        inst->name = name;
        inst->filePath = filePath;

        try {
            lua_.script_file(filePath);
            inst->loaded = true;

            inst->initFunc = lua_["init"];
            inst->updateFunc = lua_["update"];
            inst->renderFunc = lua_["render"];
            inst->shutdownFunc = lua_["shutdown"];

            if (inst->initFunc.valid()) {
                inst->initFunc();
            }

            scripts_[name] = inst;
            Utils::Logger::GetInstance().Info("Успешно загружен Lua-скрипт: " + name + " (" + filePath + ")");
            return true;
        } catch (const std::exception& e) {
            Utils::Logger::GetInstance().Error("Ошибка загрузки Lua-скрипта " + filePath + ": " + e.what());
            return false;
        }
    }

    void LuaEngine::UnloadScript(const std::string& name) {
        auto it = scripts_.find(name);
        if (it != scripts_.end()) {
            if (it->second && it->second->shutdownFunc.valid()) {
                try {
                    it->second->shutdownFunc();
                } catch (...) {}
            }
            scripts_.erase(it);
            Utils::Logger::GetInstance().Info("Выгружен Lua-скрипт: " + name);
        }
    }

    void LuaEngine::UpdateAll(float dt) {
        for (auto& [name, script] : scripts_) {
            if (script && script->loaded && script->updateFunc.valid()) {
                try {
                    script->updateFunc(dt);
                } catch (...) {}
            }
        }
    }

    void LuaEngine::RenderAll() {
        for (auto& [name, script] : scripts_) {
            if (script && script->loaded && script->renderFunc.valid()) {
                try {
                    script->renderFunc();
                } catch (...) {}
            }
        }
    }

} // namespace GameOverlay::Plugins
