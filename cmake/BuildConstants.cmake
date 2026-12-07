#
# -- CODATA constant generation using Python and SciPy
#
find_package(Python3 QUIET COMPONENTS Interpreter)

add_custom_target(generate_constants
    COMMAND "${Python3_EXECUTABLE}" constants.py
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}/../scripts"
    COMMENT "Regenerating GLE constants using Python and SciPy"
    VERBATIM
)

if(REGENERATE_CONSTANTS)
    add_dependencies(gle generate_constants)
endif()