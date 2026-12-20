# Compiler, MCU flags and linker flags all come from the file CubeMX generated.
include("${CMAKE_CURRENT_LIST_DIR}/../source/vendor/cmake/gcc-arm-none-eabi.cmake")

# That file expects source/vendor/ to be the CMake source root, so it looks for
# the linker script in ${CMAKE_SOURCE_DIR}. Here the root is two levels higher.
string(REPLACE "${CMAKE_SOURCE_DIR}/" "${CMAKE_SOURCE_DIR}/source/vendor/"
    CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS}")

# CMake defines WHOLE_ARCHIVE only for desktop platforms, not for bare metal.
set(CMAKE_C_LINK_LIBRARY_USING_WHOLE_ARCHIVE_SUPPORTED TRUE)
set(CMAKE_C_LINK_LIBRARY_USING_WHOLE_ARCHIVE
    "-Wl,--whole-archive" "<LINK_ITEM>" "-Wl,--no-whole-archive")
