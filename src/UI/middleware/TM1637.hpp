#pragma once

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

bool tm1637Update(uint8_t *data, uint8_t length);
bool tm1637Clear(void);
void tm1637Init(void *pvParameters);
void tm1637Ceremony(void *pvParameters);
bool isSevenSegmentReady(void);

#ifdef __cplusplus
}
#endif
