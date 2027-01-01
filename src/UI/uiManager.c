#include "uiManager.h"

#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>

#include "boardGPIO.h"
#include "TM1637.hpp"
#include "ARGB.hpp"

typedef struct
{
    int32_t id;
    const argbAnimation_t *animation;
    uint8_t priority;
} argbAnimationEntry_t;
static_assert(sizeof(rgbFrame_t) == 3 && ARGBNodeCount > 0 && ARGBNodeCount * 3 <= UINT8_MAX);
static argbAnimationEntry_t *argbEntries;
static uint32_t argbEntryCount;
static uint32_t argbEntryCapacity;
static int32_t nextARGBId = 0;
const static uint32_t initialARGBEntryCapacity = 10U;
static bool argbRestart; // Protected by uiMutex.
static _Atomic bool argbInitFailed;

#ifdef GPIO_ARGB
static constexpr uint32_t argbGPIO = GPIO_ARGB;
#else
static constexpr uint32_t argbGPIO = UINT32_MAX;
#endif

typedef struct
{
    int32_t id;
    sevenSegmentFrame_t *sevenSegmentFrame;
    uint8_t priority;
} sevenSegmentEntry_t;
static sevenSegmentEntry_t *sevenSegmentEntries;
static uint32_t sevenSegmentEntryCount;
static uint32_t sevenSegmentEntryCapacity;
static int32_t nextSevenSegmentId = 0;
const static uint32_t initialSevenSegmentEntryCapacity = 10U;
// Protected by uiMutex along with the winning entry.
static TickType_t sevenSegmentStartTime;

static SemaphoreHandle_t uiMutex;
static _Atomic uiManagerInitState_t uiInitState = UIManagerInitStateUninitialized;

static void uiARGBUpdate(void *pvParameters);
static void uiSevenSegmentUpdate(void *pvParameters);

typedef struct
{
    const tm1637Config_t *config;
    TaskHandle_t updateTask;
    _Atomic bool failed;
} tm1637TaskContext_t;

// The init task can outlive uiInit(). Unassigned CSV pins leave the display disabled.
#if defined(GPIO_TM1637CLK) && defined(GPIO_TM1637DIO)
static const tm1637Config_t tm1637Config = {
    .clk = GPIO_TM1637CLK,
    .dio = GPIO_TM1637DIO,
    .brightness = 5
};
static tm1637TaskContext_t tm1637Context = { .config = &tm1637Config };
#else
static tm1637TaskContext_t tm1637Context;
#endif

/**
 * @brief Initialize the strip, notify the update task even on failure, then exit.
 *
 * @param pvParameters Handle of the ARGB update task.
 */
static void startARGB(void *pvParameters)
{
    TaskHandle_t updateTask = pvParameters;
    argbInitFailed = !argbInit(argbGPIO, ARGBNodeCount);
    xTaskNotifyGive(updateTask);
    vTaskDelete(NULL);
}

static void startTM1637(void *pvParameters)
{
    tm1637TaskContext_t *context = pvParameters;
    // Wait until all tasks exist so cleanup can still cancel initialization.
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    context->failed = !tm1637Init(context->config);

    // Wake the consumer on failure too so it can exit.
    xTaskNotifyGive(context->updateTask);
    vTaskDelete(NULL);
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
    TaskHandle_t tm1637TaskHandle = NULL;

    uiMutex = xSemaphoreCreateMutex();
    if(uiMutex == NULL)
        goto cleanup;

    sevenSegmentEntries = malloc(sizeof(*sevenSegmentEntries) * initialSevenSegmentEntryCapacity);
    if(sevenSegmentEntries == NULL)
        goto cleanup;

    if(argbGPIO != UINT32_MAX)
    {
        argbEntries = malloc(sizeof(*argbEntries) * initialARGBEntryCapacity);
        if(argbEntries == NULL)
            goto cleanup;
    }

    result = UIManagerInitError;
    if(argbEntries != NULL &&
       xTaskCreate(uiARGBUpdate, "ARGB Task", 256, NULL, 1, &argbUpdateHandle) != pdPASS)
        goto cleanup;
    if(tm1637Context.config != NULL)
    {
        if(xTaskCreate(uiSevenSegmentUpdate, "Segment Task", 256, NULL, 1, &tm1637Context.updateTask) != pdPASS)
            goto cleanup;
        if(xTaskCreate(startTM1637, "TM1637 Init", 256, &tm1637Context, 1, &tm1637TaskHandle) != pdPASS)
            goto cleanup;
    }
    if(argbUpdateHandle != NULL &&
       xTaskCreate(startARGB, "ARGB Init", 256, argbUpdateHandle, 1, NULL) != pdPASS)
        goto cleanup;

    sevenSegmentEntryCapacity = initialSevenSegmentEntryCapacity;
    argbEntryCapacity = initialARGBEntryCapacity;
    uiInitState = UIManagerInitStateInitialized;
    if(tm1637TaskHandle != NULL)
        xTaskNotifyGive(tm1637TaskHandle);
    return UIManagerInitSuccess;

cleanup:
    if(tm1637TaskHandle != NULL)
        vTaskDelete(tm1637TaskHandle);
    if(tm1637Context.updateTask != NULL)
        vTaskDelete(tm1637Context.updateTask);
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

int32_t voteARGB(const argbAnimation_t *argbAnimation, uint8_t priority)
{
    if(uiInitState != UIManagerInitStateInitialized || argbGPIO == UINT32_MAX || argbInitFailed ||
       argbAnimation == NULL || argbAnimation->frames == NULL || argbAnimation->frameLength == 0)
        return -1;

    for(size_t i = 0; i < argbAnimation->frameLength; ++i)
    {
        if(argbAnimation->frames[i].durationMS < 0)
            return -1;
    }

    if(xSemaphoreTake(uiMutex, portMAX_DELAY) != pdTRUE)
        return -1;

    if(argbEntryCount == argbEntryCapacity)
    {
        const uint32_t capacity = argbEntryCapacity * UIManagerCapacityDoublingFactor;
        argbAnimationEntry_t *entries = realloc(argbEntries, sizeof(*entries) * capacity);
        if(entries == NULL)
        {
            xSemaphoreGive(uiMutex);
            return -1;
        }
        argbEntries = entries;
        argbEntryCapacity = capacity;
    }

    // Equal priorities keep their insertion order.
    uint32_t index = argbEntryCount;
    while(index > 0 && argbEntries[index - 1].priority < priority)
    {
        argbEntries[index] = argbEntries[index - 1];
        --index;
    }
    const int32_t id = nextARGBId++;
    argbEntries[index] = (argbAnimationEntry_t){
        .id = id,
        .animation = argbAnimation,
        .priority = priority
    };
    ++argbEntryCount;
    if(index == 0)
        argbRestart = true;
    xSemaphoreGive(uiMutex);
    return id;
}

/**
 * @brief Remove a vote and restart playback if the winning entry changed.
 *
 * @pre The caller holds uiMutex.
 * @param index Position in the priority-sorted ARGB entry array.
 */
static void removeARGBEntry(uint32_t index)
{
    --argbEntryCount;
    memmove(&argbEntries[index], &argbEntries[index + 1], (argbEntryCount - index) * sizeof(*argbEntries));
    if(index == 0)
        argbRestart = true;
}

bool unvoteARGB(int32_t id)
{
    if(uiInitState != UIManagerInitStateInitialized)
        return false;

    if (xSemaphoreTake(uiMutex, portMAX_DELAY) == pdTRUE)
    {
        for(uint32_t i = 0; i < argbEntryCount; i++)
        {
            if(argbEntries[i].id == id)
            {
                removeARGBEntry(i);
                xSemaphoreGive(uiMutex);
                return true;
            }
        }
        xSemaphoreGive(uiMutex);
        return false;
    }
    return false;
}

int32_t voteSevenSegment(sevenSegmentFrame_t *sevenSegmentFrame, uint8_t priority)
{
    if(sevenSegmentFrame == NULL || uiInitState != UIManagerInitStateInitialized ||
       tm1637Context.config == NULL || tm1637Context.failed)
        return -1;

    if (xSemaphoreTake(uiMutex, portMAX_DELAY) == pdTRUE)
    {
        if(sevenSegmentEntryCount >= sevenSegmentEntryCapacity)
        {
            sevenSegmentEntry_t *tmp = sevenSegmentEntries;
            sevenSegmentEntries = realloc(sevenSegmentEntries, sizeof(sevenSegmentEntry_t) * sevenSegmentEntryCapacity * UIManagerCapacityDoublingFactor);
            if(sevenSegmentEntries == NULL)
            {
                sevenSegmentEntries = tmp;
                xSemaphoreGive(uiMutex);
                return -1;
            }
            sevenSegmentEntryCapacity = sevenSegmentEntryCapacity * UIManagerCapacityDoublingFactor;
        }
        int32_t givenID = nextSevenSegmentId++;
        sevenSegmentEntries[sevenSegmentEntryCount].id = givenID;
        sevenSegmentEntries[sevenSegmentEntryCount].sevenSegmentFrame = sevenSegmentFrame;
        sevenSegmentEntries[sevenSegmentEntryCount].priority = priority;
        sevenSegmentEntryCount++;

        for(uint32_t i = sevenSegmentEntryCount - 1; i > 0; i--)
        {
            if(sevenSegmentEntries[i].priority > sevenSegmentEntries[i - 1].priority)
            {
                sevenSegmentEntry_t temp = sevenSegmentEntries[i];
                sevenSegmentEntries[i] = sevenSegmentEntries[i - 1];
                sevenSegmentEntries[i - 1] = temp;
            }
            else
            {
                break;
            }
        }
        if(sevenSegmentEntries[0].id == givenID)
            sevenSegmentStartTime = xTaskGetTickCount();

        xSemaphoreGive(uiMutex);
        return givenID;
    }
    return -1;
}

bool unvoteSevenSegment(int32_t id)
{
    if(uiInitState != UIManagerInitStateInitialized)
        return false;

    if (xSemaphoreTake(uiMutex, portMAX_DELAY) == pdTRUE)
    {
        for(uint32_t i = 0; i < sevenSegmentEntryCount; i++)
        {
            if(sevenSegmentEntries[i].id == id)
            {
                memmove(&sevenSegmentEntries[i], &sevenSegmentEntries[i + 1], (sevenSegmentEntryCount - i - 1) * sizeof(sevenSegmentEntry_t));
                sevenSegmentEntryCount--;
                if(i == 0 && sevenSegmentEntryCount > 0)
                    sevenSegmentStartTime = xTaskGetTickCount();
                xSemaphoreGive(uiMutex);
                return true;
            }
        }
        xSemaphoreGive(uiMutex);
        return false;
    }
    return false;
}

/**
 * @brief Advance the winning animation and copy its current RGB frame.
 *
 * Completed non-looping votes are removed before selecting the next frame.
 * @pre Called by the ARGB update task while holding uiMutex.
 * @param[out] pixels Buffer for ARGBNodeCount packed RGB triples.
 * @return True if a frame was copied, false if no votes remain.
 */
static bool copyARGBFrame(uint8_t *pixels)
{
    static size_t frameIndex;
    static TickType_t frameStartTime;
    const TickType_t now = xTaskGetTickCount();

    while(argbEntryCount > 0)
    {
        const argbAnimation_t *animation = argbEntries[0].animation;
        if(argbRestart)
        {
            frameIndex = 0;
            frameStartTime = now;
            argbRestart = false;
        }

        const argbFrame_t *frame = &animation->frames[frameIndex];
        const TickType_t duration = pdMS_TO_TICKS(frame->durationMS);
        if(frame->durationMS > 0 && now - frameStartTime >= duration)
        {
            if(++frameIndex == animation->frameLength)
            {
                if(!animation->loop)
                {
                    removeARGBEntry(0);
                    continue; // Display the next winner without a blank tick.
                }
                frameIndex = 0;
            }
            frameStartTime = now;
            frame = &animation->frames[frameIndex];
        }

        memcpy(pixels, frame->frames, sizeof(frame->frames));
        return true;
    }
    return false;
}

/**
 * @brief Refresh the strip at the configured rate, transmitting outside uiMutex.
 *
 * @param pvParameters Unused.
 */
static void uiARGBUpdate(void *pvParameters)
{
    (void)pvParameters;
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    if(!isARGBReady())
    {
        vTaskDelete(NULL);
        return;
    }

    const TickType_t period = configTICK_RATE_HZ / UIManagerARGBRefreshRate;
    TickType_t lastWakeTime = xTaskGetTickCount();
    while(1)
    {
        uint8_t pixels[ARGBNodeCount * sizeof(rgbFrame_t)];
        const bool locked = xSemaphoreTake(uiMutex, portMAX_DELAY) == pdTRUE;
        configASSERT(locked);
        if(locked)
        {
            const bool active = copyARGBFrame(pixels);
            xSemaphoreGive(uiMutex);
            if(active)
                argbUpdate(pixels, sizeof(pixels));
            else
                argbClear();
        }
        xTaskDelayUntil(&lastWakeTime, period);
    }
}

static void uiSevenSegmentUpdate(void *pvParameters)
{
    (void)pvParameters;
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    if(!isSevenSegmentReady())
    {
        vTaskDelete(NULL);
        return;
    }

    const TickType_t period = configTICK_RATE_HZ / UIManagerSevenSegmentRefreshRate;
    const TickType_t blinkPeriod = pdMS_TO_TICKS(UIManagerSevenSegmentBlinkPeriod);
    TickType_t lastWakeTime = xTaskGetTickCount();
    while(1)
    {
        const bool semaphoreTaken = (xSemaphoreTake(uiMutex, portMAX_DELAY) == pdTRUE);
        configASSERT(semaphoreTaken);
        if(semaphoreTaken)
        {
            sevenSegmentFrame_t frame = { .state = SEVEN_SEGMENT_OFF };
            const TickType_t startTime = sevenSegmentStartTime;
            if(sevenSegmentEntryCount > 0)
                frame = *sevenSegmentEntries[0].sevenSegmentFrame;

            xSemaphoreGive(uiMutex);

            const TickType_t elapsed = xTaskGetTickCount() - startTime;
            const bool visible = frame.state == SEVEN_SEGMENT_ON ||
                (frame.state == SEVEN_SEGMENT_BLINK && elapsed % blinkPeriod < blinkPeriod / 2);

            if(visible)
                tm1637Update(frame.value, sizeof(frame.value));
            else
                tm1637Clear();
        }

        xTaskDelayUntil(&lastWakeTime, period);
    }
}
