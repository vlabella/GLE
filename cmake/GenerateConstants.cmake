#
# -- CODATA constant generation via Python/SciPy
#
find_package(Python3 REQUIRED COMPONENTS Interpreter)

execute_process(
    COMMAND ${Python3_EXECUTABLE} constants.py
    WORKING_DIRECTORY ${GLE_SOURCE_DIR}/scripts
    RESULT_VARIABLE GENERATE_RESULT
)

if(NOT GENERATE_RESULT EQUAL 0)
    message(FATAL_ERROR
        "Failed to generate GLE constants. "
        "Python 3 and SciPy are required."
    )
endif()