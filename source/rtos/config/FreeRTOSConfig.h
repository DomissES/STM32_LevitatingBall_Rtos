/**
 * @file  FreeRTOSConfig.h
 * @brief FreeRTOS configuration for STM32F407 (Cortex-M4F, 168 MHz).
 *
 * Based on source/third_party/free_rtos/examples/template_configuration.
 * All options: https://www.freertos.org/a00110.html
 */

#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#ifndef __ASSEMBLER__
    #include <stdint.h>
extern uint32_t SystemCoreClock; /* CMSIS, set by SystemClock_Config() */
#endif

/******************************************************************************/
/* Scheduler                                                                  */
/******************************************************************************/
#define configCPU_CLOCK_HZ                           (SystemCoreClock)
#define configTICK_RATE_HZ                           1000 /* must stay 1 kHz, SysTick also drives HAL_GetTick() */
#define configUSE_PREEMPTION                         1
#define configUSE_TIME_SLICING                       1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION      1
#define configUSE_TICKLESS_IDLE                      0
#define configMAX_PRIORITIES                         7
#define configMINIMAL_STACK_SIZE                     128 /* in words */
#define configMAX_TASK_NAME_LEN                      16
#define configTICK_TYPE_WIDTH_IN_BITS                TICK_TYPE_WIDTH_32_BITS
#define configIDLE_SHOULD_YIELD                      1
#define configTASK_NOTIFICATION_ARRAY_ENTRIES        1
#define configQUEUE_REGISTRY_SIZE                    8 /* object names visible in the debugger */
#define configENABLE_BACKWARD_COMPATIBILITY          0
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS      0
#define configUSE_MINI_LIST_ITEM                     1
#define configSTACK_DEPTH_TYPE                       uint32_t
#define configMESSAGE_BUFFER_LENGTH_TYPE             size_t
#define configHEAP_CLEAR_MEMORY_ON_FREE              1
#define configRECORD_STACK_HIGH_ADDRESS              1

/* Gives every task its own newlib state (errno, strtok, stdio buffers, ...).
 * malloc() locking is in rtos_port.c. */
#define configUSE_NEWLIB_REENTRANT                   1

/******************************************************************************/
/* Software timers, event groups, stream buffers                              */
/******************************************************************************/
#define configUSE_TIMERS                             1
#define configTIMER_TASK_PRIORITY                    (configMAX_PRIORITIES - 1)
#define configTIMER_TASK_STACK_DEPTH                 (configMINIMAL_STACK_SIZE * 2)
#define configTIMER_QUEUE_LENGTH                     10
#define configUSE_EVENT_GROUPS                       1
#define configUSE_STREAM_BUFFERS                     1

/******************************************************************************/
/* Memory                                                                     */
/******************************************************************************/
#define configSUPPORT_STATIC_ALLOCATION              1
#define configSUPPORT_DYNAMIC_ALLOCATION             1
#define configKERNEL_PROVIDED_STATIC_MEMORY          1           /* idle/timer task memory */
#define configTOTAL_HEAP_SIZE                        (32 * 1024) /* heap_4, separate from the newlib heap */
#define configAPPLICATION_ALLOCATED_HEAP             0

/******************************************************************************/
/* Interrupt priorities                                                       */
/******************************************************************************/
/* STM32F4: 4 priority bits, NVIC_PRIORITYGROUP_4 (set by HAL_Init()).
 * ISRs calling ...FromISR() functions need a priority between
 * LIBRARY_MAX_SYSCALL (5) and LIBRARY_LOWEST (15). Priorities 0-4 are never
 * masked by the kernel, but must not call FreeRTOS functions. */
#define configPRIO_BITS                              4
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY      15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5

#define configKERNEL_INTERRUPT_PRIORITY              (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))
#define configMAX_SYSCALL_INTERRUPT_PRIORITY (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

/******************************************************************************/
/* Hooks and debugging                                                        */
/******************************************************************************/
#define configUSE_IDLE_HOOK                  0
#define configUSE_TICK_HOOK                  0
#define configUSE_MALLOC_FAILED_HOOK         1
#define configUSE_DAEMON_TASK_STARTUP_HOOK   0
#define configCHECK_FOR_STACK_OVERFLOW       2
#define configGENERATE_RUN_TIME_STATS        0
#define configUSE_TRACE_FACILITY             1
#define configUSE_STATS_FORMATTING_FUNCTIONS 0
#define configUSE_CO_ROUTINES                0

/* Stops at the failing line with the debugger attached. */
#define configASSERT(x)                                                                                                \
    if((x) == 0)                                                                                                       \
    {                                                                                                                  \
        taskDISABLE_INTERRUPTS();                                                                                      \
        for(;;)                                                                                                        \
            ;                                                                                                          \
    }

/* Checks that the vector table really points to the kernel handlers. */
#define configCHECK_HANDLER_INSTALLATION    1

/******************************************************************************/
/* Optional features and API functions                                        */
/******************************************************************************/
#define configUSE_TASK_NOTIFICATIONS        1
#define configUSE_MUTEXES                   1
#define configUSE_RECURSIVE_MUTEXES         1
#define configUSE_COUNTING_SEMAPHORES       1
#define configUSE_QUEUE_SETS                0
#define configUSE_APPLICATION_TASK_TAG      0
#define INCLUDE_vTaskPrioritySet            1
#define INCLUDE_uxTaskPriorityGet           1
#define INCLUDE_vTaskDelete                 1
#define INCLUDE_vTaskSuspend                1
#define INCLUDE_xTaskDelayUntil             1
#define INCLUDE_vTaskDelay                  1
#define INCLUDE_xTaskGetSchedulerState      1 /* needed by rtos_port.c */
#define INCLUDE_xTaskGetCurrentTaskHandle   1
#define INCLUDE_uxTaskGetStackHighWaterMark 1
#define INCLUDE_xTaskGetIdleTaskHandle      0
#define INCLUDE_eTaskGetState               1
#define INCLUDE_xTimerPendFunctionCall      0
#define INCLUDE_xTaskAbortDelay             0
#define INCLUDE_xTaskGetHandle              0
#define INCLUDE_xTaskResumeFromISR          1

/******************************************************************************/
/* Cortex-M exception handlers                                                */
/******************************************************************************/
/* The port provides SVC and PendSV under the CMSIS names used by the vector
 * table. SysTick is shared with the HAL, see SysTick_Handler() in rtos_port.c. */
#define vPortSVCHandler                     SVC_Handler
#define xPortPendSVHandler                  PendSV_Handler

#endif /* FREERTOS_CONFIG_H */
