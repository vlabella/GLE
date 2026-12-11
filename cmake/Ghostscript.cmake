#
# -- Ghostscript/GhostPDL library support
#
set(HAVE_GHOSTSCRIPT_LIBRARY FALSE)
set(GHOSTPDL_VERSION "")
set(GHOSTSCRIPT_VERSION "")
set(GHOSTPDL_INCLUDE_DIRS "")

if(WITH_GHOSTSCRIPT_LIBRARY)
    #
    # -- Locate Ghostscript API headers
    #
    find_path(GDIR1 iapi.h
        PATHS ${GHOSTPDL_ROOT}
        PATH_SUFFIXES psi base devices ghostscript
    )
    find_path(GDIR2 gdevdsp.h
        PATHS ${GHOSTPDL_ROOT}
        PATH_SUFFIXES psi base devices ghostscript
    )
    find_path(GDIR3 gserrors.h
        PATHS ${GHOSTPDL_ROOT}
        PATH_SUFFIXES psi base devices ghostscript
    )
    if(GDIR1 AND GDIR2 AND GDIR3)
        list(APPEND GHOSTPDL_INCLUDE_DIRS
            "${GDIR1}"
            "${GDIR2}"
            "${GDIR3}"
        )
        list(REMOVE_DUPLICATES GHOSTPDL_INCLUDE_DIRS)
        set(HAVE_GHOSTSCRIPT_LIBRARY TRUE)
        #
        # -- Determine GhostPDL version from the source tree.
        # -- Used primarily for Windows/source builds.
        #
        if(GHOSTPDL_ROOT)
            set(GHOSTPDL_VERSION_MAK
                "${GHOSTPDL_ROOT}/base/version.mak"
            )
            if(EXISTS "${GHOSTPDL_VERSION_MAK}")
                file(STRINGS "${GHOSTPDL_VERSION_MAK}"
                    GHOSTPDL_VERSION_LINES
                    REGEX "^GS_VERSION_(MAJOR|MINOR)[ \t]*="
                )
                unset(GHOSTPDL_VERSION_MAJOR)
                unset(GHOSTPDL_VERSION_MINOR)
                foreach(_line IN LISTS GHOSTPDL_VERSION_LINES)
                    if(_line MATCHES
                       "^GS_VERSION_MAJOR[ \t]*=[ \t]*([0-9]+)")
                        set(GHOSTPDL_VERSION_MAJOR "${CMAKE_MATCH_1}")
                    elseif(_line MATCHES
                           "^GS_VERSION_MINOR[ \t]*=[ \t]*([0-9]+)")
                        set(GHOSTPDL_VERSION_MINOR "${CMAKE_MATCH_1}")
                    endif()
                endforeach()
                if(DEFINED GHOSTPDL_VERSION_MAJOR
                   AND DEFINED GHOSTPDL_VERSION_MINOR)
                    set(GHOSTPDL_VERSION
                        "${GHOSTPDL_VERSION_MAJOR}.${GHOSTPDL_VERSION_MINOR}"
                    )
                endif()
            endif()
        endif()
        #
        # -- macOS Homebrew fallback.
        #
        # -- Homebrew installs headers under:
        #
        #    .../Cellar/ghostscript/<version>/include/ghostscript
        #
        # -- Resolve the actual include directory rather than relying
        # -- on /opt/homebrew or /usr/local.
        #
        if(APPLE AND NOT GHOSTPDL_VERSION)
            file(REAL_PATH "${GDIR1}"
                GHOSTPDL_REAL_INCLUDE_DIR
            )
            if(GHOSTPDL_REAL_INCLUDE_DIR MATCHES
               "/Cellar/ghostscript/([0-9]+\\.[0-9]+\\.[0-9]+)/include/ghostscript$")
                set(GHOSTPDL_VERSION "${CMAKE_MATCH_1}")
            endif()
        endif()
        #
        # -- macOS fallback: versioned libgpdl.dylib.
        #
        # -- This provides major/minor when the package version
        # -- cannot be recovered from the header installation path.
        #
        if(APPLE AND NOT GHOSTPDL_VERSION)
            # Headers normally live in <prefix>/include/ghostscript.
            get_filename_component(
                GHOSTPDL_INCLUDE_PARENT
                "${GDIR1}"
                DIRECTORY
            )
            get_filename_component(
                GHOSTPDL_INSTALL_PREFIX
                "${GHOSTPDL_INCLUDE_PARENT}"
                DIRECTORY
            )
            set(GHOSTPDL_LIBRARY
                "${GHOSTPDL_INSTALL_PREFIX}/lib/libgpdl.dylib"
            )
            if(EXISTS "${GHOSTPDL_LIBRARY}")
                file(REAL_PATH "${GHOSTPDL_LIBRARY}"
                    GHOSTPDL_LIBRARY_REAL
                )
                get_filename_component(
                    GHOSTPDL_LIBRARY_NAME
                    "${GHOSTPDL_LIBRARY_REAL}"
                    NAME
                )
                if(GHOSTPDL_LIBRARY_NAME MATCHES
                   "^libgpdl\\.([0-9]+)\\.([0-9]+)\\.dylib$")
                    set(GHOSTPDL_VERSION
                        "${CMAKE_MATCH_1}.${CMAKE_MATCH_2}"
                    )
                endif()
            endif()
        endif()
        #
        # -- Fallback to the installed Ghostscript executable.
        # -- Used on Linux and macOS when the version cannot
        # -- be determined from the source tree or installation.
        #
        if(UNIX AND NOT GHOSTPDL_VERSION)
            find_program(GHOSTSCRIPT_EXECUTABLE
                NAMES gs
                HINTS
                    /opt/local/bin
                    /opt/homebrew/bin
                    /usr/local/bin
            )

            if(GHOSTSCRIPT_EXECUTABLE)
                execute_process(
                    COMMAND "${GHOSTSCRIPT_EXECUTABLE}" --version
                    RESULT_VARIABLE GHOSTSCRIPT_VERSION_RESULT
                    OUTPUT_VARIABLE GHOSTPDL_VERSION
                    OUTPUT_STRIP_TRAILING_WHITESPACE
                    ERROR_QUIET
                )

                if(NOT GHOSTSCRIPT_VERSION_RESULT EQUAL 0)
                    set(GHOSTPDL_VERSION "")
                endif()
            endif()
        endif()
        #
        # -- Probe the currently installed Ghostscript runtime library.
        #
        # -- This is diagnostic only. It must not be used as the
        # -- GhostPDL headers version.
        #
        if(BUILD_GHOSTSCIPT_DECTION)
            set(GHOSTSCRIPT_VERSION_SOURCE
                "${CMAKE_SOURCE_DIR}/dev_tools/ghostscript_version.cpp"
            )
            if(NOT CMAKE_CROSSCOMPILING)
                try_run(
                    GHOSTSCRIPT_VERSION_RUN_RESULT
                    GHOSTSCRIPT_VERSION_COMPILE_RESULT
                    "${CMAKE_BINARY_DIR}/CMakeFiles/GhostscriptVersion"
                    "${GHOSTSCRIPT_VERSION_SOURCE}"
                    CMAKE_FLAGS
                        "-DINCLUDE_DIRECTORIES=${GHOSTPDL_INCLUDE_DIRS}"
                    LINK_LIBRARIES
                        "${CMAKE_DL_LIBS}"
                    COMPILE_OUTPUT_VARIABLE
                        GHOSTSCRIPT_VERSION_COMPILE_OUTPUT
                    RUN_OUTPUT_VARIABLE
                        GHOSTSCRIPT_VERSION
                )
                if(NOT GHOSTSCRIPT_VERSION_COMPILE_RESULT)
                    message(WARNING
                        "Unable to compile Ghostscript runtime version probe:\n"
                        "${GHOSTSCRIPT_VERSION_COMPILE_OUTPUT}"
                    )
                elseif(NOT "${GHOSTSCRIPT_VERSION_RUN_RESULT}" STREQUAL "0")
                    message(WARNING
                        "Unable to determine Ghostscript runtime version: "
                        "probe returned ${GHOSTSCRIPT_VERSION_RUN_RESULT}"
                    )
                    set(GHOSTSCRIPT_VERSION "")
                else()
                    string(STRIP
                        "${GHOSTSCRIPT_VERSION}"
                        GHOSTSCRIPT_VERSION
                    )
                endif()
            endif()
        endif()
        #
        # -- Report detected Ghostscript configuration
        #
        message(STATUS "Ghostscript library support: ${HAVE_GHOSTSCRIPT_LIBRARY}")
        message(STATUS "GHOSTPDL_INCLUDE_DIRS: ${GHOSTPDL_INCLUDE_DIRS}")
        if(GHOSTPDL_VERSION)
            message(STATUS "GhostPDL headers version: ${GHOSTPDL_VERSION}")
        else()
            message(STATUS "GhostPDL headers version: unknown")
        endif()
        if(GHOSTSCRIPT_VERSION)
            message(STATUS "Ghostscript runtime library version: ${GHOSTSCRIPT_VERSION}")
        endif()
    else()
        message(WARNING "Ghostscript library support requested, but required API headers were not found")
    endif()
endif()