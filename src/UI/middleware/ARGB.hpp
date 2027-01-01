#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

bool argbInit(uint32_t gpio, uint8_t count);

bool isARGBReady(void);

bool argbUpdate(const uint8_t *data, uint8_t length);

bool argbClear(void);

#ifdef __cplusplus
}
#endif