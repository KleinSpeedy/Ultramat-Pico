#include "CommsHandler.hpp"

#include "util/nanopb_wrapper.hpp"

#include <cstdio>
#include <pico/stdio_usb.h>

#include <optional>

namespace Ultramat {

using namespace Util;

bool CommsHandler::connect() const
{
    return stdio_usb_init();
}

void CommsHandler::process()
{
    if(!stdio_usb_connected())
    {
        return;
    }

    if(const auto in = readSerialData(); in.has_value())
    {
        const Message msg = in.value();
        ProtoWrapper<Message> wrapped{msg};
        inMsgQueue_.add(wrapped);
    }

    if(!outRespQueue_.isEmpty())
    {
        if(const auto out = outRespQueue_.pop(); out.has_value())
        {
            sendSerialData(out.value());
        }
    }
}

void CommsHandler::flushAll()
{
    while(!outRespQueue_.isEmpty())
    {
        if(const auto out = outRespQueue_.pop(); out.has_value())
        {
            sendSerialData(out.value());
        }
    }
}

std::optional<Message> CommsHandler::readSerialData()
{
    // first, check if data is available
    int data = stdio_getchar_timeout_us(0);
    if(data == PICO_ERROR_TIMEOUT)
        return std::nullopt;

    ProtoBuffer<Message> buffer;
    size_t bytesRecieved = 0;

    while(data != PICO_ERROR_TIMEOUT && bytesRecieved < buffer.size())
    {
        buffer.at(bytesRecieved) = data;
        bytesRecieved++;
        data = stdio_getchar_timeout_us(0);
    }

    const EncodePair<Message> pair = std::make_pair(buffer, bytesRecieved);
    return messageFromBuffer<Message, Message_fields>(pair);
}

void CommsHandler::sendSerialData(const ProtoWrapper<Response> &resp)
{
    if(const auto pair = resp.serializeData(); pair.has_value())
    {
        const auto &[buf, len] = pair.value();
        fwrite(buf.begin(), 1, len, stdout);
        // make sure we send it
        fflush(stdout);
    }
}

} // namespace Ultramat
