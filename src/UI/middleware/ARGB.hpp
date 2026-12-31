#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

bool argbUpdate(uint8_t *data, uint8_t length);
bool argbClear(void);
void argbInit(void *pvParameters);
bool isARGBReady(void);

#ifdef __cplusplus
}
#endif