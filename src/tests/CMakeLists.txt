#
# -- GLE regression tests
#
set(GLE_TOP     ${CMAKE_BINARY_DIR}$<$<PLATFORM_ID:Windows>:/gle>)
set(GLE_BIN_DIR ${CMAKE_BINARY_DIR}/gle$<$<PLATFORM_ID:Windows>:$<IF:$<CONFIG:debug>,/Debug,/Release>>)
set(GLE         gle$<$<CONFIG:Debug>:d>)

add_test(
    NAME basic_math
    COMMAND $<TARGET_FILE:gle> "${CMAKE_CURRENT_SOURCE_DIR}/basic_math.gle"
)

set_tests_properties(
    basic_math
    PROPERTIES
        TIMEOUT 10
        ENVIRONMENT "GLE_TOP=${GLE_TOP};GLE_BIN_DIR=${GLE_BIN_DIR}"
)