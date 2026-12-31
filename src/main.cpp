#include "FreeRTOS.h"
#include "task.h"
#include "assert.h"

#include "uiManager.h"

void app_main(void *pvParameters)
{
// TODO : Initialize UART logging if enabled


// TODO : Initialize Board GPIO

// Initialize UI Manager
    const uiManagerInitResult_t result = uiInit();
    assert(result == UIManagerInitSuccess || result == UIManagerInitAlreadyInitialized);
    (void)result;

    vTaskDelete(NULL);
}