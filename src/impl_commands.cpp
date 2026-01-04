#include "impl_commands.hpp"
#include "commands.pb.h"
#include "ultra_version.h"
#include <pico/time.h>

namespace Ultramat {

// helper alias'
using SetupState = ICommand::SetupState;
using ExecState = ICommand::ExecState;

SetupState HelloThereCmd::setup()
{
    motors_.enable();
    motors_.setupMoveX(PositionX_ONE, true);
    return SetupState::Ok;
}

ExecState HelloThereCmd::execute()
{
    // home x
    if(!xHomingDone_)
    {
        xHomingDone_ = motors_.homeAxisX();
        return ExecState::Running;
    }
    // home y
    if(!yHomingDone_)
    {
        yHomingDone_ = motors_.homeAxisY();
    }
    return ExecState::Done;
}

std::optional<Response> HelloThereCmd::getResponse()
{
    Response resp = Response_init_zero;
    resp.has_version = true;
    resp.version = {ULTRA_VERSION_MAJOR, ULTRA_VERSION_MINOR,
                    ULTRA_VERSION_BUGFIX};

    return {resp};
}

SetupState RecipeStepCmd::setup()
{
    // bounds checking for x target
    if(targetPos_ < PositionX_ONE || targetPos_ > PositionX_FINAL)
        return SetupState::Error;

    // only allow no y movement at final position
    if(count_ <= 0 && targetPos_ != PositionX_FINAL)
        return SetupState::Error;

    motors_.enable();
    motors_.setupMoveX(targetPos_);
    motors_.setupMoveY(count_);
    return SetupState::Ok;
}

ExecState RecipeStepCmd::execute()
{
    if(xCmd_.execute() != ExecState::Done)
    {
        return ExecState::Running;
    }
    if(yCmd_.execute() != ExecState::Done)
    {
        return ExecState::Running;
    }
    return ExecState::Done;
}

SetupState MoveXCmd::setup()
{
    if(targetPos_ <= PositionX_INVALID || targetPos_ > PositionX_FINAL)
        return SetupState::Error;

    motors_.enable();
    if(!motors_.setupMoveX(targetPos_))
        return SetupState::Error;

    return SetupState::Ok;
}

ExecState MoveXCmd::execute()
{
    if(motors_.runX())
    {
        return ExecState::Done;
    }
    return ExecState::Running;
}

SetupState MoveYCmd::setup()
{
    if(count_ < 0)
        return SetupState::Error;

    motors_.enable();
    motors_.setupMoveY(count_);
    return SetupState::Ok;
}

ExecState MoveYCmd::execute()
{
    const auto move = motors_.runY();
    if(move == MoveDirY::Done)
    {
        if(currentDir_ == MoveDirY::Up)
        {
            motors_.changeDirectionY(MoveDirY::Down);
            currentDir_ = MoveDirY::Down;
        }
        else if(currentDir_ == MoveDirY::Down)
        {
            motors_.changeDirectionY(MoveDirY::Up);
            currentDir_ = MoveDirY::Up;
            // if we were going down we are now at 0, increase move counter
            currentMoveCounter_++;
        }
    }
    // if we reached the target up/down count we exit
    if(currentMoveCounter_ == count_)
    {
        return ExecState::Done;
    }
    return ExecState::Running;
}

SetupState StopCmd::setup()
{
    if(defaultPos_)
    {
        motors_.setupMoveX(PositionX_ONE);
    }
    return SetupState::Ok;
}

ExecState StopCmd::execute()
{
    if(defaultPos_ && !motors_.runX())
    {
        return ExecState::Running;
    }
    return ExecState::Done;
}

} // namespace Ultramat
