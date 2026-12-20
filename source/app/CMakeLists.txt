add_library(app STATIC
    app.c
)

target_include_directories(app PUBLIC .)

target_link_libraries(app
    PUBLIC
        stm32cubemx # HAL headers and defines
        version
        freertos_kernel
    PRIVATE
        project_warnings
)
