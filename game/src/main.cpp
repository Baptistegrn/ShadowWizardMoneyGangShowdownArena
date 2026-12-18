 #include "baertgame/dev/engine_loggers.hpp"
#include "baertgame/gameplay/components/transform.hpp"
#include "baertgame/gameplay/core/world.hpp"
#include "baertgame/graphics/renderer.hpp"
#include "baertgame/input/i_input.hpp"
#include "baertgame/network/client/client_session.hpp"
#include "baertgame/network/server/server.hpp"
#include "baertgame/network/transport/asio_udp_transport.hpp"
#include "baertgame/platform/window.hpp"

#include <chrono>
#include <memory>
#include <string>

using namespace baert;

namespace
{
constexpr uint16 kDefaultPort = 7777;
constexpr int kWindowWidth = 800;
constexpr int kWindowHeight = 600;
constexpr float kSquareSize = 24.0f;

uint16 ParsePort(const char *text)
{
    const auto port = std::stoul(text);
    if (port == 0 || port > UINT16_MAX)
        throw std::invalid_argument("Port must be between 1 and 65535");
    return uint16(port);
}
}

int main(int argc, char **argv)
{
    InitEngineLoggers(quill::LogLevel::Debug, LogDestination::Console);
    try
    {
        const auto mode = argc > 1 ? std::string(argv[1]) : "--host";
        const auto hosting = mode == "--host";
        Address serverAddress{};
        auto port = kDefaultPort;

        if (hosting)
        {
            if (argc > 3)
                throw std::invalid_argument("Usage: game [--host [port] | --join <ipv4> [port]]");
            if (argc == 3)
                port = ParsePort(argv[2]);
            serverAddress = Address::Create(127, 0, 0, 1, port);
        }
        else if (mode == "--join")
        {
            if (argc < 3 || argc > 4)
                throw std::invalid_argument("Usage: game [--host [port] | --join <ipv4> [port]]");
            if (argc == 4)
                port = ParsePort(argv[3]);
            const auto ip = boost::asio::ip::make_address_v4(argv[2]).to_uint();
            serverAddress = {.ip = ip, .port = port};
        }
        else
        {
            throw std::invalid_argument("Usage: game [--host [port] | --join <ipv4> [port]]");
        }

        auto io = boost::asio::io_context();
        auto serverWorld = World(1);
        auto clientWorld = World(2);
        auto registry = ReplicationRegistry();
        registry.Register<Transform>();

        auto serverTransport = unique_ptr<AsioUdpTransport>();
        auto serverRouter = ServerRouter();
        auto server = unique_ptr<Server>();
        if (hosting)
        {
            serverTransport = make_unique<AsioUdpTransport>(io, port);
            server = make_unique<Server>(*serverTransport, serverRouter, serverWorld);
            QUILL_LOG_INFO(network_logger, "Hosting a listen server on 0.0.0.0:{}", port);
        }

        auto clientTransport = AsioUdpTransport(io);
        auto client = ClientSession(clientTransport, serverAddress, clientWorld, registry);
        QUILL_LOG_INFO(network_logger, "Joining {}", serverAddress.ToUrl());

        auto window = Window("Replicated Movement", kWindowWidth, kWindowHeight);
        auto renderer = Renderer(window);
        auto input = Input();
        input.SetAction();

        const auto start = std::chrono::steady_clock::now();
        while (window.IsOpen())
        {
            input.Clean();
            window.PollEvents(input);
            const auto now = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();

            // Position du joueur (centre du carré) lue depuis le monde client
            hlslpp::float2 playerPos(0.0f, 0.0f);
            clientWorld.ForEachEntity([&playerPos](Entity &entity) {
                if (auto *transform = entity.Get<Transform>())
                {
                    playerPos = hlslpp::float2(transform->position.x + kSquareSize * 0.5f,
                                               transform->position.y + kSquareSize * 0.5f);
                }
            });
            input.UpdateMouseAxis(playerPos);

            float moveX = 0.0f;
            float moveY = 0.0f;
            if (input.GetAction("move_right")) moveX += 1.0f;
            if (input.GetAction("move_left"))  moveX -= 1.0f;
            if (input.GetAction("move_down"))  moveY += 1.0f;
            if (input.GetAction("move_up"))    moveY -= 1.0f;
            const hlslpp::float2 move(moveX, moveY);

            if (server)
                server->Tick(now);
            client.Tick(now, moveX,moveY);

            auto *sdlRenderer = renderer.GetRenderer();
            SDL_SetRenderDrawColor(sdlRenderer, 22, 24, 31, 255);
            renderer.Clear();
            clientWorld.ForEachEntity([sdlRenderer](Entity &entity) {
                auto *transform = entity.Get<Transform>();
                if (!transform)
                    return;

                SDL_SetRenderDrawColor(sdlRenderer, 245, 180, 55, 255);
                auto square = SDL_FRect{transform->position.x, transform->position.y, kSquareSize, kSquareSize};
                SDL_RenderFillRect(sdlRenderer, &square);
            });
            renderer.Present();
            SDL_Delay(1);
        }
    }
    catch (const std::exception &error)
    {
        LOG_ERROR(network_logger, "Unable to start replicated movement: {}", error.what());
        return 1;
    }

    return 0;
}