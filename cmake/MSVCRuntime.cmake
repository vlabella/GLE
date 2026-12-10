#
# -- MSVCRuntime.cmake
# -- Configure MSVC runtime linkage.
#
# When using vcpkg, derive runtime linkage from the
# selected triplet.
#
# Otherwise, allow the user to select the runtime
# using MSVC_USE_STATIC_RUNTIME (default OFF).
#

if(WIN32 AND MSVC)

    #
    # -- Detect vcpkg
    #
    set(GLE_USING_VCPKG OFF)

    if(DEFINED CMAKE_TOOLCHAIN_FILE AND
       CMAKE_TOOLCHAIN_FILE MATCHES "[/\\\\]vcpkg\\.cmake$")
        set(GLE_USING_VCPKG ON)
    endif()

    #
    # -- Determine runtime linkage
    #
    if(GLE_USING_VCPKG)

        if(NOT DEFINED VCPKG_TARGET_TRIPLET)
            message(FATAL_ERROR
                "vcpkg is enabled but VCPKG_TARGET_TRIPLET is not defined")
        endif()

        if(VCPKG_TARGET_TRIPLET MATCHES "-static-md($|-)")
            set(MSVC_USE_STATIC_RUNTIME OFF)
        elseif(VCPKG_TARGET_TRIPLET MATCHES "-static($|-)")
            set(MSVC_USE_STATIC_RUNTIME ON)
        else()
            set(MSVC_USE_STATIC_RUNTIME OFF)
        endif()

        message(STATUS
            "MSVC runtime determined from vcpkg triplet: "
            "${VCPKG_TARGET_TRIPLET}")

    else()

        #
        # -- No vcpkg: user controls runtime selection
        #
        option(MSVC_USE_STATIC_RUNTIME
            "Use static MSVC runtime (/MT)" OFF)

    endif()

    #
    # -- Configure MSVC runtime
    #
    if(MSVC_USE_STATIC_RUNTIME)
        set(CMAKE_MSVC_RUNTIME_LIBRARY
            "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    else()
        set(CMAKE_MSVC_RUNTIME_LIBRARY
            "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
    endif()

    #
    # -- Report selected runtime
    #
    if(MSVC_USE_STATIC_RUNTIME)
        message(STATUS "MSVC runtime: static (/MT)")
    else()
        message(STATUS "MSVC runtime: dynamic (/MD)")
    endif()

endif()
