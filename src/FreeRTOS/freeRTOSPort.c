#include "FreeRTOS.h"
#include "task.h"

extern void xPortSysTickHandler(void);

int sysTickHook(void)
{
    if(xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
    {
        xPortSysTickHandler();
    }
    return 0;
}