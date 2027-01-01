#include "TM1637.hpp"

#include <atomic>
#include <string.h>

#include "Arduino.h"
#include "TM1637Display.h"

using std::atomic_bool;

static atomic_bool sevenSegmentReady{false};
static TM1637Display *display;
static uint8_t previous[4];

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

// Bits 0..6 correspond to segments A..G. Use lower-case shapes where clearer.
static uint8_t encodeASCII(uint8_t ch)
{
    static const uint8_t digits[] =
    {
        0x3f, // 0
        0x06, // 1
        0x5b, // 2
        0x4f, // 3
        0x66, // 4
        0x6d, // 5
        0x7d, // 6
        0x07, // 7
        0x7f, // 8
        0x6f  // 9
    };
    if(ch >= '0' && ch <= '9')
        return digits[ch - '0'];
    if(ch >= 'a' && ch <= 'z')
        ch -= 'a' - 'A';

    switch(ch)
    {
        case 'A': return 0x77;
        case 'B': return 0x7c;
        case 'C': return 0x39;
        case 'D': return 0x5e;
        case 'E': return 0x79;
        case 'F': return 0x71;
        case 'G': return 0x3d;
        case 'H': return 0x76;
        case 'I': return 0x06;
        case 'J': return 0x1e;
        case 'L': return 0x38;
        case 'N': return 0x54;
        case 'O': return 0x3f;
        case 'P': return 0x73;
        case 'Q': return 0x67;
        case 'R': return 0x50;
        case 'S': return 0x6d;
        case 'T': return 0x78;
        case 'U': return 0x3e;
        case 'Y': return 0x6e;
        case 'Z': return 0x5b;
        case '-': return SEG_G;
        case '_': return SEG_D;
        case '=': return SEG_G | SEG_D;
        case '.': return 0x80;
        case ' ': return 0x00; // Space character
        default:  return 0x00; // Unknown character, display as blank
    }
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

bool tm1637Update(const uint8_t *data, uint8_t length)
{
    if(!sevenSegmentReady || !data || length != sizeof(previous))
        return false;

    uint8_t segments[sizeof(previous)];
    for(uint8_t i = 0; i < length; ++i)
        segments[i] = encodeASCII(data[i]);

    if(memcmp(previous, segments, sizeof(previous)) != 0)
    {
        display->setSegments(segments, length);
        memcpy(previous, segments, sizeof(previous));
    }
    return true;
}

bool tm1637Clear(void)
{
    static const uint8_t blank[4] = {};
    return tm1637Update(blank, sizeof(blank));
}

bool isSevenSegmentReady(void)
{
    return sevenSegmentReady;
}
