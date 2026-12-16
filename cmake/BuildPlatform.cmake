#
# -- BuildPlatform.cmake
#
#    Detect target architecture and operating system and sets variables
#
# -- Build date UTC
string(TIMESTAMP BUILD_DATE "%Y-%m-%d %H:%M:%S" UTC)

# -- Operating system
set(GLE_BUILD_OS "${CMAKE_SYSTEM_NAME}")
set(GLE_BUILD_OS_VERSION "${CMAKE_SYSTEM_VERSION}")

# -- Windows version and edition
set(GLE_BUILD_OS_NAME "${GLE_BUILD_OS}")
set(GLE_BUILD_OS_TAG "")
set(GLE_BUILD_MSVC_RUNTIME "")
set(GLE_BUILD_VS_YEAR "")
set(GLE_BUILD_VS_VERSION "")
set(GLE_BUILD_VS_TOOLSET "")

if(WIN32 AND CMAKE_HOST_WIN32)
    # Query Windows for its actual product name
    execute_process(
        COMMAND powershell.exe -NoProfile -NonInteractive
            -Command "(Get-CimInstance Win32_OperatingSystem).Caption"
        OUTPUT_VARIABLE GLE_BUILD_OS_NAME
        OUTPUT_STRIP_TRAILING_WHITESPACE
        RESULT_VARIABLE GLE_OS_QUERY_RESULT
        ERROR_QUIET
    )
    if(NOT "${GLE_OS_QUERY_RESULT}" STREQUAL "0" OR "${GLE_BUILD_OS_NAME}" STREQUAL "")
        set(GLE_BUILD_OS_NAME "Windows")
    endif()
    # Remove Microsoft prefix
    string(REGEX REPLACE
        "^Microsoft[ ]+"
        ""
        GLE_BUILD_OS_NAME
        "${GLE_BUILD_OS_NAME}"
    )
    # Normalize for filenames
    if(GLE_BUILD_OS_NAME MATCHES "Windows Server ([0-9]+)")
        set(GLE_BUILD_OS_TAG "windows-server-${CMAKE_MATCH_1}")

    elseif(GLE_BUILD_OS_NAME MATCHES "Windows ([0-9]+)")
        set(GLE_BUILD_OS_TAG "windows-${CMAKE_MATCH_1}")

    else()
        set(GLE_BUILD_OS_TAG "windows")
    endif()
    # -- MSVC runtime linkage
    set(GLE_BUILD_MSVC_RUNTIME "N/A")
    if(MSVC)
        if(MSVC_USE_STATIC_RUNTIME)
            set(GLE_BUILD_MSVC_RUNTIME "Static (/MT)")
        else()
            set(GLE_BUILD_MSVC_RUNTIME "Dynamic (/MD)")
        endif()
    endif()
    # -- Visual Studio version
    if(WIN32 AND CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        # -- Visual Studio generators
        if(CMAKE_GENERATOR MATCHES "^Visual Studio ([0-9]+) ([0-9]+)$")
            set(GLE_BUILD_VS_VERSION "${CMAKE_MATCH_1}.0")
            set(GLE_BUILD_VS_YEAR "${CMAKE_MATCH_2}")
        # -- Ninja / NMake using initialized VS environment
        elseif(DEFINED ENV{VisualStudioVersion})
            set(GLE_BUILD_VS_VERSION "$ENV{VisualStudioVersion}")

            if(GLE_BUILD_VS_VERSION VERSION_GREATER_EQUAL "18.0"
               AND GLE_BUILD_VS_VERSION VERSION_LESS "19.0")
                set(GLE_BUILD_VS_YEAR "2026")

            elseif(GLE_BUILD_VS_VERSION VERSION_GREATER_EQUAL "17.0"
                   AND GLE_BUILD_VS_VERSION VERSION_LESS "18.0")
                set(GLE_BUILD_VS_YEAR "2022")

            elseif(GLE_BUILD_VS_VERSION VERSION_GREATER_EQUAL "16.0"
                   AND GLE_BUILD_VS_VERSION VERSION_LESS "17.0")
                set(GLE_BUILD_VS_YEAR "2019")
            endif()
        endif()
        if(DEFINED MSVC_TOOLSET_VERSION)
            set(GLE_BUILD_VS_TOOLSET "v${MSVC_TOOLSET_VERSION}")
        endif()
    endif()
endif()

# -- Target architecture
#    Support macOS universal binaries
if(APPLE AND CMAKE_OSX_ARCHITECTURES)
    list(JOIN CMAKE_OSX_ARCHITECTURES "," GLE_BUILD_ARCH)
else()
    set(GLE_BUILD_ARCH "${CMAKE_SYSTEM_PROCESSOR}")
endif()

# -- Normalize architecture for package filenames
string(TOLOWER "${GLE_BUILD_ARCH}" GLE_BUILD_ARCH_TAG)

if(GLE_BUILD_ARCH_TAG MATCHES "^(x86_64|amd64|x64)$")
    set(GLE_BUILD_ARCH_TAG "x86_64")
elseif(GLE_BUILD_ARCH_TAG MATCHES "^(aarch64|arm64)$")
    set(GLE_BUILD_ARCH_TAG "aarch64")
elseif(GLE_BUILD_ARCH_TAG MATCHES "^(i[3-6]86|x86)$")
    set(GLE_BUILD_ARCH_TAG "i686")
endif()

# -- Windows target architecture
#    Prefer Visual Studio target platform when available.
#    For Ninja/NMake, use the initialized MSVC target architecture.
if(WIN32)
    if(CMAKE_VS_PLATFORM_NAME STREQUAL "ARM64")
        set(GLE_BUILD_ARCH_TAG "arm64")
    elseif(CMAKE_VS_PLATFORM_NAME STREQUAL "Win32")
        set(GLE_BUILD_ARCH_TAG "x86")
    elseif(CMAKE_VS_PLATFORM_NAME STREQUAL "x64")
        set(GLE_BUILD_ARCH_TAG "x64")

    # -- Ninja / NMake with initialized MSVC environment
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC"
           AND DEFINED ENV{VSCMD_ARG_TGT_ARCH})

        string(TOLOWER "$ENV{VSCMD_ARG_TGT_ARCH}" GLE_MSVC_TARGET_ARCH)

        if(GLE_MSVC_TARGET_ARCH STREQUAL "arm64")
            set(GLE_BUILD_ARCH_TAG "arm64")
        elseif(GLE_MSVC_TARGET_ARCH STREQUAL "x64")
            set(GLE_BUILD_ARCH_TAG "x64")
        elseif(GLE_MSVC_TARGET_ARCH STREQUAL "x86")
            set(GLE_BUILD_ARCH_TAG "x86")
        endif()
    endif()

    # -- Normalize detected architecture or use pointer-size fallback
    if(GLE_BUILD_ARCH_TAG MATCHES "^(arm64|aarch64)$")
        set(GLE_BUILD_ARCH_TAG "arm64")
    elseif(GLE_BUILD_ARCH_TAG MATCHES "^(x64|x86_64|amd64)$")
        set(GLE_BUILD_ARCH_TAG "x64")
    elseif(GLE_BUILD_ARCH_TAG MATCHES "^(x86|i[3-6]86)$")
        set(GLE_BUILD_ARCH_TAG "x86")
    elseif(CMAKE_SIZEOF_VOID_P EQUAL 8)
        set(GLE_BUILD_ARCH_TAG "x64")
    elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
        set(GLE_BUILD_ARCH_TAG "x86")
    endif()
endif()


# -- Target bitness
if(DEFINED CMAKE_SIZEOF_VOID_P)
    math(EXPR GLE_BUILD_BITNESS "${CMAKE_SIZEOF_VOID_P} * 8")
else()
    set(GLE_BUILD_BITNESS "unknown")
endif()

# -- Compiler
set(GLE_BUILD_COMPILER "${CMAKE_CXX_COMPILER_ID}")
set(GLE_BUILD_COMPILER_VER "${CMAKE_CXX_COMPILER_VERSION}")
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    # better user facing name
    set(GLE_BUILD_COMPILER "GCC")
endif()

# -- macOS deployment target
set(GLE_BUILD_DEPLOYMENT_TARGET "")

# -- macOS product version of the build host
#    CMAKE_SYSTEM_VERSION is the Darwin kernel version (e.g. 24.6.0)
set(GLE_BUILD_MACOS_VERSION "")
if(APPLE)
    set(GLE_BUILD_OS_NAME "macOS")
    set(GLE_BUILD_DEPLOYMENT_TARGET "${CMAKE_OSX_DEPLOYMENT_TARGET}")
    if(CMAKE_HOST_APPLE)
        execute_process(
            COMMAND sw_vers -productVersion
            OUTPUT_VARIABLE GLE_BUILD_MACOS_VERSION
            OUTPUT_STRIP_TRAILING_WHITESPACE
            RESULT_VARIABLE GLE_MACOS_QUERY_RESULT
            ERROR_QUIET
        )
        if(NOT "${GLE_MACOS_QUERY_RESULT}" STREQUAL "0")
            set(GLE_BUILD_MACOS_VERSION "")
        endif()
    endif()
    if("${GLE_BUILD_MACOS_VERSION}" STREQUAL "")
        set(GLE_BUILD_MACOS_VERSION "unknown")
    endif()

endif()


# -- Linux distribution
set(GLE_BUILD_DISTRO "")
set(GLE_BUILD_DISTRO_VERSION "")
set(GLE_BUILD_DISTRO_CODENAME "")

if(CMAKE_SYSTEM_NAME STREQUAL "Linux" AND EXISTS "/etc/os-release")

    file(STRINGS "/etc/os-release" OS_RELEASE)

    foreach(entry IN LISTS OS_RELEASE)
        if(entry MATCHES "^ID=(.*)")
            set(GLE_BUILD_DISTRO "${CMAKE_MATCH_1}")
        elseif(entry MATCHES "^VERSION_ID=(.*)")
            set(GLE_BUILD_DISTRO_VERSION "${CMAKE_MATCH_1}")
        elseif(entry MATCHES "^VERSION_CODENAME=(.*)")
            set(GLE_BUILD_DISTRO_CODENAME "${CMAKE_MATCH_1}")
        endif()
    endforeach()

    string(REPLACE "\"" "" GLE_BUILD_DISTRO
        "${GLE_BUILD_DISTRO}")

    string(REPLACE "\"" "" GLE_BUILD_DISTRO_VERSION
        "${GLE_BUILD_DISTRO_VERSION}")

    string(REPLACE "\"" "" GLE_BUILD_DISTRO_CODENAME
        "${GLE_BUILD_DISTRO_CODENAME}")
    if(NOT GLE_BUILD_DISTRO_CODENAME)
        set(GLE_BUILD_DISTRO_CODENAME "N/A")
    endif()
    # -- Correct Alpine distribution ID on GitHub ARM runners
    if(GLE_BUILD_DISTRO STREQUAL "NotpineForGHA")
        set(GLE_BUILD_DISTRO "alpine")
    endif()
    # -- Arch Linux is a rolling-release distribution
    if(GLE_BUILD_DISTRO STREQUAL "arch")
        set(GLE_BUILD_DISTRO_CODENAME "rolling")
    endif()
endif()
#
# -- Distribution-specific architecture names
#
if(GLE_BUILD_OS STREQUAL "Linux")
    if(GLE_BUILD_DISTRO MATCHES "^(ubuntu|debian)$")
        if(GLE_BUILD_ARCH_TAG STREQUAL "x86_64")
            set(GLE_BUILD_ARCH_TAG "amd64")
        elseif(GLE_BUILD_ARCH_TAG STREQUAL "aarch64")
            set(GLE_BUILD_ARCH_TAG "arm64")
        elseif(GLE_BUILD_ARCH_TAG STREQUAL "i686")
            set(GLE_BUILD_ARCH_TAG "i386")
        endif()
    endif()
elseif(APPLE)
    if(GLE_BUILD_ARCH_TAG STREQUAL "aarch64")
        set(GLE_BUILD_ARCH_TAG "arm64")
    endif()
endif()
#
# -- Generate distribution filenames
#
# -- Default platform tag
set(GLE_BUILD_DIST_TAG
    "${GLE_BUILD_OS}-${GLE_BUILD_ARCH_TAG}"
)
# -- macOS distribution
if(APPLE)
    set(GLE_BUILD_OS_NAME "macOS")
    set(GLE_BUILD_DIST_TAG "macos-${GLE_BUILD_ARCH_TAG}" )
endif()
# -- Linux distribution
if(GLE_BUILD_OS STREQUAL "Linux")
    if(GLE_BUILD_DISTRO STREQUAL "arch")
        set(GLE_BUILD_DIST_TAG
            "${GLE_BUILD_DISTRO}-rolling-${GLE_BUILD_ARCH_TAG}"
        )
    else()
        set(GLE_BUILD_DIST_TAG
            "${GLE_BUILD_DISTRO}-${GLE_BUILD_DISTRO_VERSION}-${GLE_BUILD_ARCH_TAG}"
        )
    endif()
endif()
# -- Windows distribution
if(WIN32)
    set(GLE_BUILD_DIST_TAG
        "windows-${GLE_BUILD_ARCH_TAG}"
    )
    # Add Visual Studio year
    if(GLE_BUILD_VS_YEAR)
        string(APPEND GLE_BUILD_DIST_TAG
            "-vs${GLE_BUILD_VS_YEAR}"
        )
    endif()
    # Distinguish static MSVC runtime
    if(MSVC)
        if(MSVC_USE_STATIC_RUNTIME)
            string(APPEND GLE_BUILD_DIST_TAG "-static")
        else()
            string(APPEND GLE_BUILD_DIST_TAG "-dynamic")
        endif()
    endif()
endif()

string(TOLOWER "${GLE_BUILD_DIST_TAG}" GLE_BUILD_DIST_TAG)
#
# -- Package basename
#
set(GLE_PACKAGE_BASENAME
    "${CMAKE_PROJECT_NAME}-${GLE_VERSION}-${GLE_BUILD_DIST_TAG}"
)

# -- CPack filenames
set(CPACK_PACKAGE_FILE_NAME "${GLE_PACKAGE_BASENAME}")

# -- Override Debian naming convention
set(CPACK_DEBIAN_FILE_NAME "${GLE_PACKAGE_BASENAME}.deb")

# -- Build report filename
set(BUILD_REPORT_FILENAME
    "${GLE_PACKAGE_BASENAME}-build-report.txt"
)

# -- Export filename for shell scripts and GitHub Actions
file(WRITE
    "${CMAKE_BINARY_DIR}/gle-package-name.txt"
    "${GLE_PACKAGE_BASENAME}\n"
)
file(WRITE
    "${CMAKE_BINARY_DIR}/gle-distribution-tag.txt"
    "${GLE_BUILD_DIST_TAG}\n"
)
#
# -- Report detected platform
#
message(STATUS "GLE build OS: ${GLE_BUILD_OS}")
message(STATUS "GLE build OS version: ${GLE_BUILD_OS_VERSION}")
message(STATUS "GLE build architecture: ${GLE_BUILD_ARCH}")
message(STATUS "GLE build architecture tag: ${GLE_BUILD_ARCH_TAG}")
message(STATUS "GLE build bitness: ${GLE_BUILD_BITNESS}")
message(STATUS "GLE build compiler: ${GLE_BUILD_COMPILER} ${GLE_BUILD_COMPILER_VER}")
message(STATUS "GLE CMake generator: ${CMAKE_GENERATOR}")

if(WIN32)
    message(STATUS "GLE Windows name: ${GLE_BUILD_OS_NAME}")
    message(STATUS "GLE Windows tag: ${GLE_BUILD_OS_TAG}")
    message(STATUS "GLE Visual Studio: ${GLE_BUILD_VS_YEAR} (${GLE_BUILD_VS_VERSION})")
    message(STATUS "GLE platform toolset: ${GLE_BUILD_VS_TOOLSET}")
    message(STATUS "GLE MSVC runtime: ${GLE_BUILD_MSVC_RUNTIME}")
endif()

if(APPLE)
    message(STATUS "GLE macOS deployment target: ${GLE_BUILD_DEPLOYMENT_TARGET}")
    message(STATUS "GLE macOS version: ${GLE_BUILD_MACOS_VERSION}")
    message(STATUS "GLE macOS deployment target: ${GLE_BUILD_DEPLOYMENT_TARGET}")
endif()

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(STATUS "GLE Linux distribution: ${GLE_BUILD_DISTRO}")
    message(STATUS "GLE Linux version: ${GLE_BUILD_DISTRO_VERSION}")
    message(STATUS "GLE Linux codename: ${GLE_BUILD_DISTRO_CODENAME}")
endif()

message(STATUS "GLE distribution tag: ${GLE_BUILD_DIST_TAG}")
message(STATUS "GLE package name: ${GLE_PACKAGE_BASENAME}")
message(STATUS "GLE build report: ${BUILD_REPORT_FILENAME}")