# Adds the "docs" target. Doxygen is optional: without it only docs are missing.
find_package(Doxygen OPTIONAL_COMPONENTS dot)

if(NOT Doxygen_FOUND)
    message(STATUS "Doxygen not found, target 'docs' is not available")
    return()
endif()

# Every DOXYGEN_<OPTION> below sets <OPTION> in the generated Doxyfile.
# HAVE_DOT is set automatically when Graphviz is installed.
set(DOXYGEN_PROJECT_NUMBER "${GIT_DESCRIBE}") # refreshed when CMake configures
set(DOXYGEN_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/docs")
set(DOXYGEN_OPTIMIZE_OUTPUT_FOR_C YES)
set(DOXYGEN_EXTRACT_ALL YES)
set(DOXYGEN_EXTRACT_STATIC YES)
set(DOXYGEN_SOURCE_BROWSER YES)
set(DOXYGEN_CALL_GRAPH YES)
set(DOXYGEN_GENERATE_LATEX NO)
set(DOXYGEN_EXCLUDE
    "${CMAKE_SOURCE_DIR}/source/vendor"
    "${CMAKE_SOURCE_DIR}/source/third_party"
)

doxygen_add_docs(docs "${CMAKE_SOURCE_DIR}/source" COMMENT "Generating documentation")
