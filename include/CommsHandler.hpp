#pragma once

#include "util/PicoQueueWrapper.hpp"
#include "util/nanopb_wrapper.hpp"

namespace Ultramat {
/// maximum incoming messages
static constexpr auto MAX_IN_COUNT = 32;
/// maximzm outgoing responses
static constexpr auto MAX_OUT_COUNT = 32;

// helper alias'
using PicoInQueue = Util::PicoQueue<Util::ProtoWrapper<Message>, MAX_IN_COUNT>;
using PicoOutQueue =
    Util::PicoQueue<Util::ProtoWrapper<Response>, MAX_OUT_COUNT>;

class CommsHandler
{
public:
    explicit CommsHandler(PicoInQueue &inQueue, PicoOutQueue &outQueue)
        : inMsgQueue_{inQueue}, outRespQueue_{outQueue}
    {
    }

    virtual ~CommsHandler() = default;

    /// init usb stdio driver
    bool connect() const;
    /// process in Messages and out Responses
    void process();
    /// flush out all messages on error
    void flushAll();

private:
    PicoInQueue &inMsgQueue_;
    PicoOutQueue &outRespQueue_;

    std::optional<Message> readSerialData();
    void sendSerialData(const Util::ProtoWrapper<Response> &wrapped);
};

} // namespace Ultramat
