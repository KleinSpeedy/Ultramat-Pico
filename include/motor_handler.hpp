#pragma once

#include "AccelStepper.hpp"
#include "commands.pb.h"
#include <pico/types.h>

namespace Ultramat {

class MotorHandler
{
public:
    enum class MoveDirY
    {
        Up = 0,
        Down,
        Done
    };

    MotorHandler();

    ~MotorHandler()
    {
        disable();
    }

    void enable();
    void disable();

    bool homeAxisX();
    bool homeAxisY();

    bool setupMoveX(const PositionX pos, const bool homing = false);
    bool setupMoveY(const uint8_t count, const bool homing = false);

    void changeDirectionY(const MoveDirY dir);

    bool runX();
    MoveDirY runY();

private:
    static constexpr auto HOMING_SPEED_X = 1000.0f;
    static constexpr auto HOMING_ACCL_X = 100.0f;

    static constexpr auto MOVE_SPEED_X = 100000.0f;
    static constexpr auto MOVE_ACCL_X = 1000.0f;

    static constexpr auto MOVE_SPEED_Y = 10000.0f;
    static constexpr auto MOVE_ACCL_Y = 1000.0f;

    // fixed target for y movement
    static constexpr auto TARGET_POS_Y = 65000;
    static constexpr auto WAIT_TIME_US = 3'000'000; // micro seconds

    AccelStepper stepperX_;
    AccelStepper stepperY_;

    bool xHomingDone_{false};
    bool yHomingDone_{false};

    // keep track of current position
    PositionX currentPos_{PositionX_INVALID};
    int64_t targetX_{0};
    uint8_t countY_{0}, moveCounterY_{0};

    bool isLimitXActive() const;
    bool isLimitYActive() const;

    inline void setSpeedAndAccl(AccelStepper &stepper, const float speed,
                                const float accl) const;
};

} // namespace Ultramat
