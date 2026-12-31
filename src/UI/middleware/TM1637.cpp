#include "TM1637.hpp"

#include <atomic>
#include <Arduino.h>
#include <TM1637Display.h>

using std::atomic_bool;

static atomic_bool sevenSegmentReady{false};
static TM1637Display *display;

static int32_t toArduinoPin(uint32_t gpio)
{
    const uint32_t count = PINS_COUNT;
    for(uint32_t i = 0; i < count && i <= UINT8_MAX; ++i)
    {
        const auto &pin = g_APinDescription[i];
        if(pin.ulPort != NOT_A_PORT && pin.ulPort == gpio / 32 && pin.ulPin == gpio % 32)
            return i;
    }
    return -1;
}

bool tm1637Init(const tm1637Config_t *config)
{
    if(!config || sevenSegmentReady || config->brightness > 7 || config->clk == config->dio)
        return false;

    const int32_t clk = toArduinoPin(config->clk);
    const int32_t dio = toArduinoPin(config->dio);
    if(clk < 0 || dio < 0)
        return false;

    // Construct only after pin resolution. A shorter bit delay fits the 10 ms refresh period.
    static TM1637Display device(clk, dio, 10);
    display = &device;
    display->setBrightness(config->brightness);
    display->clear();
    sevenSegmentReady = true;
    return true;
}

bool tm1637Update(uint8_t *data, uint8_t length)
{
    return true;
}
bool tm1637Clear(void)
{
    return tm1637Update(nullptr, 0);
}

bool isSevenSegmentReady(void)
{
    return sevenSegmentReady;
}
