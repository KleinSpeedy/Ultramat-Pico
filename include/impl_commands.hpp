#pragma once

#include "commands.pb.h"
#include "motor_handler.hpp"

#include <algorithm>
#include <optional>

namespace Ultramat {

class ICommand
{
public:
    enum class SetupState
    {
        Error = 0,
        Ok
    };

    enum class ExecState
    {
        Error = 0,
        Running,
        Done
    };

    virtual ~ICommand() = default;

    [[nodiscard]] virtual SetupState setup() = 0;
    [[nodiscard]] virtual ExecState execute() = 0;
    [[nodiscard]] virtual std::optional<Response> getResponse() = 0;
};

class HelloThereCmd : public ICommand
{
public:
    HelloThereCmd(MotorHandler &motors) : motors_{motors}
    {
    }

    virtual ~HelloThereCmd()
    {
        motors_.disable();
    }

    SetupState setup() override;
    ExecState execute() override;
    std::optional<Response> getResponse() override;

private:
    bool xHomingDone_{false}, yHomingDone_{false};

    MotorHandler &motors_;
};

class MoveXCmd : public ICommand
{
public:
    MoveXCmd(MotorHandler &motors, const PositionX pos)
        : motors_{motors}, targetPos_{pos}
    {
    }

    virtual ~MoveXCmd()
    {
        motors_.disable();
    }

    SetupState setup() override;
    ExecState execute() override;
    std::optional<Response> getResponse() override
    {
        return std::nullopt;
    }

private:
    MotorHandler &motors_;
    const PositionX targetPos_;
};

class MoveYCmd : public ICommand
{
public:
    MoveYCmd(MotorHandler &motors, const uint8_t count)
        : motors_{motors}, count_{count}
    {
    }

    virtual ~MoveYCmd()
    {
        motors_.disable();
    }

    SetupState setup() override;
    ExecState execute() override;
    std::optional<Response> getResponse() override
    {
        return std::nullopt;
    }

private:
    using MoveDirY = MotorHandler::MoveDirY;

    MotorHandler &motors_;
    const uint8_t count_;
    uint8_t currentMoveCounter_{0};
    // we always go up at first
    MoveDirY currentDir_{MoveDirY::Up};
};

class StopCmd : public ICommand
{
public:
    StopCmd(MotorHandler &motors, const bool defaultPos)
        : motors_{motors}, defaultPos_{defaultPos}
    {
    }

    virtual ~StopCmd()
    {
        motors_.disable();
    }

    SetupState setup() override;
    ExecState execute() override;
    std::optional<Response> getResponse() override
    {
        return std::nullopt;
    }

private:
    MotorHandler &motors_;
    const bool defaultPos_;
};

// Get maximum limits of alignment and size of command implementations
template <typename... Ts> struct MaxSizeAlign
{
    static constexpr std::size_t size = std::max({sizeof(Ts)...});
    static constexpr std::size_t align = std::max({alignof(Ts)...});
};

class RecipeStepCmd : public ICommand
{
public:
    RecipeStepCmd(MotorHandler &motors, Message &msg)
        : motors_{motors},
          targetPos_{msg.payload.step.xPos}, count_{msg.payload.step.yCount},
          xCmd_{MoveXCmd{motors_, targetPos_}}, yCmd_{MoveYCmd{motors, count_}}
    {
    }

    virtual ~RecipeStepCmd()
    {
        motors_.disable();
    }

    SetupState setup() override;
    ExecState execute() override;
    std::optional<Response> getResponse() override
    {
        return std::nullopt;
    }

private:
    MotorHandler &motors_;
    // used for setup checking
    const PositionX targetPos_;
    const uint8_t count_;
    // used for actual movement
    MoveXCmd xCmd_;
    MoveYCmd yCmd_;
};

// get max limits of all commands
using MaxLimits =
    MaxSizeAlign<RecipeStepCmd, HelloThereCmd, MoveXCmd, MoveYCmd>;

} // namespace Ultramat
