#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize the NeoPixel strip and turn off all LEDs.
 *
 * @param gpio SAMD GPIO number encoded as 32 * port + bit.
 * @param count Number of RGB LEDs, from 1 to 85.
 * @return True on first successful initialization, false otherwise.
 */
bool argbInit(uint32_t gpio, uint8_t count);

/**
 * @brief Check whether the strip is ready for updates.
 *
 * @return True after successful initialization.
 */
bool isARGBReady(void);

/**
 * @brief Display one RGB frame, skipping transmission if the colors are unchanged.
 *
 * @param data Packed red, green and blue bytes in LED order.
 * @param length Frame size in bytes, exactly three times the LED count.
 * @return False if the strip is uninitialized or the frame is invalid.
 */
bool argbUpdate(const uint8_t *data, uint8_t length);

/**
 * @brief Turn off all LEDs without retransmitting an already blank frame.
 *
 * @return True if the strip is initialized.
 */
bool argbClear(void);

#ifdef __cplusplus
}
#endif