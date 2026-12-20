# Glue between FreeRTOS, the HAL and newlib.
add_library(rtos STATIC
    rtos_port.c
)

target_link_libraries(rtos
    PUBLIC
        freertos_kernel
    PRIVATE
        stm32cubemx
        project_warnings
)
