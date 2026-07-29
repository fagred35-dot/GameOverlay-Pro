#ifndef GAMEOVERLAY_LUA_ENGINE_H
#define GAMEOVERLAY_LUA_ENGINE_H

// ==============================================================================
// GameOverlay Pro — LuaEngine.h
// Движок выполнения пользовательских скриптов на базе Sol2 (Lua 5.4).
// Управляет загрузкой скриптов и вызовом хуков (init, update, render, shutdown).
// ==============================================================================

#include "third_party/sol/sol.hpp"
#include <string>
#include <map>
#include <memory>

namespace GameOverlay::Plugins {

    struct LuaScriptInstance {
        std::string name;
        std::string filePath;
        bool loaded = false;
        sol::function initFunc;
        sol::function updateFunc;
        sol::function renderFunc;
        sol::function shutdownFunc;
    };

    class LuaEngine {
    public:
        static LuaEngine& GetInstance();

        void Initialize();
        void Shutdown();

        bool LoadScript(const std::string& name, const std::string& filePath);
        void UnloadScript(const std::string& name);

        void UpdateAll(float dt);
        void RenderAll();

        sol::state& GetLuaState() { return lua_; }
        const std::map<std::string, std::shared_ptr<LuaScriptInstance>>& GetLoadedScripts() const { return scripts_; }

    private:
        LuaEngine() = default;
        ~LuaEngine() = default;

        sol::state lua_;
        std::map<std::string, std::shared_ptr<LuaScriptInstance>> scripts_;
        bool initialized_ = false;
    };

} // namespace GameOverlay::Plugins

#endif // GAMEOVERLAY_LUA_ENGINE_H
