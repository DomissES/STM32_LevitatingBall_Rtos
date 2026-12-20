# Warnings for our own code only, CubeMX code keeps its own flags.
add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE -Wall -Wextra -Wshadow)

# One static library per folder.
add_subdirectory(version)
add_subdirectory(rtos)
add_subdirectory(app)
