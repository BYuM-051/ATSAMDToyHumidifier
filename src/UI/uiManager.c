#include "uiManager.h"

#include <stdlib.h>
#include <stdatomic.h>

#include "TM1637.hpp"
#include "ARGB.hpp"

typedef struct
{
    int32_t id;
    argbAnimation_t *animations;
    uint8_t priority;
} argbAnimationEntry_t;
static argbAnimationEntry_t *argbEntries;
static uint32_t argbEntryCapacity;
const static uint32_t initialARGBEntryCapacity = 10;
typedef struct
{
    int32_t id;
    sevenSegmentFrame_t *sevenSegmentFrame;
    uint8_t priority;
} sevenSegmentEntry_t;
static sevenSegmentEntry_t *sevenSegmentEntries;
static uint32_t sevenSegmentEntryCapacity;
const static uint32_t initialSevenSegmentEntryCapacity = 10;

static SemaphoreHandle_t uiMutex;
static _Atomic uiManagerInitState_t uiInitState = UIManagerInitStateUninitialized;

static void uiARGBUpdate(void *pvParameters);
static void uiSevenSegmentUpdate(void *pvParameters);

// Keep the first peripheral task alive and idle until the last creation succeeds.
static void startTM1637(void *uiTaskHandle)
{
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    tm1637Init(uiTaskHandle);
}

uiManagerInitResult_t uiInit(void)
{
    // Single-core SAMD21: claim initialization before another task can enter.
    taskENTER_CRITICAL();
    uiManagerInitState_t previous = uiInitState;
    if(previous == UIManagerInitStateUninitialized)
        uiInitState = UIManagerInitStateInitializing;
    taskEXIT_CRITICAL();

    switch(previous)
    {
        case UIManagerInitStateUninitialized:
            break;
        case UIManagerInitStateInitializing:
            return UIManagerInitBusy;
        case UIManagerInitStateInitialized:
            return UIManagerInitAlreadyInitialized;
        case UIManagerInitStateError:
        default:
            return UIManagerInitError;
    }

    uiManagerInitResult_t result = UIManagerInitOutOfMemory;
    TaskHandle_t argbUpdateHandle = NULL;
    TaskHandle_t segmentUpdateHandle = NULL;
    TaskHandle_t tm1637TaskHandle = NULL;

    uiMutex = xSemaphoreCreateMutex();
    if(uiMutex == NULL)
        goto cleanup;

    sevenSegmentEntries = malloc(sizeof(*sevenSegmentEntries) * initialSevenSegmentEntryCapacity);
    if(sevenSegmentEntries == NULL)
        goto cleanup;

    argbEntries = malloc(sizeof(*argbEntries) * initialARGBEntryCapacity);
    if(argbEntries == NULL)
        goto cleanup;

    // Each peripheral notifies its own update task when ready.
    result = UIManagerInitError;
    if(xTaskCreate(uiARGBUpdate, "ARGB Task", 256, NULL, 1, &argbUpdateHandle) != pdPASS)
        goto cleanup;
    if(xTaskCreate(uiSevenSegmentUpdate, "Segment Task", 256, NULL, 1, &segmentUpdateHandle) != pdPASS)
        goto cleanup;
    if(xTaskCreate(startTM1637, "TM1637 Init", 256, segmentUpdateHandle, 1, &tm1637TaskHandle) != pdPASS)
        goto cleanup;
    if(xTaskCreate(argbInit, "ARGB Init", 256, argbUpdateHandle, 1, NULL) != pdPASS)
        goto cleanup;

    sevenSegmentEntryCapacity = initialSevenSegmentEntryCapacity;
    argbEntryCapacity = initialARGBEntryCapacity;
    uiInitState = UIManagerInitStateInitialized;
    xTaskNotifyGive(tm1637TaskHandle);
    return UIManagerInitSuccess;

cleanup:
    if(tm1637TaskHandle != NULL)
        vTaskDelete(tm1637TaskHandle);
    if(segmentUpdateHandle != NULL)
        vTaskDelete(segmentUpdateHandle);
    if(argbUpdateHandle != NULL)
        vTaskDelete(argbUpdateHandle);

    free(argbEntries);
    argbEntries = NULL;
    free(sevenSegmentEntries);
    sevenSegmentEntries = NULL;
    if(uiMutex != NULL)
    {
        vSemaphoreDelete(uiMutex);
        uiMutex = NULL;
    }

    uiInitState = UIManagerInitStateError;
    return result;
}

uiManagerInitState_t getUIManagerInitState(void)
{
    return uiInitState;
}

static void uiARGBUpdate(void *pvParameters)
{
    (void)pvParameters;
    while(isARGBReady() == false)
    {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    }

    const TickType_t period = configTICK_RATE_HZ / UIManagerARGBRefreshRate;
    TickType_t lastWakeTime = xTaskGetTickCount();
    while(1)
    {
        // TODO : Implement UI task logic for ARGB
        xTaskDelayUntil(&lastWakeTime, period);
    }
}

static void uiSevenSegmentUpdate(void *pvParameters)
{
    (void)pvParameters;
    while(isSevenSegmentReady() == false)
    {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    }

    const TickType_t period = configTICK_RATE_HZ / UIManagerSevenSegmentRefreshRate;
    TickType_t lastWakeTime = xTaskGetTickCount();
    while(1)
    {
        xTaskDelayUntil(&lastWakeTime, period);
    }
}
