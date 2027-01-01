#include "ARGB.hpp"

#include <atomic>

#include "Arduino.h"
#include "Adafruit_NeoPixel.h"

#include "boardSettings.h"

using std::atomic_bool;

static atomic_bool argbReady{false};
static Adafruit_NeoPixel *strip;

static int16_t toArduinoPin(uint32_t gpio)
{
    const uint32_t count = PINS_COUNT;
    for(uint32_t i = 0; i < count; ++i)
    {
        const auto &pin = g_APinDescription[i];
        if(pin.ulPort != NOT_A_PORT && pin.ulPort == gpio / 32 && pin.ulPin == gpio % 32)
            return i;
    }
    return -1;
}

bool argbUpdate(uint8_t *data, uint8_t length)
{
// TODO : Implement the update logic for the ARGB LEDs here
    return false;
}
bool argbClear(void)
{
// TODO : Implement the clear logic for the ARGB LEDs here
    return false;
}

bool argbInit(uint32_t gpio, uint8_t count)
{
    if(argbReady || count == 0 || count > UINT8_MAX / 3U)
        return false;

    const int16_t pin = toArduinoPin(gpio);
    if(pin < 0)
        return false;

    static Adafruit_NeoPixel device(count, pin, ARGBColorOrder | ARGBSignalRate);
    if(device.numPixels() != count || !device.begin())
        return false;

    strip = &device;
    strip->clear();
    strip->show();
    argbReady = true;
    return true;
}

bool isARGBReady(void)
{
    return argbReady;
}
