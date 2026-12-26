#include "Arduino.h"

#include "FreeRTOS.h"
#include "task.h"
#include "assert.h"

extern void app_main(void *pvParameters);

void setup() 
{
    if(xTaskCreate(app_main, "app_main", configMINIMAL_STACK_SIZE, NULL, 1, NULL) == pdPASS)
    {
        vTaskStartScheduler();
    }
// NOTE : Should never reach here as the scheduler takes over.
    assert(false); // Should never reach here as the scheduler takes over.
}
void loop() 
{
// NOTE : Nothing to do here. because the FreeRTOS scheduler takes over.
}
