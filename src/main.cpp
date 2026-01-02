#include "CommandHandler.hpp"
#include "CommsHandler.hpp"
#include "motor_handler.hpp"
#include "util/ErrorHandling.h"

#include <pico/multicore.h>
#include <pico/platform/common.h>

using namespace Ultramat;

#define ERR_VAL(x) static_cast<uint32_t>(x)

static PicoInQueue inQ{Ultramat::Util::SpinlockNum::InQ};
static PicoOutQueue outQ{Ultramat::Util::SpinlockNum::OutQ};

static void cmd_thread_func(void)
{
    MotorHandler motors;
    CommandHandler cmds{motors, inQ, outQ};

    // main cmd loop
    while(true)
    {
        cmds.process();
        if(cmds.hasError())
        {
            // make an error message before exiting
            cmds.sendError();
            multicore_fifo_push_blocking(ERR_VAL(Errors::Type::CmdError));
            break;
        }
    }
}

int main(int argc, char *argv[])
{
    CommsHandler comms{inQ, outQ};

    if(!comms.connect())
    {
        Errors::handleNotRecoverable(Errors::Type::StartComms);
    }

    multicore_reset_core1();
    multicore_fifo_drain();

    // use core 1 as cmd thread func
    multicore_launch_core1(cmd_thread_func);

    // main comms loop
    while(true)
    {
        comms.process();

        if(multicore_fifo_rvalid())
        {
            const auto val = multicore_fifo_pop_blocking();
            if(val == ERR_VAL(Errors::Type::CmdError))
            {
                comms.flushAll();
                Errors::handleNotRecoverable(Errors::Type::CmdError);
            }
        }
    }

    return 0;
}
