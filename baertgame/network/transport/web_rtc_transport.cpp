#include "web_rtc_transport.hpp"
#include "baertgame/dev/engine_loggers.hpp"
#include <rtc/rtc.hpp>

namespace baert
{
struct WebRtcTransport::State : public enable_shared_from_this<State>
{
    struct Peer
    {
        shared_ptr<rtc::WebSocket> websocket; // to setup connection
        shared_ptr<rtc::PeerConnection> peer_connection;
        shared_ptr<rtc::DataChannel> data_channel;
        bool sent_sdp = false;
    };

    string stun_server;
    std::mutex mutex;
    boost::unordered_flat_map<Address, Peer, AddressHash> peers;
    deque<pair<Address, rtc::binary>> inbox;
#ifndef __EMPSCRIPTEN__
    unique_ptr<rtc::WebSocketServer> server;
    uint16 nextId = 1;
#endif

    Peer Get(Address address)
    {
        auto lock = lock_guard(mutex);
        auto it = peers.find(address);
        if (it == peers.end())
            return Peer();
        return it->second;
    }

    void TrySendSdp(Address address)
    {
        auto peer = Get(address);
        if (!peer.websocket || !peer.websocket->isOpen() || !peer.peer_connection ||
            peer.peer_connection->gatheringState() != rtc::PeerConnection::GatheringState::Complete)
        {
            LOG_ERROR(network_logger, "Tried to send SDP to an invalid peer");
            return;
        }

        auto desc = peer.peer_connection->localDescription();
        if (!desc)
        {
            LOG_ERROR(network_logger, "Peer we wanted to send SDP too existed but had an invalid peer_connection");
            return;
        }

        {
            auto lock = lock_guard(mutex);
            auto it = peers.find(address);
            if (it == peers.end() || it->second.sent_sdp)
                return;
            it->second.sent_sdp = true;
        }
        peer.websocket->send(string(*desc));
    }

    shared_ptr<rtc::PeerConnection> MakeConnection(Address address)
    {
        auto config = rtc::Configuration();
        config.iceServers.emplace_back(stun_server);
        auto stun_connection = make_shared<rtc::PeerConnection>(config);

        stun_connection->onGatheringStateChange(
            [weak = weak_from_this(), address](rtc::PeerConnection::GatheringState state) {
                if (auto self = weak.lock())
                    self->TrySendSdp(address);
            });

        auto lock = lock_guard(mutex);
        peers[address].peer_connection = stun_connection;
        return stun_connection;
    }

    void SetChannel(Address address, std::shared_ptr<rtc::DataChannel> dc)
    {
        dc->onMessage([weak = weak_from_this(), address](rtc::message_variant message) {
            auto self = weak.lock();
            auto *bytes = std::get_if<rtc::binary>(&message);
            if (!self || !bytes)
                return;
            std::lock_guard lock(self->mutex);
            if (self->inbox.size() < 4096)
                self->inbox.emplace_back(address, std::move(*bytes));
        });

        std::lock_guard lock(mutex);
        peers[address].data_channel = dc;
    }

    void SetSocket(Address address, std::shared_ptr<rtc::WebSocket> ws, bool isClient)
    {
        auto weak = weak_from_this();
        ws->onOpen([weak, address] {
            if (auto self = weak.lock())
                self->TrySendSdp(address);
        });
        ws->onMessage([weak, address, isClient](rtc::message_variant message) {
            auto self = weak.lock();
            auto *sdp = std::get_if<std::string>(&message);
            if (!self || !sdp)
                return;

            try
            {
                auto pc = self->Get(address).peer_connection;
                if (isClient)
                {
                    if (pc)
                        pc->setRemoteDescription(rtc::Description(*sdp, "answer"));
                }
                else if (!pc)
                {
                    pc = self->MakeConnection(address);
                    pc->onDataChannel([weak, address](std::shared_ptr<rtc::DataChannel> dc) {
                        if (auto self = weak.lock())
                            self->SetChannel(address, dc);
                    });
                    pc->setRemoteDescription(rtc::Description(*sdp, "offer"));
                }
            }
            catch (const std::exception &e)
            {
                LOG_ERROR(network_logger, "Bad input when setting remote description: {}", e.what());
            }
        });

        std::lock_guard lock(mutex);
        peers[address].websocket = ws;
    }

    void Connect(Address address)
    {
        auto ws = std::make_shared<rtc::WebSocket>();
        SetSocket(address, ws, true);

        auto pc = MakeConnection(address);
        auto init = rtc::DataChannelInit();
        init.reliability.unordered = true; // like UDP
        init.reliability.maxRetransmits = 0;
        SetChannel(address, pc->createDataChannel("game", init)); // creates the offer

        ws->open(address.ToWebsocketUrl());
    }
};

WebRtcTransport::WebRtcTransport(string stun_server, uint16 port) : state(make_shared<State>())
{
    state->stun_server = std::move(stun_server);

#ifndef __EMSCRIPTEN__
    if (port == 0)
        return;

    auto config = rtc::WebSocketServer::Configuration();
    config.port = port;
    state->server = std::make_unique<rtc::WebSocketServer>(config);
    state->server->onClient([weak = std::weak_ptr(state)](std::shared_ptr<rtc::WebSocket> ws) {
        auto self = weak.lock();
        if (!self)
            return;
        Address address;
        {
            std::lock_guard lock(self->mutex);
            address = {0, self->nextId++};
        }
        self->SetSocket(address, ws, false);
    });
#endif
}
WebRtcTransport::~WebRtcTransport()
{
#ifndef __EMSCRIPTEN__
    state->server.reset();
#endif
    auto old = boost::unordered_flat_map<Address, State::Peer, AddressHash>();
    {
        auto lock = lock_guard(state->mutex);
        old.swap(state->peers);
    }
    // peers closed automatically
}
uintsize WebRtcTransport::MaxPayload() const
{
    return 1200; // more technically, but have a conservative 1200 so it mimicks UDP
}
void WebRtcTransport::Send(Address to, span<const uint8> data)
{
    if (data.size() > MaxPayload())
    {
        LOG_ERROR(network_logger, "Tried to send data larger than max payload");
        return;
    }

    auto peer = state->Get(to);
    if (peer.peer_connection && (peer.peer_connection->state() == rtc::PeerConnection::State::Failed ||
                                 peer.peer_connection->state() == rtc::PeerConnection::State::Closed))
    {
        std::lock_guard lock(state->mutex);
        state->peers.erase(to); // next send should reconnect
        return;
    }

    if (!peer.websocket && !peer.peer_connection)
    {
        if (to.ip != 0)
            state->Connect(to);
        return;
    }

    if (!peer.data_channel || !peer.data_channel->isOpen())
    {
        LOG_ERROR(network_logger, "Tried to send data to a peer that had no open data channel");
        return;
    }

    try
    {
        peer.data_channel->send(reinterpret_cast<const byte *>(data.data()), data.size());
    }
    catch (const exception &e)
    {
        LOG_ERROR(network_logger, "Failed to send data to peer: {}", e.what());
    }
}
bool WebRtcTransport::Receive(Packet &out)
{
    auto lock = lock_guard(state->mutex);
    if (state->inbox.empty())
        return false;

    auto &[key, bytes] = state->inbox.front();
    auto begin = reinterpret_cast<const uint8 *>(bytes.data());

    out.data.assign(begin, begin + bytes.size());
    out.from = key;
    state->inbox.pop_front();

    return true;
}
} // namespace baert