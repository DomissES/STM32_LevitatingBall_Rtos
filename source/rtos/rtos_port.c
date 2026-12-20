/**
 * @file  rtos_port.c
 * @brief Glue between FreeRTOS, the STM32 HAL and newlib.
 */

#include "FreeRTOS.h"
#include "stm32f4xx_hal.h"
#include "task.h"

#include <malloc.h> /* __malloc_lock(), __malloc_unlock() */

/* Implemented in the FreeRTOS port (port.c), not declared in its headers. */
extern void xPortSysTickHandler(void);

/**
 * @brief SysTick drives both the HAL tick (HAL_GetTick, HAL_Delay, timeouts)
 *        and the FreeRTOS tick, once the scheduler runs. Both run at 1 kHz.
 */
// NOLINTNEXTLINE(misc-use-internal-linkage): called from the vector table
void SysTick_Handler(void)
{
    HAL_IncTick();
    if(xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
    {
        xPortSysTickHandler();
    }
}

/**
 * @brief newlib calls this around malloc()/free(), also inside printf() etc.
 *
 * Before the scheduler starts there is only one thread, so no lock is needed.
 * Using the kernel then would mask interrupts until the scheduler starts.
 * Never call malloc() from an interrupt.
 */
void __malloc_lock(struct _reent *reent) // NOLINT(bugprone-reserved-identifier): newlib API
{
    (void)reent;
    if(xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
    {
        vTaskSuspendAll();
    }
}

/** @brief Counterpart of __malloc_lock(). */
void __malloc_unlock(struct _reent *reent) // NOLINT(bugprone-reserved-identifier): newlib API
{
    (void)reent;
    if(xTaskGetSchedulerState() != taskSCHEDULER_NOT_STARTED)
    {
        (void)xTaskResumeAll();
    }
}

/** @brief A task overflowed its stack (configCHECK_FOR_STACK_OVERFLOW). */
// NOLINTNEXTLINE(readability-non-const-parameter): signature given by FreeRTOS
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    (void)pcTaskName;
    configASSERT(0);
}

/** @brief pvPortMalloc() ran out of FreeRTOS heap (configTOTAL_HEAP_SIZE). */
void vApplicationMallocFailedHook(void)
{
    configASSERT(0);
}
