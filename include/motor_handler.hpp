#pragma once

#include "AccelStepper.hpp"
#include "commands.pb.h"

namespace Ultramat {

class MotorHandler
{
public:
    enum class Axis
    {
        X,
        Y,
        Both
    };

    MotorHandler()
    {
    }

    void enable()
    {
        // stepperX_.enableOutputs();
        // stepperY_.enableOutputs();
    }

    void disable()
    {
        // stepperX_.disableOutputs();
        // stepperY_.disableOutputs();
    }

    bool homeAxis(const Axis which);

    bool runX(const PositionX pos);

    bool runY();

private:
    // AccelStepper stepperX_;
    // AccelStepper stepperY_;
};

} // namespace Ultramat
