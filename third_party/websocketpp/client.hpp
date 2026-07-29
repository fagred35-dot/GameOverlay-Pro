#ifndef WEBSOCKETPP_CLIENT_HPP_MOCK
#define WEBSOCKETPP_CLIENT_HPP_MOCK

// ==============================================================================
// Заглушка WebSocket++ для автономной сборки тестов Twitch IRC чата
// ==============================================================================

#include <string>
#include <functional>
#include <memory>

namespace websocketpp {
    struct connection_hdl {};
    namespace config {
        struct asio_client {};
    }
    template <typename Config>
    class client {
    public:
        client() = default;
        void init_asio() {}
        void set_message_handler(std::function<void(connection_hdl, std::shared_ptr<void>)>) {}
        void set_open_handler(std::function<void(connection_hdl)>) {}
        void set_close_handler(std::function<void(connection_hdl)>) {}
        void run() {}
        void stop() {}
    };
}

#endif // WEBSOCKETPP_CLIENT_HPP_MOCK
