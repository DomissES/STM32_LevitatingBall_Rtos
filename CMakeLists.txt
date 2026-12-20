cmake_minimum_required(VERSION 3.25)

##########------------------------------------------------------##########
##########                   Project settings                   ##########
##########------------------------------------------------------##########
# Cross compiling: the toolchain file has to be set before project(). The presets
# set it, this default covers configuring without them (e.g. an IDE kit).
if(NOT CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/stm32-toolchain.cmake")
endif()

# The version is not set here, it comes from git tags (cmake/versioning.cmake).
project(LevitatingBall_Rtos LANGUAGES C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# Write GCC's own include paths to compile_commands.json: clang-tidy needs them to
# find the ARM standard library headers.
set(CMAKE_C_STANDARD_INCLUDE_DIRECTORIES ${CMAKE_C_IMPLICIT_INCLUDE_DIRECTORIES})

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# The CubeMX file adds its sources to a target named after the project, so the
# executable has to keep that name.
set(TARGET_MAIN ${CMAKE_PROJECT_NAME})
add_executable(${TARGET_MAIN})

##########------------------------------------------------------##########
##########              STM32CubeMX generated code              ##########
##########------------------------------------------------------##########
# Provides the "stm32cubemx" target: HAL/CMSIS include paths and defines.
# SYSTEM silences warnings coming from vendor headers in our own code.
add_subdirectory(source/vendor/cmake/stm32cubemx SYSTEM)

##########------------------------------------------------------##########
##########                       FreeRTOS                       ##########
##########------------------------------------------------------##########
# Based on source/third_party/free_rtos/examples/cmake_example.
# The kernel reads FreeRTOSConfig.h through the "freertos_config" target.
add_library(freertos_config INTERFACE)
target_include_directories(freertos_config SYSTEM INTERFACE source/rtos/config)

set(FREERTOS_PORT GCC_ARM_CM4F CACHE STRING "FreeRTOS port")
set(FREERTOS_HEAP 4 CACHE STRING "FreeRTOS heap implementation (1-5)")

# Provides the "freertos_kernel" static library.
add_subdirectory(source/third_party/free_rtos SYSTEM)

##########------------------------------------------------------##########
##########                     Project code                     ##########
##########------------------------------------------------------##########
include(cmake/versioning.cmake)
add_subdirectory(source)

# No PRIVATE/PUBLIC keyword here: the CubeMX file uses the plain signature on
# this target and CMake does not allow mixing the two.
#
# WHOLE_ARCHIVE: the linker normally skips archive members nobody asks for, so
# HAL callbacks and IRQ handlers defined in a static library would silently lose
# to the weak defaults. Unused code is still removed by --gc-sections.
target_link_libraries(${TARGET_MAIN} "$<LINK_LIBRARY:WHOLE_ARCHIVE,app,rtos>")

##########------------------------------------------------------##########
##########                    Build artifacts                   ##########
##########------------------------------------------------------##########
add_custom_command(TARGET ${TARGET_MAIN} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${TARGET_MAIN}> ${TARGET_MAIN}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${TARGET_MAIN}> ${TARGET_MAIN}.bin
    BYPRODUCTS ${TARGET_MAIN}.hex ${TARGET_MAIN}.bin
    VERBATIM
)

##########------------------------------------------------------##########
##########                    Developer tools                   ##########
##########------------------------------------------------------##########
include(cmake/doxygen.cmake)
include(cmake/clang-tools.cmake)
