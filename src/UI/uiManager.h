#pragma once

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "semphr.h"

#include "boardSettings.h"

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
    uint8_t value[4]; // Four ASCII characters, no terminator required
    sevenSegmentState_t state;
} sevenSegmentFrame_t;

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
    const argbFrame_t *frames;
    size_t frameLength;
    bool loop; // Otherwise removed after the last timed frame.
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

#define UIManagerCapacityDoublingFactor 2

#define UIManagerSevenSegmentBlinkPeriod 300 // Blink period in milliseconds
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

/**
 * @brief Set the state of a seven-segment display.
 *
 * @param sevenSegmentEntry Keep the frame alive until unvoteSevenSegment().
 * @param priority Higher values take precedence. Ties keep insertion order.
 * @return int32_t Returns its id on success, or a negative error code on failure.
 */
int32_t voteSevenSegment(sevenSegmentFrame_t *sevenSegmentEntry, uint8_t priority);

/**
 * @brief Unset the state of a seven-segment display.
 *
 * @param id The ID of the display to unset.
 * @return bool Returns true on success, or false on failure.
 */
bool unvoteSevenSegment(int32_t id);

/**
 * @brief Vote for an ARGB animation with a given priority.
 *
 * @param argbAnimation Pointer to the ARGB animation.
 * @param priority The priority of the animation.
 * @return int32_t Returns its id on success, or a negative error code on failure.
 */
int32_t voteARGB(const argbAnimation_t *argbAnimation, uint8_t priority);

/**
 * @brief Unset an ARGB animation.
 *
 * @param id The ID of the animation to unset.
 * @return bool Returns true on success, or false on failure.
 */
bool unvoteARGB(int32_t id);

#ifdef __cplusplus
}
#endif