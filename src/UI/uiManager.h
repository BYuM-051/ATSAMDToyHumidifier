#pragma once

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "semphr.h"

typedef enum
{
    SEVEN_SEGMENT_OFF = 0,
    SEVEN_SEGMENT_ON,
    SEVEN_SEGMENT_BLINK,
    SEVEN_SEGMENT_ERROR,
    SEVEN_SEGMENT_STATE_COUNT
} sevenSegmentState_t;

typedef struct
{
    uint8_t value[4];
    sevenSegmentState_t state;
} sevenSegmentFrame_t;

#define ARGBNodeCount 16

typedef struct
{
    uint8_t red;
    uint8_t green;
    uint8_t blue;
} rgbFrame_t;
typedef struct
{
    rgbFrame_t frames[ARGBNodeCount];
    int32_t durationMS; // Duration of the frame in milliseconds (0 for infinite)
} argbFrame_t;
typedef struct
{
    argbFrame_t *frames;
    size_t frameLength;
} argbAnimation_t;

typedef enum
{
    UIManagerInitSuccess,
    UIManagerInitOutOfMemory,
    UIManagerInitInvalidParameter,
    UIManagerInitBusy,
    UIManagerInitError,
    UIManagerInitAlreadyInitialized
} uiManagerInitResult_t;

typedef enum
{
    UIManagerInitStateUninitialized,
    UIManagerInitStateInitializing,
    UIManagerInitStateInitialized,
    UIManagerInitStateError
} uiManagerInitState_t;

#define UIManagerSevenSegmentRefreshRate 100 // Refresh rate in fps
#define UIManagerARGBRefreshRate 100 // Refresh rate in fps for the ARGB LEDs

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Initialize the UI manager.
 *
 * @return uiManagerInitResult_t Returns the result of the initialization attempt.
 */
uiManagerInitResult_t uiInit(void);

uiManagerInitState_t getUIManagerInitState(void);

#ifdef __cplusplus
}
#endif