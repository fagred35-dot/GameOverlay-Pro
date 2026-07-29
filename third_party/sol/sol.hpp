#ifndef SOL_HPP_MOCK
#define SOL_HPP_MOCK

// ==============================================================================
// Заглушка для библиотеки Sol2 / Lua.
// При сборке с реальным Sol2 на Windows используется стандартный sol/sol.hpp.
// ==============================================================================

#include <string>
#include <functional>
#include <map>
#include <memory>
#include <iostream>

namespace sol {
    namespace lib {
        enum class library {
            base,
            math,
            string,
            table,
            coroutine,
            debug,
            io,
            os,
            package,
            utf8
        };
        constexpr library base = library::base;
        constexpr library math = library::math;
        constexpr library string = library::string;
        constexpr library table = library::table;
    }

    class function {
    public:
        std::function<void()> cb_;
        function() = default;
        template <typename Fn>
        function(Fn&& f) : cb_(std::forward<Fn>(f)) {}

        template <typename... Args>
        void operator()(Args&&... /*args*/) const {
            if (cb_) cb_();
        }
        bool valid() const { return static_cast<bool>(cb_); }
    };

    class state {
    public:
        std::map<std::string, std::function<void()>> functions_;

        state() = default;

        template <typename... Libs>
        void open_libraries(Libs... /*libs*/) {}

        template <typename Fn>
        void set_function(const std::string& name, Fn&& fn) {
            functions_[name] = [fn]() {
                // В тестовом режиме сохраняем обертку
            };
        }

        bool script(const std::string& /*code*/) {
            return true;
        }

        bool script_file(const std::string& /*path*/) {
            return true;
        }

        function operator[](const std::string& /*name*/) {
            return function();
        }
    };
}

#endif // SOL_HPP_MOCK
