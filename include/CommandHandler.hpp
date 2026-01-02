#pragma once

#include "CommsHandler.hpp"
#include "impl_commands.hpp"
#include "motor_handler.hpp"

namespace Ultramat {

class CommandHandler
{
public:
    explicit CommandHandler(MotorHandler &motors, PicoInQueue &inQ,
                            PicoOutQueue &outQ)
        : motors_{motors}, inMsgQueue_{inQ}, outRespQueue_{outQ}
    {
    }

    ~CommandHandler()
    {
        motors_.disable();
    }

    /// process cmd handler fsm
    void process();
    /// make error message on exit
    void sendError();
    /// true if fsm is in error state
    bool hasError() const;

private:
    /// Current state of command handler fsm
    enum class CmdStatus
    {
        Error = 0, // error occured
        Setup,     // setup phase of command
        Idle,      // idle, no cmd executing
        Running,   // cmd currently running
        Done       // cmd finished
    };

    MotorHandler &motors_;
    PicoInQueue &inMsgQueue_;
    PicoOutQueue &outRespQueue_;

    CmdStatus status_{CmdStatus::Idle};

    Message currentMsg_ = Message_init_zero;
    ICommand *currentCmd_{nullptr};

    // buffer for placement new of current command
    alignas(MaxLimits::align) std::array<uint8_t, MaxLimits::size> cmdBuffer_{
        0};

    // create command implementation in cmdBuffer and return pointer
    ICommand *getNextCmd();

    // make a done or error response
    Util::ProtoWrapper<Response> makeResponse(const bool done) const;
};

} // namespace Ultramat
