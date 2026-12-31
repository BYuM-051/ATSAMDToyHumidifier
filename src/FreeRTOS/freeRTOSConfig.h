#pragma once

#define configENABLE_MPU            0
#define configTICK_TYPE_WIDTH_IN_BITS TICK_TYPE_WIDTH_32_BITS
#define configMINIMAL_STACK_SIZE    128U  /* Idle task, in 32-bit words */
#define configUSE_IDLE_HOOK         0
#define configUSE_TICK_HOOK         0

#define configSUPPORT_STATIC_ALLOCATION    1
#define configKERNEL_PROVIDED_STATIC_MEMORY 1
#define configSUPPORT_DYNAMIC_ALLOCATION   1
#define configTOTAL_HEAP_SIZE       (8U * 1024U)

/* Shared with the Arduino millisecond clock via sysTickHook(). */
#define configCPU_CLOCK_HZ          48000000UL
#define configTICK_RATE_HZ          1000
#define configMAX_PRIORITIES        5
#define configUSE_PREEMPTION        1
#define configUSE_MUTEXES           1

#define SysTick_Handler xPortSysTickHandler

// NOTE : enabled FreeRTOS API functions
#define INCLUDE_xTaskGetSchedulerState      1
#define INCLUDE_vTaskDelay                  1
#define INCLUDE_xTaskDelayUntil             1
#define INCLUDE_vTaskDelete                 1
#define INCLUDE_vTaskSuspend                1
#define INCLUDE_uxTaskGetStackHighWaterMark 1
#define INCLUDE_vTaskPrioritySet            1
#define INCLUDE_uxTaskPriorityGet           1
#define INCLUDE_eTaskGetState               1

#define configASSERT(x) if((x) == 0) { taskDISABLE_INTERRUPTS(); for(;;); }