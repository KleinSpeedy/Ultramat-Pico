#include <pico/status_led.h>
#include <pico/stdlib.h>
#include <pico/time.h>

#include "util/ErrorHandling.h"

namespace Ultramat::Errors {

// delay times

static constexpr auto LONG_DELAY_MS = 1500;
static constexpr auto SHORT_DELAY_MS = 500;
static constexpr auto BETWEEN_DELAY_MS = 250;

static constexpr auto OFF_DELAY_MS = 3000;

static constexpr auto LONG_BLINK = 1;
static constexpr auto SHORT_BLINK = 0;

struct BlinkCode
{
    // how many blinks represent the blink code
    static constexpr auto length = 3;
    // bit representation of blink code
    const unsigned int value : length;
};

static inline constexpr BlinkCode makeBlinkCode(uint8_t a, uint8_t b, uint8_t c)
{
    return BlinkCode{(unsigned int)((a << 0) | (b << 1) | (c << 2))};
}

static inline void doBlinking(const BlinkCode &code)
{
    for(auto i = 0; i < code.length; ++i)
    {
        status_led_set_state(true);

        // check bit value and sleep
        code.value &(LONG_BLINK << i) ? sleep_ms(LONG_DELAY_MS)
                                      : sleep_ms(SHORT_DELAY_MS);

        status_led_set_state(false);

        sleep_ms(BETWEEN_DELAY_MS);
    }
    // turn off between patterns
    status_led_set_state(false);
    sleep_ms(OFF_DELAY_MS);
}

// TODO: make this array with enum type as index
static BlinkCode getBlinkCode(const Type err)
{
    switch(err)
    {
    // long short short
    case Type::StartComms:
        return makeBlinkCode(LONG_BLINK, SHORT_BLINK, SHORT_BLINK);
    // short long short
    case Type::CmdError:
        return makeBlinkCode(SHORT_BLINK, LONG_BLINK, SHORT_BLINK);
    /*
    // short short long
        return makeBlinkCode(SHORT_BLINK, SHORT_BLINK, LONG_BLINK);
    // long long short
        return makeBlinkCode(LONG_BLINK, LONG_BLINK, SHORT_BLINK);
    */
    // short short short
    case Type::UnknownError:
        break;
    }
    // return unknow error to avoid gcc warning
    return makeBlinkCode(SHORT_BLINK, SHORT_BLINK, SHORT_BLINK);
}

void handleNotRecoverable(const Type err)
{
    // TODO: Put crash data into memory section that can be read using debugger
    // if we have crash data

    if(!status_led_init())
    {
        // endless cycle if no status led
        while(true)
            tight_loop_contents();
    }

    // get blink code for error
    const auto code = getBlinkCode(err);

    // infinite blink code
    while(true)
    {
        doBlinking(code);
    }
}

}; // namespace Ultramat::Errors
