#include "motor_handler.hpp"

#include "AccelStepper.hpp"
#include "commands.pb.h"
#include "pins.hpp"
#include <cstdio>
#include <hardware/gpio.h>
#include <pico/status_led.h>
#include <pico/time.h>

namespace Ultramat {

MotorHandler::MotorHandler()
    // 1 is easy driver interface
    : stepperX_{AccelStepper{AccelStepper::DRIVER, X_STEP_PIN, X_DIR_PIN}},
      stepperY_{AccelStepper{AccelStepper::DRIVER, Y_STEP_PIN, Y_DIR_PIN}}
{
    // x limit switch to input, pull-up
    gpio_init(X_LIMIT_PIN);
    gpio_set_dir(X_LIMIT_PIN, GPIO_IN);
    gpio_pull_up(X_LIMIT_PIN);
}

void MotorHandler::enable()
{
    stepperX_.enableOutputs();
    stepperY_.enableOutputs();
}

void MotorHandler::disable()
{
    targetX_ = 0;
    countY_ = 0;
    stepperX_.disableOutputs();
    stepperY_.disableOutputs();
}

bool MotorHandler::homeAxisX()
{
    if(isLimitXActive() && !xHomingDone_)
    {
        // run towards end switch
        stepperX_.moveTo(targetX_);
        targetX_--;
        stepperX_.run();
        sleep_ms(1);

        return false;
    }
    else
    {
        // save current position as 0 and move in other direction
        if(!xHomingDone_)
        {
            // setting current pos resets speed and accl
            stepperX_.setCurrentPosition(0);
            setSpeedAndAccl(stepperX_, 100.0f, HOMING_ACCL_X);

            xHomingDone_ = true;
            targetX_ = 1;
        }
        if(!isLimitXActive())
        {
            stepperX_.moveTo(targetX_);
            targetX_++;
            stepperX_.run();
            sleep_ms(1);

            return false;
        }
    }
    // now we finished homing
    stepperX_.setCurrentPosition(0);
    return true;
}

bool MotorHandler::homeAxisY()
{
    // TODO: Adjust after installing second end switch
    stepperY_.setCurrentPosition(0);
    return true;
}

bool MotorHandler::setupMoveX(const PositionX pos, const bool homing)
{
    if(homing)
    {
        xHomingDone_ = false;
        currentPos_ = PositionX_INVALID;
        targetX_ = -1;
        setSpeedAndAccl(stepperX_, HOMING_SPEED_X, HOMING_ACCL_X);
    }
    else
    {
        if(!xHomingDone_)
            return false;

        targetX_ = 1600 + ((pos - 1) * 4000);
        // TODO: We assume the position is going to be reached
        currentPos_ = pos;
        stepperX_.moveTo(targetX_);
        setSpeedAndAccl(stepperX_, MOVE_SPEED_X, MOVE_ACCL_X);
    }

    return true;
}

bool MotorHandler::setupMoveY(const uint8_t count, const bool homing)
{
    if(currentPos_ <= PositionX_ONE || currentPos_ >= PositionX_FINAL)
        return false;

    countY_ = count;
    moveCounterY_ = 0;
    stepperY_.moveTo(TARGET_POS_Y);
    setSpeedAndAccl(stepperY_, MOVE_SPEED_Y, MOVE_ACCL_Y);
    return true;
}

void MotorHandler::changeDirectionY(const MoveDirY dir)
{
    if(dir == MoveDirY::Down)
    {
        stepperY_.moveTo(0);
        setSpeedAndAccl(stepperY_, MOVE_SPEED_Y, MOVE_ACCL_Y);
    }
    else if(dir == MoveDirY::Up)
    {
        stepperY_.moveTo(TARGET_POS_Y);
        setSpeedAndAccl(stepperY_, MOVE_SPEED_Y, MOVE_ACCL_Y);
    }
}

bool MotorHandler::runX()
{
    if(stepperX_.distanceToGo() != 0)
    {
        stepperX_.run();
        return false;
    }

    return true;
}

MotorHandler::MoveDirY MotorHandler::runY()
{
    if(stepperY_.distanceToGo() != 0)
    {
        stepperY_.run();
        return stepperY_.targetPosition() == TARGET_POS_Y ? MoveDirY::Up
                                                          : MoveDirY::Down;
    }
    return MoveDirY::Done;
}

bool MotorHandler::isLimitXActive() const
{
    return gpio_get(X_LIMIT_PIN);
}

bool MotorHandler::isLimitYActive() const
{
    // TODO: Install y switch
    // return gpio_get(Y_LIMIT_PIN);
    return true;
}

inline void MotorHandler::setSpeedAndAccl(AccelStepper &stepper,
                                          const float speed,
                                          const float accl) const
{
    stepper.setMaxSpeed(speed);
    stepper.setAcceleration(accl);
}

} // namespace Ultramat
