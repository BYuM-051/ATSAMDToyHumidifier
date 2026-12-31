#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct
{
    uint32_t clk; // SAMD GPIO number (32 * port + bit)
    uint32_t dio;
    uint8_t brightness; // 0..7
} tm1637Config_t;

bool tm1637Init(const tm1637Config_t *config);
bool isSevenSegmentReady(void);

// Four ASCII bytes, without a terminator. Unsupported characters are blank.
// Success indicates a valid request, not a hardware ACK.
bool tm1637Update(const uint8_t *data, uint8_t length);
bool tm1637Clear(void);

#ifdef __cplusplus
}
#endif
