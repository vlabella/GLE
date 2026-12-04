#
# -- CODATA constant generation via python scipy (normally off)
#
add_custom_target(generate_constants
    COMMAND ${CMAKE_COMMAND}
        -DGLE_SOURCE_DIR=${CMAKE_SOURCE_DIR}
        -P ${CMAKE_SOURCE_DIR}/../cmake/GenerateConstants.cmake
    COMMENT "Regenerating GLE constants using Python and SciPy"
    VERBATIM
)
if(GLE_REGENERATE_CONSTANTS)
    add_dependencies(gle generate_constants)
endif()
