add_library(version STATIC
    version.c
)

# version.h is generated into the build folder, see cmake/versioning.cmake
target_include_directories(version PUBLIC ${VERSION_INCLUDE_DIR})
target_link_libraries(version PRIVATE project_warnings)
add_dependencies(version version_header)
