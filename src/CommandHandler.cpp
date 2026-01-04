#include "CommandHandler.hpp"
#include "commands.pb.h"
#include "impl_commands.hpp"

#include <cstring>

namespace Ultramat {

using namespace Util;

void CommandHandler::process()
{
    using SS = ICommand::SetupState;
    using ES = ICommand::ExecState;

    CmdStatus nextState = CmdStatus::Idle;
    switch(status_)
    {
    case CmdStatus::Idle:
    {
        // check for next message from comms handler
        if(const auto next = inMsgQueue_.pop(); next.has_value())
        {
            currentMsg_ = next->getData();
            currentCmd_ = getNextCmd();
            if(currentCmd_ == nullptr)
            {
                nextState = CmdStatus::Error;
            }
            else
            {
                nextState = CmdStatus::Setup;
            }
        }
        break;
    }
    case CmdStatus::Setup:
    {
        const auto res = currentCmd_->setup();
        if(res == SS::Error)
        {
            nextState = CmdStatus::Error;
        }
        nextState = CmdStatus::Running;
        break;
    }
    case CmdStatus::Running:
    {
        // TODO: Unify return values, stop this madness
        auto res = currentCmd_->execute();
        nextState = CmdStatus::Running;
        if(res == ES::Error)
        {
            nextState = CmdStatus::Error;
        }
        if(res == ES::Done)
        {
            nextState = CmdStatus::Done;
        }
        break;
    }
    case CmdStatus::Done:
    {
        if(const auto cmdResp = currentCmd_->getResponse(); cmdResp.has_value())
        {
            Response resp = cmdResp.value();
            resp.id = currentMsg_.id;
            resp.type = ResponseType_DONE;

            const auto wrapped = ProtoWrapper<Response>{resp};
            outRespQueue_.add(wrapped);
        }
        else
        {
            // make default done response message
            outRespQueue_.add(makeResponse(true));
        }

        // call destructor
        currentCmd_->~ICommand();
        currentCmd_ = nullptr;
        // clear buffer
        memset(cmdBuffer_.data(), 0, cmdBuffer_.size());
        nextState = CmdStatus::Idle;
        break;
    }
    // shouldnt happen as we return and close core 1 on error
    case CmdStatus::Error:
        break;
    }

    status_ = nextState;
}

bool CommandHandler::hasError() const
{
    return status_ == CmdStatus::Error;
}

void CommandHandler::sendError()
{
    outRespQueue_.add(makeResponse(false));
}

ICommand *CommandHandler::getNextCmd()
{
    switch(currentMsg_.type)
    {
    case CmdType_HELLO_THERE:
    {
        return new(cmdBuffer_.data()) HelloThereCmd(motors_);
    }
    case CmdType_RECIPE_STEP:
    {
        return new(cmdBuffer_.data()) RecipeStepCmd(motors_, currentMsg_);
    }
    case CmdType_MOVE_X:
    {
        return new(cmdBuffer_.data())
            MoveXCmd(motors_, currentMsg_.payload.xPos);
    }
    case CmdType_MOVE_Y:
    {
        return new(cmdBuffer_.data())
            MoveYCmd(motors_, currentMsg_.payload.yCount);
    }
    case CmdType_STOP:
    {
        return new(cmdBuffer_.data())
            StopCmd(motors_, currentMsg_.payload.stopDefault);
    }

    default:
        break;
    }
    return nullptr;
}

ProtoWrapper<Response> CommandHandler::makeResponse(const bool done) const
{
    Response resp = Response_init_zero;
    resp.id = currentMsg_.id;

    if(!done)
    {
        resp.type = ResponseType_ERROR;
        // TODO: Make detail enum with err cause
        resp.has_error = true;
        resp.error = currentMsg_.id;
    }
    else
    {
        resp.type = ResponseType_DONE;
    }

    ProtoWrapper<Response> wrapped{resp};
    return wrapped;
}

} // namespace Ultramat
