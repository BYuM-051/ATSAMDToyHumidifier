#include "ARGB.hpp"

#include <atomic>

#include "Arduino.h"
#include "Adafruit_NeoPixel.h"

#include "boardSettings.h"

using std::atomic_bool;

static atomic_bool argbReady{false};
static Adafruit_NeoPixel *strip;

/**
 * @brief Find the Arduino pin for a SAMD GPIO number.
 *
 * @param gpio GPIO number encoded as 32 * port + bit.
 * @return Arduino pin index, or -1 if the board has no matching pin.
 */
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

bool argbUpdate(const uint8_t *data, uint8_t length)
{
    if(!argbReady || !data || length != strip->numPixels() * 3U)
        return false;

    // Compare logical RGB values. NeoPixel owns the GRB wire order.
    bool changed = false;
    for(uint16_t i = 0; i < strip->numPixels(); ++i)
    {
        const uint8_t *pixel = data + i * 3U;
        const uint32_t color = Adafruit_NeoPixel::Color(pixel[0], pixel[1], pixel[2]);
        if(strip->getPixelColor(i) != color)
        {
            strip->setPixelColor(i, color);
            changed = true;
        }
    }
    if(changed)
        strip->show();
    return true;
}

bool argbClear(void)
{
    if(!argbReady)
        return false;

    for(uint16_t i = 0; i < strip->numPixels(); ++i)
    {
        if(strip->getPixelColor(i) != 0)
        {
            strip->clear();
            strip->show();
            break;
        }
    }
    return true;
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
