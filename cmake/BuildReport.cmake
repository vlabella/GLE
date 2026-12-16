#
# -- BuildReport.cmake
#    Generate GLE build report
#    Platform information provided by BuildPlatform.cmake
#

# -- Append aligned key/value pair to BUILD_REPORT
function(gle_report_field label value)
    set(WIDTH 36)

    string(LENGTH "${label}" LENGTH)
    math(EXPR PADDING "${WIDTH} - ${LENGTH}")

    if(PADDING LESS 1)
        set(PADDING 1)
    endif()

    string(REPEAT " " ${PADDING} SPACES)
    string(APPEND BUILD_REPORT "${label}${SPACES}: ${value}\n")

    set(BUILD_REPORT "${BUILD_REPORT}" PARENT_SCOPE)
endfunction()

# -- Build report filename -- see BuildPlatform.cmake

# -- User-facing OS name (macOS instead of Darwin)
set(GLE_REPORT_OS "${GLE_BUILD_OS}")
if(APPLE)
    set(GLE_REPORT_OS "${GLE_BUILD_OS_NAME}")
endif()

# -- Report header
set(BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "# -- GLE gle-graphics ${GLE_REPORT_OS} Build Report\n")
string(APPEND BUILD_REPORT "#\n")

gle_report_field("GLE version" "${GLE_VERSION}")
gle_report_field("Build Date" "${BUILD_DATE} (UTC)")

# -- Build platform
string(APPEND BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "# -- Build Platform\n")
string(APPEND BUILD_REPORT "#\n")

gle_report_field("Operating System" "${GLE_REPORT_OS}")
if(APPLE)
    gle_report_field("OS Version" "${GLE_BUILD_MACOS_VERSION}")
    gle_report_field("System Name" "${GLE_BUILD_OS}")
    gle_report_field("Kernel Version" "${GLE_BUILD_KERNEL_VERSION}")
else()
    gle_report_field("OS Version" "${GLE_BUILD_OS_VERSION}")
endif()

if(WIN32)
    gle_report_field("Windows Edition" "${GLE_BUILD_OS_NAME}")
    gle_report_field("OS Tag" "${GLE_BUILD_OS_TAG}")
endif()

if(GLE_BUILD_OS STREQUAL "Linux")
    gle_report_field("Distribution" "${GLE_BUILD_DISTRO}")
    gle_report_field("Distribution Version" "${GLE_BUILD_DISTRO_VERSION}")
    gle_report_field("Distribution Codename" "${GLE_BUILD_DISTRO_CODENAME}")
endif()

gle_report_field("Target Architecture" "${GLE_BUILD_ARCH} (${GLE_BUILD_BITNESS}-bit)")
gle_report_field("Architecture Tag" "${GLE_BUILD_ARCH_TAG}")
gle_report_field("Compiler" "${GLE_BUILD_COMPILER} ${GLE_BUILD_COMPILER_VER}")

# -- Windows compiler information
if(WIN32 AND MSVC)
    gle_report_field("Visual Studio Year" "${GLE_BUILD_VS_YEAR}")
    gle_report_field("Visual Studio Version" "${GLE_BUILD_VS_VERSION}")
    gle_report_field("Platform Toolset" "${GLE_BUILD_VS_TOOLSET}")
    gle_report_field("MSVC Runtime" "${GLE_BUILD_MSVC_RUNTIME}")
    gle_report_field("MSVC Use Static Runtime" "${MSVC_USE_STATIC_RUNTIME}")
    # redundant gle_report_field("MSVC Runtime Library" "${CMAKE_MSVC_RUNTIME_LIBRARY}")
    gle_report_field("Using vcpkg" "${GLE_USING_VCPKG}")
    if(GLE_USING_VCPKG)
        gle_report_field("vcpkg Triplet" "${VCPKG_TARGET_TRIPLET}")
    endif()
endif()


if(APPLE AND GLE_BUILD_DEPLOYMENT_TARGET)
    gle_report_field("Deployment Target" "macOS ${GLE_BUILD_DEPLOYMENT_TARGET}")
endif()
gle_report_field("CMake Generator" "${CMAKE_GENERATOR}")
gle_report_field("Build distribution tag" "${GLE_BUILD_DIST_TAG}")


# -- External libraries
string(APPEND BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "# -- External Libraries\n")
string(APPEND BUILD_REPORT "#\n")

gle_report_field("ZLIB" "${ZLIB_VERSION}")
gle_report_field("JPEG" "${JPEG_VERSION}")
gle_report_field("Boost" "${Boost_VERSION_STRING}")
gle_report_field("TIFF" "${TIFF_VERSION}")
gle_report_field("PNG" "${PNG_VERSION_STRING}")
gle_report_field("Cairo" "${CAIRO_VERSION}")
gle_report_field("Pixman" "${PIXMAN_VERSION}")
gle_report_field("GhostPDL" "${GHOSTPDL_VERSION}")
gle_report_field("Poppler" "${POPPLER_VERSION}")

if(BUILD_GUI)
    gle_report_field("Qt" "${Qt6_VERSION}")
endif()

if(USE_POPPLER_GLIB)
    gle_report_field("GLib2" "${GLIB2_VERSION}")
endif()

# -- CMake build options
string(APPEND BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "# -- CMake Build Options\n")
string(APPEND BUILD_REPORT "#\n")

gle_report_field("BUILD_GUI" "${BUILD_GUI}")
gle_report_field("BUILD_MANIP" "${BUILD_MANIP}")
gle_report_field("INSTALL_FBUILD" "${INSTALL_FBUILD}")
gle_report_field("INSTALL_MAKEFMT" "${INSTALL_MAKEFMT}")
gle_report_field("MSVC_USE_STATIC_RUNTIME" "${MSVC_USE_STATIC_RUNTIME}")
gle_report_field("DEVELOPER_INSTALLATION" "${DEVELOPER_INSTALLATION}")
gle_report_field("BUILD_DEV_TOOLS" "${BUILD_DEV_TOOLS}")
gle_report_field("INSTALL_DEV_TOOLS" "${INSTALL_DEV_TOOLS}")
gle_report_field("BUILD_MANPAGES" "${BUILD_MANPAGES}")
gle_report_field("INSTALL_EXAMPLES" "${INSTALL_EXAMPLES}")
gle_report_field("CONSOLE_COLORS" "${CONSOLE_COLORS}")
gle_report_field("WITH_GHOSTSCRIPT_LIBRARY" "${WITH_GHOSTSCRIPT_LIBRARY}")
gle_report_field("USE_POPPLER_GLIB" "${USE_POPPLER_GLIB}")
gle_report_field("INSTALL_CREATE_FILETYPE_ASSOCIATION"
    "${INSTALL_CREATE_FILETYPE_ASSOCIATION}")

# -- External content paths
string(APPEND BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "# -- External Content Paths\n")
string(APPEND BUILD_REPORT "#\n")

gle_report_field("GLE_EXAMPLES_LIBRARY_PATH" "${GLE_EXAMPLES_LIBRARY_PATH}")
gle_report_field("GLE_USER_MANUAL_PATH" "${GLE_USER_MANUAL_PATH}")

# -- Write report
file(WRITE
    "${CMAKE_BINARY_DIR}/${BUILD_REPORT_FILENAME}"
    "${BUILD_REPORT}"
)

message(STATUS "Creating ${CMAKE_BINARY_DIR}/${BUILD_REPORT_FILENAME}")