#include "ARGB.hpp"

#include <atomic>

#include "FreeRTOS.h"
#include "task.h"

static std::atomic_bool argbReady{false};

bool argbUpdate(uint8_t *data, uint8_t length)
{
// TODO : Implement the update logic for the ARGB LEDs here
    return false;
}
bool argbClear(void)
{
// TODO : Implement the clear logic for the ARGB LEDs here
    return false;
}

void argbInit(void *pvParameters)
{
// TODO : Implement the initialization logic for the ARGB LEDs here


// TODO : Ceremony for ARGB LEDs
    argbReady.store(true);
    xTaskNotifyGive(static_cast<TaskHandle_t>(pvParameters));
    goto final;
final :
    vTaskDelete(NULL);
}

bool isARGBReady(void)
{
    return argbReady.load();
}