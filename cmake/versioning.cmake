# Firmware version from git tags: tag a release as vMAJOR.MINOR.PATCH.
#
# The file is used in two ways:
#   - include()d by CMakeLists.txt: adds the "version_header" target, which
#   - runs it again as a script (cmake -P) on every build, so the version never
#     goes stale. version.h is rewritten only when its content changes.

# Sets GIT_DESCRIBE, GIT_HASH and VERSION_MAJOR/MINOR/PATCH in the caller.
function(get_version_from_git source_dir)
    set(GIT_DESCRIBE "v0.0.0-unknown")
    set(GIT_HASH "unknown")

    find_package(Git QUIET)
    if(Git_FOUND)
        execute_process(
            COMMAND ${GIT_EXECUTABLE} rev-parse --short=7 HEAD
            WORKING_DIRECTORY ${source_dir}
            OUTPUT_VARIABLE hash OUTPUT_STRIP_TRAILING_WHITESPACE
            RESULT_VARIABLE hash_result ERROR_QUIET
        )
        # v0.2.0, v0.2.0-5-gd65df0b (5 commits later), -dirty: uncommitted changes
        execute_process(
            COMMAND ${GIT_EXECUTABLE} describe --tags --dirty --match "v[0-9]*.[0-9]*.[0-9]*"
            WORKING_DIRECTORY ${source_dir}
            OUTPUT_VARIABLE describe OUTPUT_STRIP_TRAILING_WHITESPACE
            RESULT_VARIABLE describe_result ERROR_QUIET
        )
        if(hash_result EQUAL 0)
            set(GIT_HASH "${hash}")
            set(GIT_DESCRIBE "v0.0.0-g${hash}") # no tag yet
        endif()
        if(describe_result EQUAL 0)
            set(GIT_DESCRIBE "${describe}")
        endif()
    endif()

    string(REGEX MATCH "^v([0-9]+)\\.([0-9]+)\\.([0-9]+)" _ "${GIT_DESCRIBE}")
    set(VERSION_MAJOR "${CMAKE_MATCH_1}" PARENT_SCOPE)
    set(VERSION_MINOR "${CMAKE_MATCH_2}" PARENT_SCOPE)
    set(VERSION_PATCH "${CMAKE_MATCH_3}" PARENT_SCOPE)
    set(GIT_DESCRIBE "${GIT_DESCRIBE}" PARENT_SCOPE)
    set(GIT_HASH "${GIT_HASH}" PARENT_SCOPE)
endfunction()

if(CMAKE_SCRIPT_MODE_FILE)
    get_version_from_git("${SOURCE_DIR}")
    configure_file("${INPUT}" "${OUTPUT}" @ONLY)
    return()
endif()

get_version_from_git("${CMAKE_SOURCE_DIR}")
message(STATUS "Project version: ${GIT_DESCRIBE}")

set(VERSION_INCLUDE_DIR "${CMAKE_BINARY_DIR}/generated")
add_custom_target(version_header
    COMMAND ${CMAKE_COMMAND}
        -D SOURCE_DIR=${CMAKE_SOURCE_DIR}
        -D INPUT=${CMAKE_SOURCE_DIR}/source/version/version.h.in
        -D OUTPUT=${VERSION_INCLUDE_DIR}/version.h
        -P ${CMAKE_CURRENT_LIST_FILE}
    BYPRODUCTS ${VERSION_INCLUDE_DIR}/version.h
    COMMENT "Checking firmware version"
    VERBATIM
)
