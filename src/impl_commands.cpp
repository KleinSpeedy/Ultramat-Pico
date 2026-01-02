#include "impl_commands.hpp"
#include "commands.pb.h"
#include "ultra_version.h"
#include <pico/time.h>

namespace Ultramat {

// helper alias'
using SetupState = ICommand::SetupState;
using ExecState = ICommand::ExecState;

SetupState RecipeStepCmd::setup()
{
    if(targetPos_ == PositionX_INVALID || targetPos_ == PositionX_SEVEN ||
       count_ <= 0)
        return SetupState::Error;

    motors_.enable();
    return SetupState::Ok;
}

ExecState RecipeStepCmd::execute()
{
    //  TODO: Run to x pos
    //  Run to y pos
    return ExecState::Done;
}

SetupState HelloThereCmd::setup()
{
    motors_.enable();
    return SetupState::Ok;
}

ExecState HelloThereCmd::execute()
{
    //  home x
    if(!xHomingDone_)
    {
        xHomingDone_ = true;
    }
    // home y
    if(!yHomingDone_)
    {
        yHomingDone_ = true;
    }

    if(xHomingDone_ && yHomingDone_)
        return ExecState::Done;
    return ExecState::Running;
}

std::optional<Response> HelloThereCmd::getResponse()
{
    Response resp = Response_init_zero;
    resp.has_version = true;
    resp.version = {ULTRA_VERSION_MAJOR, ULTRA_VERSION_MINOR,
                    ULTRA_VERSION_BUGFIX};

    return {resp};
}

SetupState MoveXCmd::setup()
{
    if(targetPos_ == PositionX_INVALID)
        return SetupState::Error;

    motors_.enable();
    return SetupState::Ok;
}

ExecState MoveXCmd::execute()
{
    //  TODO: Run to x pos
    return ExecState::Done;
}

SetupState MoveYCmd::setup()
{
    if(count_ <= 0)
        return SetupState::Error;

    motors_.enable();
    return SetupState::Ok;
}

ExecState MoveYCmd::execute()
{
    //  TODO: Run y count times
    return ExecState::Done;
}

SetupState StopCmd::setup()
{
    return SetupState::Ok;
}

ExecState StopCmd::execute()
{
    //  TODO: Stop current movement? Return to default pos
    return ExecState::Done;
}

} // namespace Ultramat
