#pragma once

#include <cstdint>

// Exception / Error handling
namespace Ultramat::Errors {

// what type of error were handling
enum class Type : uint8_t
{
    UnknownError, // unknown error occured
    StartComms,   // error starting serial communication
    CmdError      // error in command handler
};

/**
 * @brief infinite while loop, blinks builtin LED with specific pattern
 */
void handleNotRecoverable(const Type err);

}; // namespace Ultramat::Errors
