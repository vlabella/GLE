#
# -- BuildPlatform.cmake
#    Detect target architecture and operating system and sets variables
#

# -- Operating system
set(GLE_BUILD_OS "${CMAKE_SYSTEM_NAME}")
set(GLE_BUILD_OS_VERSION "${CMAKE_SYSTEM_VERSION}")

# -- Windows version and edition
set(GLE_BUILD_OS_NAME "${GLE_BUILD_OS}")
set(GLE_BUILD_OS_TAG "")
set(GLE_BUILD_MSVC_RUNTIME "")
if(WIN32 AND CMAKE_HOST_WIN32)

    # Query Windows for its actual product name
    execute_process(
        COMMAND powershell.exe -NoProfile -NonInteractive
            -Command "(Get-CimInstance Win32_OperatingSystem).Caption"
        OUTPUT_VARIABLE GLE_BUILD_OS_NAME
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )

    if(NOT GLE_BUILD_OS_NAME)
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

endif()

# -- Target architecture
#    Support macOS universal binaries
if(APPLE AND CMAKE_OSX_ARCHITECTURES)
    list(JOIN CMAKE_OSX_ARCHITECTURES "," GLE_BUILD_ARCH)
else()
    set(GLE_BUILD_ARCH "${CMAKE_SYSTEM_PROCESSOR}")
endif()

# -- Normalized architecture for filenames
string(TOLOWER "${GLE_BUILD_ARCH}" GLE_BUILD_ARCH_TAG)

if(GLE_BUILD_ARCH_TAG MATCHES "^(x86_64|amd64)$")
    set(GLE_BUILD_ARCH_TAG "x64")
elseif(GLE_BUILD_ARCH_TAG MATCHES "^(aarch64|arm64)$")
    set(GLE_BUILD_ARCH_TAG "arm64")
elseif(GLE_BUILD_ARCH_TAG MATCHES "^(i[3-6]86|x86)$")
    set(GLE_BUILD_ARCH_TAG "x86")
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

# -- macOS deployment target
set(GLE_BUILD_DEPLOYMENT_TARGET "")

if(APPLE)
    set(GLE_BUILD_DEPLOYMENT_TARGET "${CMAKE_OSX_DEPLOYMENT_TARGET}")
endif()

# -- Linux distribution
set(GLE_BUILD_DISTRO "")
set(GLE_BUILD_DISTRO_VERSION "")
set(GLE_BUILD_DISTRO_CODENAME "")

if(CMAKE_SYSTEM_NAME STREQUAL "Linux"
   AND EXISTS "/etc/os-release")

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
endif()

# -- Report detected platform
message(STATUS "GLE build OS: ${GLE_BUILD_OS}")
message(STATUS "GLE build OS version: ${GLE_BUILD_OS_VERSION}")
message(STATUS "GLE build architecture: ${GLE_BUILD_ARCH}")
message(STATUS "GLE build architecture tag: ${GLE_BUILD_ARCH_TAG}")
message(STATUS "GLE build bitness: ${GLE_BUILD_BITNESS}")
message(STATUS "GLE build compiler: ${GLE_BUILD_COMPILER} ${GLE_BUILD_COMPILER_VER}")
if(WIN32)
    message(STATUS "GLE Windows name: ${GLE_BUILD_OS_NAME}")
    message(STATUS "GLE Windows tag: ${GLE_BUILD_OS_TAG}")
    message(STATUS "GLE MSVC runtime: ${GLE_BUILD_MSVC_RUNTIME}")
endif()

if(APPLE)
    message(STATUS "GLE macOS deployment target: ${GLE_BUILD_DEPLOYMENT_TARGET}")
endif()

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(STATUS "GLE Linux distribution: ${GLE_BUILD_DISTRO}")
    message(STATUS "GLE Linux version: ${GLE_BUILD_DISTRO_VERSION}")
    message(STATUS "GLE Linux codename: ${GLE_BUILD_DISTRO_CODENAME}")
endif()
#
# -- generate the distribution filename and save to a file
#
set(GLE_PACKAGE_RUNTIME_SUFFIX "")
if(WIN32 AND MSVC AND USE_STATIC_RUNTIME)
    set(GLE_PACKAGE_RUNTIME_SUFFIX "s")
endif()

set(GLE_PACKAGE_BASENAME
    "${CMAKE_PROJECT_NAME}-${GLE_VERSION}-${GLE_BUILD_OS}-${GLE_BUILD_ARCH_TAG}${GLE_PACKAGE_RUNTIME_SUFFIX}"
)

if(GLE_BUILD_OS STREQUAL "Linux")
    set(GLE_PACKAGE_BASENAME
        "${CMAKE_PROJECT_NAME}-${GLE_VERSION}-${GLE_BUILD_DISTRO}-${GLE_BUILD_DISTRO_VERSION}-${GLE_BUILD_ARCH_TAG}"
    )
endif()

string(TOLOWER "${GLE_PACKAGE_BASENAME}" GLE_PACKAGE_BASENAME)

# -- CPack uses the same base filename
set(CPACK_PACKAGE_FILE_NAME "${GLE_PACKAGE_BASENAME}")

# -- Override Debian's default naming convention
set(CPACK_DEBIAN_FILE_NAME "${GLE_PACKAGE_BASENAME}.deb")

# -- Build report filename
set(BUILD_REPORT_FILENAME "${GLE_PACKAGE_BASENAME}-build-report.txt")

# -- Export filename for shell scripts and GitHub Actions
file(WRITE
    "${CMAKE_BINARY_DIR}/gle-package-name.txt"
    "${GLE_PACKAGE_BASENAME}\n"
)

message(STATUS "GLE package name: ${GLE_PACKAGE_BASENAME}")