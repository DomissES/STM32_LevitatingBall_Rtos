# Adds the "format" (clang-format) and "tidy" (clang-tidy) targets. Both tools are
# optional and read their settings from .clang-format / .clang-tidy.

# Our own code only. Re-globbed on every build, so new files are picked up.
file(GLOB_RECURSE PROJECT_FILES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/source/*.c"
    "${CMAKE_SOURCE_DIR}/source/*.h"
)
list(FILTER PROJECT_FILES EXCLUDE REGEX "/source/(vendor|third_party)/")
set(PROJECT_SOURCES ${PROJECT_FILES})
list(FILTER PROJECT_SOURCES INCLUDE REGEX "\\.c$")

# The configuration files need version 19 or newer. The VS Code C/C++ extension
# bundles recent tools, so they are used when no versioned package is installed.
file(GLOB VSCODE_LLVM_DIRS
    "$ENV{HOME}/.vscode-server/extensions/ms-vscode.cpptools-*/LLVM/bin"
    "$ENV{HOME}/.vscode/extensions/ms-vscode.cpptools-*/LLVM/bin"
)
# NO_CACHE: the extension path changes with every extension update.
find_program(CLANG_FORMAT NAMES clang-format-20 clang-format-19 clang-format
    HINTS ${VSCODE_LLVM_DIRS} NO_CACHE)
find_program(CLANG_TIDY NAMES clang-tidy-20 clang-tidy-19 clang-tidy
    HINTS ${VSCODE_LLVM_DIRS} NO_CACHE)

if(CLANG_FORMAT)
    add_custom_target(format
        COMMAND ${CLANG_FORMAT} -i ${PROJECT_FILES}
        COMMENT "Formatting project code"
        VERBATIM
    )
else()
    message(STATUS "clang-format not found, target 'format' is not available")
endif()

if(CLANG_TIDY)
    add_custom_target(tidy
        COMMAND ${CLANG_TIDY} --quiet -p ${CMAKE_BINARY_DIR} ${PROJECT_SOURCES}
        COMMENT "Running clang-tidy"
        VERBATIM
    )
    add_dependencies(tidy version_header) # version.h has to exist
else()
    message(STATUS "clang-tidy not found, target 'tidy' is not available")
endif()
