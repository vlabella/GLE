#
# -- CMakeLists.txt for GLE - Graphics Layout Engine
#
cmake_minimum_required (VERSION 3.25)
cmake_policy(SET CMP0091 NEW) 	 # windows static runtime selection
cmake_policy(SET CMP0074 NEW)	   # uses <PackageName>_ROOT variables.
if(POLICY CMP0144)
  cmake_policy(SET CMP0144 NEW)  # upper case package root variables
endif()

project( gle-graphics VERSION 4.4.0 LANGUAGES CXX C)
set(GLE_VERSION_SUFFIX "-rc1")
set(GLE_VERSION "${PROJECT_VERSION}${GLE_VERSION_SUFFIX}")
enable_language(CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(CheckIncludeFile)
include(CheckIncludeFiles)
include(CheckIncludeFileCXX)
include(CMakePrintHelpers)
include(GNUInstallDirs)
if(UNIX AND NOT APPLE)
# needed for making .deb package
include(InstallRequiredSystemLibraries)
endif()

find_package(ECM CONFIG NO_MODULE) # optional extra-cmake-modules needed for find_poppler
if(ECM_FOUND)
	list(INSERT CMAKE_MODULE_PATH 0 ${ECM_MODULE_PATH})
endif()

set( CMAKE_OSX_DEPLOYMENT_TARGET "10.15" CACHE STRING "Minimum OS X deployment version")	# minimum supported by apple

add_compile_definitions(GLEVN="${GLE_VERSION}")
set( CMAKE_DEBUG_POSTFIX  "d")
#
# -- options
#
# Disable manip build due to issues on HURD et al.
# user can enable by setting BUILD_MANIP=ON
set(BUILD_MANIP_DEFAULT OFF)
if(WIN32)
	# Disable manip build on Windows due to compatibility issues
	set(BUILD_MANIP_DEFAULT OFF)
endif()

# defult for unix
set(BUILD_MANPAGES_DEFAULT ON)
if(WIN32 OR APPLE)
	# no manpages on these platforms
	set(BUILD_MANPAGES_DEFAULT OFF)
endif()
#message("CMAKE_INSTALL_PREFIX ${CMAKE_INSTALL_PREFIX}")
#message("DATAROOTDIR ${CMAKE_INSTALL_DATAROOTDIR}")
#message("BINDIR ${CMAKE_INSTALL_BINDIR}")
#message("DOCDIR ${CMAKE_INSTALL_DOCDIR}")
#message("DOCDIR ${CMAKE_INSTALL_DOCDIR}")
option(BUILD_GUI "Build the GUI - gle Previewer" ON)
option(BUILD_MANIP "Build manip program" ${BUILD_MANIP_DEFAULT})
option(BUILD_TESTING "Build and enable regression tests using CTest" OFF)
option(INSTALL_FBUILD "Install the fbuild program - only needed during gle build phase" OFF)
option(INSTALL_MAKEFMT "Install the makefmt program - only needed during gle build phase" OFF)
option(MSVC_USE_STATIC_RUNTIME "Build and link against the windows static runtime (/MT) (windows only)" OFF)
option(GLE_EXAMPLES_LIBRARY_PATH "Path to gle-examples.  Only needed when using cpack to build distributables" "./gle-examples")
option(GLE_USER_MANUAL_PATH "Path to gle-manual when gle-manual.pdf resides.  Only needed when using cpack to build distributables" "./gle-manual")
option(DEVELOPER_INSTALLATION "Linux only: Install all files in staging area, otherwise install in FHS paths on system." OFF)
option(BUILD_DEV_TOOLS "Build developer deiagnostic tools and programs." OFF)
option(INSTALL_DEV_TOOLS "Install developer deiagnostic tools and programs." OFF)
option(BUILD_MANPAGES "Build manpages for Linux." ${BUILD_MANPAGES_DEFAULT})
option(INSTALL_EXAMPLES "Install examples from gle-library defined by EXAMPLES_TO_INSTALL." OFF)
option(CONSOLE_COLORS "Use ANSI color codes for console output." ON)
option(INSTALL_CREATE_FILETYPE_ASSOCIATION "Create filetype association for .gle files during installation phase" OFF)
option(WITH_GHOSTSCRIPT_LIBRARY "Build GLE with Ghostscript library (PDL) support" ON)
option(USE_POPPLER_GLIB	"Use the Poppler GLib interface instead of the C++ interface" OFF)
option(GLE_REGENERATE_CONSTANTS "Regenerate gle-constants.h using Python and SciPy"  OFF)
#
# -- List names of examples to include from gle-library in installation and distributable packages
#
set(EXAMPLES_TO_INSTALL "hello_world" "scatter_plot" "bar_chart" "math_mode_plot" "polar_plot" "fitting" "pythagorean" "semitrans")
#
# -- Poppler interface
#
# Use the cross-platform C++ interface by default. The GLib interface
# can be explicitly enabled for platforms where it is available.
#
if(USE_POPPLER_GLIB)
	set(POPPLER_INTERFACE "GLIB")
else()
	set(POPPLER_INTERFACE "CPP")
endif()
#
# -- Windows option for static runtimes
#
if(WIN32)
	#
	# -- Windows option for runtime library - assume DLL /MD unless MSVC_USE_STATIC_RUNTIME=ON then use static /MT
	#
	set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
	if(DEFINED MSVC_USE_STATIC_RUNTIME AND MSVC_USE_STATIC_RUNTIME)
		set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
		# tag CPACK_SYSTEM_NAME with "s" to denote static runtime - must rebuild the whole name as there is no way to add a tag
		set(CPACK_SYSTEM_NAME "win64s")
		if(${CMAKE_VS_PLATFORM_NAME} STREQUAL "Win32")
			set(CPACK_SYSTEM_NAME "win32s")
		endif()
	endif()
endif()
if (POLICY CMP0069)
	# link-time or inter-process optimization LTO or IPO
	cmake_policy(SET CMP0069 NEW)
	include(CheckIPOSupported)
	check_ipo_supported(RESULT IPO_SUPPORTED)
	if ( IPO_SUPPORTED )
		message(STATUS "LTO/IPO Supported - Turning On")
		# only set for release builds - this will apply to all targets: .obj, .exe, .so, .dll, .lib, .a
		set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_RELEASE ON)
		set(CMAKE_INTERPROCEDURAL_OPTIMIZATION_DEBUG OFF)
	endif()
endif()
#
# -- cpack information
#
set(CPACK_PACKAGE_VENDOR "GLE")
set(CPACK_PACKAGE_VERSION ${GLE_VERSION})
set(CPACK_VERBATIM_VARIABLES true)
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "GLE Graphics Programming Language")
#set(CPACK_PACKAGE_DESCRIPTION_FILE )
#set(CPACK_RESOURCE_FILE_WELCOME )
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/../doc/LICENSE.txt")
set(CPACK_RESOURCE_FILE_README "${CMAKE_CURRENT_SOURCE_DIR}/../doc/README.txt")
set(CPACK_PACKAGE_INSTALL_DIRECTORY ${PROJECT_NAME})
#
# - NSIS specific settings
#
set(CPACK_NSIS_COMPRESSOR "lzma")
set(CPACK_NSIS_MUI_ICON "${CMAKE_CURRENT_SOURCE_DIR}/gui/images\\gle.ico")
set(CPACK_NSIS_MUI_UNIICON "${CMAKE_CURRENT_SOURCE_DIR}/gui/images\\gle.ico")
set(CPACK_NSIS_MUI_HEADERIMAGE "${CMAKE_CURRENT_SOURCE_DIR}/../graphics\\nsis_banner_image.bmp")
set(CPACK_NSIS_MUI_WELCOMEFINISHPAGE_BITMAP "${CMAKE_CURRENT_SOURCE_DIR}/../graphics\\nsis_welcome_image.bmp")
set(CPACK_NSIS_WELCOME_TITLE "GLE ${GLE_VERSION}")
set(CPACK_NSIS_BRANDING_TEXT "GLE ${GLE_VERSION}")
set(CPACK_NSIS_DISPLAY_NAME "GLE ${GLE_VERSION}")
set(CPACK_NSIS_ENABLE_UNINSTALL_BEFORE_INSTALL OFF)
set(CPACK_NSIS_MODIFY_PATH ON)
set(CPACK_PACKAGE_EXECUTABLES 	"qgle" "GLE Previewer"  )
set(CPACK_NSIS_MENU_LINKS
	"doc/gle-manual.pdf" "GLE Manual"
	"https://glx.sourceforge.io" "GLE Web Site"
	"https://github.com/vlabella/GLE" "GLE GitHub page"
)
# extra commands include finddeps and setting file associations
set(CPACK_NSIS_EXTRA_INSTALL_COMMANDS "
	Exec \"$INSTDIR\\bin\\qgle.exe -finddeps '$INSTDIR\\glerc.old'\"
	WriteRegStr HKCR '.gle' '' 'GLEFile'
  WriteRegStr HKCR 'GLEFile' '' 'GLE Script'
  WriteRegStr HKCR 'GLEFile\\DefaultIcon' '' '$INSTDIR\\bin\\qgle.exe,0'
  WriteRegStr HKCR 'GLEFile\\shell\\open\\command' '' '$INSTDIR\\bin\\qgle.exe \"%1\"'
  WriteRegStr HKCR 'GLEFile\\shell\\edit' '' 'Edit GLE Script'
  WriteRegStr HKCR 'GLEFile\\shell\\edit\\command' '' '$INSTDIR\\bin\\qgle.exe \"%1\"'
  System::Call 'Shell32::SHChangeNotify(i 0x8000000, i 0, i 0, i 0)'
")
set (CPACK_NSIS_EXTRA_UNINSTALL_COMMANDS "
	DeleteRegKey HKCR '.gle'
  DeleteRegKey HKCR 'GLEFile'
")
#
# -- Debian package specific settings
#
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_SECTION "graphics")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Vincent LaBella")
set(CPACK_DEBIAN_PACKAGE_DESCRIPTION "GLE Graphics Layout Engine")
set(CPACK_DEBIAN_PACKAGE_HOMEPAGE "glx.sourceforge.io")
set(CPACK_DEBIAN_ARCHITECTURE ${CMAKE_SYSTEM_PROCESSOR})
#
# -- wix specific settings unused no .msi generated
# dont change these GUIDs once generated
#set(CPACK_WIX_UPGRADE_GUID "" )
#set(CPACK_WIX_PRODUCT_GUID "" )
#set(CPACK_WIX_PRODUCT_ICON "")
#
# -- DragNDrop MacOS dmg settings
#
set(CPACK_DMG_FORMAT "UDBZ")

include(CPack)

include(CTest)
if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()
#
# -- create text file with version information in it for reading in a makefile
#
string(TOLOWER ${CMAKE_PROJECT_NAME} CMAKE_PROJECT_NAME_LC )
FILE(WRITE
${CMAKE_CURRENT_SOURCE_DIR}/../project_info.mak
"#\n"
"# -- project_info.mak - Auto generated by CmakeLists.txt\n"
"#    DO NOT EDIT - ALL CHANGES WILL BE LOST\n"
"#\n"
"PROJECT_NAME		=${CMAKE_PROJECT_NAME}\n"
"PROJECT_NAME_LC		=${CMAKE_PROJECT_NAME_LC}\n"
"SYSTEM_NAME 		=${CPACK_SYSTEM_NAME}\n"
"VERSION_NUMBER		=${GLE_VERSION}\n"
"PACKAGE_BASE		=\$(PROJECT_NAME)-\$(VERSION_NUMBER)\n"
"PACKAGE_BASENAME	=\$(PACKAGE_BASE)-\$(SYSTEM_NAME)\n"
)
#
# -- external libraries user can pass ***_ROOT to modify search location
#
find_package(ZLIB REQUIRED)
SET(Boost_USE_STATIC_LIBS ON)
find_package(Boost CONFIG)
find_package(JPEG)
if(BUILD_MANIP)
	# manip needs curses or pdcurses on windows
	if(UNIX OR APPLE)
		find_package(Curses REQUIRED)
	else()
		set(CURSES_FOUND)
		get_property(_isMultiConfig GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
		if(_isMultiConfig)
			find_library(CURSES_RELEASE NAMES pdcurses PATHS ${CURSES_ROOT} PATH_SUFFIXES lib lib64 )
			string(COMPARE NOTEQUAL "${CURSES_RELEASE}" "CURSES_RELEASE-NOTFOUND" CURSES_FOUND)
			find_library(CURSES_DEBUG NAMES pdcursesd PATHS ${CURSES_ROOT} PATH_SUFFIXES lib lib64 )
			set(HAS_DEBUG )
			string(COMPARE NOTEQUAL "${CURSES_DEBUG}" "CURSES_DEBUG-NOTFOUND" HAS_DEBUG)
			if(HAS_DEBUG)
				list(APPEND CURSES_LIBRARIES "optimized")
				list(APPEND CURSES_LIBRARIES ${CURSES_RELEASE})
				list(APPEND CURSES_LIBRARIES "debug")
				list(APPEND CURSES_LIBRARIES ${CURSES_DEBUG})
			else()
				list(APPEND CURSES_LIBRARIES ${CURSES_RELEASE})
			endif()
		else()
			find_library(CURSES_LIBRARIES NAMES pdcurses pdcursesd PATHS ${CURSES_ROOT} PATH_SUFFIXES lib lib64 )
			string(COMPARE NOTEQUAL "${CURSES_LIBRARIES}" "CURSES_LIBRARIES-NOTFOUND" CURSES_FOUND)
		endif()
		find_path(CURSES_INCLUDE_DIRS curses.h PATHS ${CURSES_ROOT} PATH_SUFFIXES include include/pdcurses )
		if(CURSES_FOUND)
			message(STATUS "Found LIBCURSES: ${CURSES_LIBRARIES}" )
		endif()
	endif()
endif()
find_package(TIFF)

if(WIN32 AND TIFF_FOUND)
	#
	# -- find optional packages for LibTIFF only if linking against static libraries on windows
	#
	find_package(LibLZMA) # -- for libTIFF optional
	find_package(JBIG QUIET) # -- for libtiff optional
	if(JBIG_FOUND)
		message(STATUS "Found JBIG" )
	endif()
	find_package(ZSTD) # -- for libtiff optional
	if(ZSTD_FOUND)
		message(STATUS "Found ZSTD" )
	endif()
	#
	# -- libdeflate for libtiff - optional
	#
	set(DEFLATE_FOUND)
	get_property(_isMultiConfig GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
	if(_isMultiConfig)
		find_library(DEFLATE_RELEASE NAMES libdeflate libdeflatestatic PATHS ${DEFLATE_ROOT} PATH_SUFFIXES lib )
		string(COMPARE NOTEQUAL "${DEFLATE_RELEASE}" "DEFLATE_RELEASE-NOTFOUND" DEFLATE_FOUND)
		find_library(DEFLATE_DEBUG NAMES defalted libdeflatestaticd PATHS ${DEFLATE_ROOT} PATH_SUFFIXES lib )
		set(HAS_DEBUG )
		string(COMPARE NOTEQUAL "${DEFLATE_DEBUG}" "DEFLATE_DEBUG-NOTFOUND" HAS_DEBUG)
		if(HAS_DEBUG)
			list(APPEND DEFLATE_LIBRARIES "optimized")
			list(APPEND DEFLATE_LIBRARIES ${DEFLATE_RELEASE})
			list(APPEND DEFLATE_LIBRARIES "debug")
			list(APPEND DEFLATE_LIBRARIES ${DEFLATE_DEBUG})
		else()
			list(APPEND DEFLATE_LIBRARIES ${DEFLATE_RELEASE})
		endif()
	else()
		find_library(DEFLATE_LIBRARIES NAMES deflate deflated libdeflate.a libdeflated.a PATHS ${DEFLATE_ROOT} PATH_SUFFIXES lib )
		string(COMPARE NOTEQUAL "${DEFLATE_LIBRARIES}" "DEFLATE_LIBRARIES-NOTFOUND" DEFLATE_FOUND)
	endif()
	find_path(DEFLATE_INCLUDE_DIRS libdeflate.h PATHS ${DEFLATE_ROOT} PATH_SUFFIXES include )
	if(DEFLATE_FOUND)
		message(STATUS "Found LIBDEFLATE: ${DEFLATE_LIBRARIES}" )
	endif()
endif()
# note findPNG calls findZLIB
find_package(PNG )
# find debug if it exists for multi config generators only
get_property(_isMultiConfig GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(_isMultiConfig)
	find_library(PNG_DEBUG NAMES pngd libpngd PATHS ${PNG_ROOT} PATH_SUFFIXES lib )
	if(NOT ${PNG_DEBUG} STREQUAL "PNG_DEBUG-NOTFOUND" )
		list(INSERT PNG_LIBRARIES 0 "optimized")
		list(APPEND PNG_LIBRARIES "debug")
		list(APPEND PNG_LIBRARIES ${PNG_DEBUG})
	endif()
endif()
#find_package(Cairo )
#find_package(Pixman )
#
# -- cairo library - cmake does not supply findCAIRO.cmake
#
set(CAIRO_FOUND )
get_property(_isMultiConfig GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(_isMultiConfig)
	find_library(CAIRO_RELEASE NAMES cairo PATHS ${CAIRO_ROOT} PATH_SUFFIXES lib REQUIRED )
	string(COMPARE NOTEQUAL "${CAIRO_RELEASE}" "CAIRO_RELEASE-NOTFOUND" CAIRO_FOUND)
	find_library(CAIRO_DEBUG NAMES cairod PATHS ${CAIRO_ROOT} PATH_SUFFIXES lib )
	set(HAS_DEBUG )
	string(COMPARE NOTEQUAL "${CAIRO_DEBUG}" "CAIRO_DEBUG-NOTFOUND" HAS_DEBUG)
	if(HAS_DEBUG)
		list(APPEND CAIRO_LIBRARIES "optimized")
		list(APPEND CAIRO_LIBRARIES ${CAIRO_RELEASE})
		list(APPEND CAIRO_LIBRARIES "debug")
		list(APPEND CAIRO_LIBRARIES ${CAIRO_DEBUG})
	else()
		list(APPEND CAIRO_LIBRARIES ${CAIRO_RELEASE})
	endif()
else()
	find_library(CAIRO_LIBRARIES NAMES cairo cairod PATHS ${CAIRO_ROOT} PATH_SUFFIXES lib REQUIRED)
	string(COMPARE NOTEQUAL "${CAIRO_LIBRARIES}" "CAIRO_LIBRARIES-NOTFOUND" CAIRO_FOUND)
endif()
find_path(CAIRO_INCLUDE_DIRS cairo.h PATHS ${CAIRO_ROOT} PATH_SUFFIXES include include/cairo REQUIRED)
if(CAIRO_FOUND)
	file(STRINGS
    "${CAIRO_INCLUDE_DIRS}/cairo-version.h"
    CAIRO_VERSION_LINES
    REGEX "^#define CAIRO_VERSION_(MAJOR|MINOR|MICRO)[ \t]+[0-9]+"
	)
	foreach(line ${CAIRO_VERSION_LINES})
    if(line MATCHES "CAIRO_VERSION_MAJOR[ \t]+([0-9]+)")
        set(CAIRO_VERSION_MAJOR "${CMAKE_MATCH_1}")
    elseif(line MATCHES "CAIRO_VERSION_MINOR[ \t]+([0-9]+)")
        set(CAIRO_VERSION_MINOR "${CMAKE_MATCH_1}")
    elseif(line MATCHES "CAIRO_VERSION_MICRO[ \t]+([0-9]+)")
        set(CAIRO_VERSION_MICRO "${CMAKE_MATCH_1}")
    endif()
	endforeach()
	set(CAIRO_VERSION "${CAIRO_VERSION_MAJOR}.${CAIRO_VERSION_MINOR}.${CAIRO_VERSION_MICRO}")
	message(STATUS "Found CAIRO: ${CAIRO_LIBRARIES} ${CAIRO_VERSION}" )
endif()
#
# -- pixman library - cmake does not supply findPIXMAN.cmake
#
set(PIXMAN_FOUND )
get_property(_isMultiConfig GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if(_isMultiConfig)
	find_library(PIXMAN_RELEASE NAMES pixman pixman-1 PATHS ${PIXMAN_ROOT} PATH_SUFFIXES lib REQUIRED)
	string(COMPARE NOTEQUAL "${PIXMAN_RELEASE}" "PIXMAN_RELEASE-NOTFOUND" PIXMAN_FOUND)
	find_library(PIXMAN_DEBUG NAMES pixmand pixmand-1 PATHS ${PIXMAN_ROOT} PATH_SUFFIXES lib )
	set(HAS_DEBUG )
	string(COMPARE NOTEQUAL "${PIXMAN_DEBUG}" "PIXMAN_DEBUG-NOTFOUND" HAS_DEBUG)
	if(HAS_DEBUG)
		list(APPEND PIXMAN_LIBRARIES "optimized")
		list(APPEND PIXMAN_LIBRARIES ${PIXMAN_RELEASE})
		list(APPEND PIXMAN_LIBRARIES "debug")
		list(APPEND PIXMAN_LIBRARIES ${PIXMAN_DEBUG})
	else()
		list(APPEND PIXMAN_LIBRARIES ${PIXMAN_RELEASE})
	endif()
else()
	find_library(PIXMAN_LIBRARIES NAMES pixman pixmand pixman-1 PATHS ${PIXMAN_ROOT} PATH_SUFFIXES lib REQUIRED)
	string(COMPARE NOTEQUAL "${PIXMAN_LIBRARIES}" "PIXMAN_LIBRARIES-NOTFOUND" PIXMAN_FOUND)
endif()
find_path(PIXMAN_INCLUDE_DIRS pixman.h PATHS ${PIXMAN_ROOT} PATH_SUFFIXES include include/pixman-1 REQUIRED)
if(PIXMAN_FOUND)
	set(_PIXMAN_VERSION_HEADER "${PIXMAN_INCLUDE_DIRS}/pixman-version.h")
	if(EXISTS "${_PIXMAN_VERSION_HEADER}")
		file(STRINGS "${_PIXMAN_VERSION_HEADER}" _PIXMAN_VERSION_LINES
			REGEX "^#define PIXMAN_VERSION_(MAJOR|MINOR|MICRO)[ \t]+[0-9]+"
		)
		foreach(_line IN LISTS _PIXMAN_VERSION_LINES)
			if(_line MATCHES "^#define PIXMAN_VERSION_MAJOR[ \t]+([0-9]+)")
				set(PIXMAN_VERSION_MAJOR "${CMAKE_MATCH_1}")
			elseif(_line MATCHES "^#define PIXMAN_VERSION_MINOR[ \t]+([0-9]+)")
				set(PIXMAN_VERSION_MINOR "${CMAKE_MATCH_1}")
			elseif(_line MATCHES "^#define PIXMAN_VERSION_MICRO[ \t]+([0-9]+)")
				set(PIXMAN_VERSION_MICRO "${CMAKE_MATCH_1}")
			endif()
		endforeach()
		set(PIXMAN_VERSION
			"${PIXMAN_VERSION_MAJOR}.${PIXMAN_VERSION_MINOR}.${PIXMAN_VERSION_MICRO}"
		)
	endif()
	message(STATUS "Found PIXMAN: ${PIXMAN_LIBRARIES} (version ${PIXMAN_VERSION})")
endif()
#
# -- poppler
#
find_package(Poppler)
if(POPPLER_FOUND)
	add_compile_definitions(HAVE_POPPLER)
	#if(BITMAP_CREATION_POPPLER)
	#	add_compile_definitions(BITMAP_CREATION_POPPLER)
	#endif()
	if(POPPLER_INTERFACE STREQUAL "CPP")
		find_package(Freetype)
		find_package(openjpeg QUIET)
		find_package(Iconv)
		find_package(BZip2)
	elseif(POPPLER_INTERFACE STREQUAL "GLIB")
		find_package(GLIB2 REQUIRED)
		if(NOT DEFINED GLIB2_GOBJECT_LIBRARIES)
			# findGLIB2 on ubuntu does not find the object library due to outdated version of ECM 5.9
			# works fine on macOS - needs ECM >= 6.7
			find_library(GLIB2_GOBJECT_LIBRARIES NAMES gobject-2.0 HINTS ${PC_GLIB2_LIBDIR})
		endif()
	else()
		message(STATUS "Unknown Poppler interface: ${POPPLER_INTERFACE}")
	endif()
	if(POPPLER_FOUND)
	find_file(POPPLER_VERSION_HEADER
		NAMES poppler-version.h
		PATHS ${Poppler_INCLUDE_DIRS}
		NO_DEFAULT_PATH
	)
	if(POPPLER_VERSION_HEADER)
		file(STRINGS "${POPPLER_VERSION_HEADER}" _POPPLER_VERSION_LINE
			REGEX "^#define POPPLER_VERSION \"[^\"]+\""
		)
		if(_POPPLER_VERSION_LINE MATCHES "^#define POPPLER_VERSION \"([^\"]+)\"")
			set(POPPLER_VERSION "${CMAKE_MATCH_1}")
		endif()
	endif()
	message(STATUS "Poppler version: ${POPPLER_VERSION}")
endif()
	message(STATUS "Poppler_INCLUDE_DIRS: ${Poppler_INCLUDE_DIRS}")
endif()
if(WIN32 AND Iconv_FOUND)
    get_filename_component(_ICONV_LIBDIR "${Iconv_LIBRARIES}" DIRECTORY)
    #
	# -- Iconv naming differs between installations:
	#      libiconv.lib / libiconvd.lib
	#      iconv.lib    / iconvd.lib
	#
	find_library(ICONV_RELEASE
		NAMES libiconv iconv
		PATHS "${_ICONV_LIBDIR}"
		NO_DEFAULT_PATH
	)

	find_library(ICONV_DEBUG
		NAMES libiconvd iconvd
		PATHS "${_ICONV_LIBDIR}"
		NO_DEFAULT_PATH
	)
	#
	# -- Fall back to the library found by find_package(Iconv).
	#
	if(NOT ICONV_RELEASE)
		set(ICONV_RELEASE "${Iconv_LIBRARIES}")
	endif()

	if(NOT ICONV_DEBUG)
		set(ICONV_DEBUG "${Iconv_LIBRARIES}")
	endif()
	#
	# -- Configure Release library if found.
	#
	if(ICONV_RELEASE)
		set_property(TARGET Iconv::Iconv PROPERTY
			IMPORTED_LOCATION_RELEASE "${ICONV_RELEASE}"
		)
	else()
		# fallback
		set_property(TARGET Iconv::Iconv PROPERTY
			IMPORTED_LOCATION_RELEASE "${Iconv_LIBRARIES}"
		)
	endif()
	#
	# -- Configure Debug library if found.  If no separate Debug
	#    library exists, use the Release library for Debug as well.
	#
	if(ICONV_DEBUG)
		set_property(TARGET Iconv::Iconv PROPERTY
			IMPORTED_CONFIGURATIONS "DEBUG;RELEASE"
		)
		set_property(TARGET Iconv::Iconv PROPERTY
			IMPORTED_LOCATION_DEBUG "${ICONV_DEBUG}"
		)
	elseif(ICONV_RELEASE)
		set_property(TARGET Iconv::Iconv PROPERTY
			IMPORTED_CONFIGURATIONS "DEBUG;RELEASE"
		)
		set_property(TARGET Iconv::Iconv PROPERTY
			IMPORTED_LOCATION_DEBUG "${ICONV_RELEASE}"
		)
	endif()

    set_property(TARGET Iconv::Iconv PROPERTY INTERFACE_LINK_LIBRARIES
 	   "$<$<CONFIG:Debug>:${ICONV_DEBUG}>"
	   "$<$<NOT:$<CONFIG:Debug>>:${ICONV_RELEASE}>"
	)
    #debugging
   	message(STATUS "Iconv_FOUND        = ${Iconv_FOUND}")
	message(STATUS "Iconv_LIBRARIES    = ${Iconv_LIBRARIES}")
	message(STATUS "Iconv_INCLUDE_DIRS = ${Iconv_INCLUDE_DIRS}")
	get_target_property(_iconv_debug Iconv::Iconv IMPORTED_LOCATION_DEBUG)
	get_target_property(_iconv_release Iconv::Iconv IMPORTED_LOCATION_RELEASE)
	get_target_property(_iconv_location Iconv::Iconv IMPORTED_LOCATION)

	message(STATUS "Iconv target DEBUG   = ${_iconv_debug}")
	message(STATUS "Iconv target RELEASE = ${_iconv_release}")
	message(STATUS "Iconv target LOCATION = ${_iconv_location}")
endif()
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
        # -- Probe the currently installed Ghostscript runtime library.
        #
        # -- This is diagnostic only. It must not be used as the
        # -- GhostPDL headers version.
        #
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
        #
        # -- Report detected Ghostscript configuration
        #
        message(STATUS "Ghostscript library support: ${HAVE_GHOSTSCRIPT_LIBRARY}")
        message(STATUS "GHOSTPDL_INCLUDE_DIRS: ${GHOSTPDL_INCLUDE_DIRS}")
        if(GHOSTPDL_VERSION)
            message(STATUS     "GhostPDL headers version: ${GHOSTPDL_VERSION}"    )
        else()
            message(STATUS     "GhostPDL headers version: unknown"    )
        endif()
        if(GHOSTSCRIPT_VERSION)
            message(STATUS     "Ghostscript runtime library version: ${GHOSTSCRIPT_VERSION}"    )
        endif()
    else()
        message(WARNING "Ghostscript library support requested, but required API headers were not found" )
    endif()
endif()
#
# -- QGLE dependencies
#
if(BUILD_GUI)
    # -- QGLE requires Ghostscript library support.
    if(NOT HAVE_GHOSTSCRIPT_LIBRARY)
        message(FATAL_ERROR
            "BUILD_GUI requires Ghostscript library support.\n"
            "Required GhostPDL headers were not found.\n"
            "Install Ghostscript development headers or "
            "set BUILD_GUI=OFF."
        )
    endif()
    # -- QGLE requires Qt6.
    find_package(Qt6 REQUIRED COMPONENTS
        Core
        Widgets
        Network
        Gui
        OpenGL
        OpenGLWidgets
    )
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)
    set(CMAKE_AUTOUIC ON)
endif()
option(GLE_REGENERATE_CONSTANTS
    "Regenerate GLE constants using Python and SciPy"
    OFF
)
#
# -- CODATA constant generation via python scipy (normally off)
#
add_custom_target(generate_constants
    COMMAND ${CMAKE_COMMAND}
        -DGLE_SOURCE_DIR=${CMAKE_SOURCE_DIR}
        -P ${CMAKE_SOURCE_DIR}/cmake/GenerateConstants.cmake
    COMMENT "Regenerating GLE constants using Python and SciPy"
    VERBATIM
)
if(GLE_REGENERATE_CONSTANTS)
    add_dependencies(gle generate_constants)
endif()
#
# -- Build report
#
set(_BUILD_REPORT_FILENAME "gle-build-report-${CMAKE_SYSTEM_NAME}.txt")
string(TOLOWER "${_BUILD_REPORT_FILENAME}" BUILD_REPORT_FILENAME)
string(TIMESTAMP BUILD_DATE "%Y-%m-%d %H:%M:%S")
set(BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "# -- GLE gle-graphics ${CMAKE_SYSTEM_NAME} Build Report\n")
string(APPEND BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "GLE version         : ${GLE_VERSION}\n")
string(APPEND BUILD_REPORT "Build Date          : ${BUILD_DATE}\n")
string(APPEND BUILD_REPORT "Operating System    : ${CMAKE_SYSTEM_NAME}\n")
string(APPEND BUILD_REPORT "OS Version          : ${CMAKE_SYSTEM_VERSION}\n")
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
	set(BUILD_BITNESS "64-bit")
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
	set(BUILD_BITNESS "32-bit")
else()
	set(BUILD_BITNESS "Unknown")
endif()
string(APPEND BUILD_REPORT "Target Architecture : ${CMAKE_SYSTEM_PROCESSOR} (${BUILD_BITNESS})\n")
string(APPEND BUILD_REPORT "Compiler            : ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}\n")
string(APPEND BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "# -- External Libraries\n")
string(APPEND BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "ZLIB                : ${ZLIB_VERSION}\n")
string(APPEND BUILD_REPORT "JPEG                : ${JPEG_VERSION}\n")
string(APPEND BUILD_REPORT "Boost               : ${Boost_VERSION_STRING}\n")
string(APPEND BUILD_REPORT "TIFF                : ${TIFF_VERSION}\n")
string(APPEND BUILD_REPORT "PNG                 : ${PNG_VERSION_STRING}\n")
string(APPEND BUILD_REPORT "Cairo               : ${CAIRO_VERSION}\n")
string(APPEND BUILD_REPORT "Pixman              : ${PIXMAN_VERSION}\n")
string(APPEND BUILD_REPORT "GhostPDL            : ${GHOSTPDL_VERSION}\n")
string(APPEND BUILD_REPORT "Poppler             : ${POPPLER_VERSION}\n")
if(BUILD_GUI)
string(APPEND BUILD_REPORT "Qt                  : ${Qt6_VERSION}\n")
endif()
if(USE_POPPLER_GLIB)
string(APPEND BUILD_REPORT "GLib2               : ${GLIB2_VERSION}\n")
endif()
string(APPEND BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "# -- CMake Build Options\n")
string(APPEND BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "BUILD_GUI                       : ${BUILD_GUI}\n")
string(APPEND BUILD_REPORT "BUILD_MANIP                     : ${BUILD_MANIP}\n")
string(APPEND BUILD_REPORT "INSTALL_FBUILD                  : ${INSTALL_FBUILD}\n")
string(APPEND BUILD_REPORT "INSTALL_MAKEFMT                 : ${INSTALL_MAKEFMT}\n")
string(APPEND BUILD_REPORT "MSVC_USE_STATIC_RUNTIME         : ${MSVC_USE_STATIC_RUNTIME}\n")
string(APPEND BUILD_REPORT "DEVELOPER_INSTALLATION          : ${DEVELOPER_INSTALLATION}\n")
string(APPEND BUILD_REPORT "BUILD_DEV_TOOLS                 : ${BUILD_DEV_TOOLS}\n")
string(APPEND BUILD_REPORT "INSTALL_DEV_TOOLS               : ${INSTALL_DEV_TOOLS}\n")
string(APPEND BUILD_REPORT "BUILD_MANPAGES                  : ${BUILD_MANPAGES}\n")
string(APPEND BUILD_REPORT "INSTALL_EXAMPLES                : ${INSTALL_EXAMPLES}\n")
string(APPEND BUILD_REPORT "CONSOLE_COLORS                  : ${CONSOLE_COLORS}\n")
string(APPEND BUILD_REPORT "WITH_GHOSTSCRIPT_LIBRARY                : ${WITH_GHOSTSCRIPT_LIBRARY}\n")
string(APPEND BUILD_REPORT "USE_POPPLER_GLIB                : ${USE_POPPLER_GLIB}\n")
string(APPEND BUILD_REPORT "INSTALL_CREATE_FILETYPE_ASSOCIATION : ${INSTALL_CREATE_FILETYPE_ASSOCIATION}\n")
string(APPEND BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "# -- External Content Paths\n")
string(APPEND BUILD_REPORT "#\n")
string(APPEND BUILD_REPORT "GLE_EXAMPLES_LIBRARY_PATH : ${GLE_EXAMPLES_LIBRARY_PATH}\n")
string(APPEND BUILD_REPORT "GLE_USER_MANUAL_PATH      : ${GLE_USER_MANUAL_PATH}\n")
file(WRITE ${CMAKE_BINARY_DIR}/${BUILD_REPORT_FILENAME} "${BUILD_REPORT}")
message(STATUS "Creating ${CMAKE_BINARY_DIR}/${BUILD_REPORT_FILENAME}")
#
# -- GLE build platform information header generation
#
set(GLE_BUILD_OS "${CMAKE_SYSTEM_NAME}")
set(GLE_BUILD_OS_VERSION "${CMAKE_SYSTEM_VERSION}")
# CMAKE_OSX_ARCHITECTURES is authoritative when explicitly set. This is also
# necessary to represent a macOS universal build correctly.
if(APPLE AND CMAKE_OSX_ARCHITECTURES)
    list(JOIN CMAKE_OSX_ARCHITECTURES "," GLE_BUILD_ARCH)
else()
    set(GLE_BUILD_ARCH "${CMAKE_SYSTEM_PROCESSOR}")
endif()
math(EXPR GLE_BUILD_BITNESS "${CMAKE_SIZEOF_VOID_P} * 8")
set(GLE_BUILD_COMPILER "${CMAKE_CXX_COMPILER_ID}")
set(GLE_BUILD_COMPILER_VER "${CMAKE_CXX_COMPILER_VERSION}")
# Record the macOS deployment target when applicable.
if(APPLE)
    set(GLE_BUILD_DEPLOYMENT_TARGET "${CMAKE_OSX_DEPLOYMENT_TARGET}")
else()
    set(GLE_BUILD_DEPLOYMENT_TARGET "")
endif()
set(GLE_BUILD_CONFIG_DIR "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(GLE_BUILD_CONFIG_HEADER "${GLE_BUILD_CONFIG_DIR}/gle-build-config.h")
file(MAKE_DIRECTORY "${GLE_BUILD_CONFIG_DIR}")
file(WRITE "${GLE_BUILD_CONFIG_HEADER}"
"#ifndef GLE_BUILD_CONFIG_H
#define GLE_BUILD_CONFIG_H
// gle-build-config.h - Automatically generated during build - do not edit.

#define GLE_BUILD_OS \"${GLE_BUILD_OS}\"
#define GLE_BUILD_OS_VERSION \"${GLE_BUILD_OS_VERSION}\"
#define GLE_BUILD_ARCH \"${GLE_BUILD_ARCH}\"
#define GLE_BUILD_BITNESS ${GLE_BUILD_BITNESS}
#define GLE_BUILD_COMPILER \"${GLE_BUILD_COMPILER}\"
#define GLE_BUILD_COMPILER_VER \"${GLE_BUILD_COMPILER_VER}\"
#define GLE_BUILD_DEPLOYMENT_TARGET \"${GLE_BUILD_DEPLOYMENT_TARGET}\"
#define GLE_BUILD_GHOSTSCRIPT_HEADERS_VERSION \"${GHOSTPDL_VERSION}\"

#endif
")

message(STATUS "Created ${GLE_BUILD_CONFIG_HEADER}")
message(STATUS "  Build OS:             ${GLE_BUILD_OS} ${GLE_BUILD_OS_VERSION}")
message(STATUS "  Build architecture:   ${GLE_BUILD_ARCH}")
message(STATUS "  Build bitness:        ${GLE_BUILD_BITNESS}-bit")
message(STATUS "  Build compiler:       ${GLE_BUILD_COMPILER} ${GLE_BUILD_COMPILER_VER}")

if(APPLE AND GLE_BUILD_DEPLOYMENT_TARGET)
    message(STATUS "  Deployment target:    macOS ${GLE_BUILD_DEPLOYMENT_TARGET}")
endif()

include_directories(
	${ZLIB_INCLUDE_DIRS}
	${JPEG_INCLUDE_DIRS}
	${Boost_INCLUDE_DIRS}
	${TIFF_INCLUDE_DIRS}
	${PNG_INCLUDE_DIRS}
	${CAIRO_INCLUDE_DIRS}
	${PIXMAN_INCLUDE_DIRS}
	${GHOSTPDL_INCLUDE_DIRS}
	${Poppler_INCLUDE_DIRS}
	${GLIB2_INCLUDE_DIR}
	${GLE_BUILD_CONFIG_DIR}
)
#
# -- compile time definitions
#
add_compile_definitions(
	HAVE_CAIRO
	HAVE_LIBZ
	HAVE_LIBPNG
	HAVE_LIBJPEG
	HAVE_LIBTIFF
	HAVE_EXTRA_FONTS
	HAVE_LIBGLU_H
	$<$<CONFIG:Debug>:GLE_DEBUG_BUILD>
)
if(HAVE_GHOSTSCRIPT_LIBRARY)
   	add_compile_definitions(HAVE_GHOSTSCRIPT_LIBRARY)
endif()
if(APPLE)
	# use __APPLE__ in source code to identify apple/mac platforms which is defined by compiler
	CHECK_INCLUDE_FILE(assert.h    HAVE_ASSERT_H)
	CHECK_INCLUDE_FILE(dlfcn.h     HAVE_DLFCN_H)
	CHECK_INCLUDE_FILE(fcntl.h     HAVE_FCNTL_H)
	CHECK_INCLUDE_FILE(inttypes.h  HAVE_INTTYPES_H)
	CHECK_INCLUDE_FILE(io.h        HAVE_IO_H)
	CHECK_INCLUDE_FILE(search.h    HAVE_SEARCH_H)
	CHECK_INCLUDE_FILE(stdint.h    HAVE_STDINT_H)
	CHECK_INCLUDE_FILE(stdlib.h    HAVE_STDLIB_H)
	CHECK_INCLUDE_FILE(stdlib.h    STDC_HEADERS)
	CHECK_INCLUDE_FILE(stddef.h    STDC_HEADERS)
	CHECK_INCLUDE_FILE(stddef.h    HAVE_STDDEF_H)
	CHECK_INCLUDE_FILE(string.h    HAVE_STRING_H)
	CHECK_INCLUDE_FILE(strings.h   HAVE_STRINGS_H)
	CHECK_INCLUDE_FILE_CXX(cstring HAVE_CSTRING)
	CHECK_INCLUDE_FILE(sys/time.h  HAVE_SYS_TIME_H)
	CHECK_INCLUDE_FILE(sys/types.h HAVE_SYS_TYPES_H)
	CHECK_INCLUDE_FILE(sys/wait.h  HAVE_SYS_WAIT_H)
	CHECK_INCLUDE_FILE(sys/stat.h  HAVE_SYS_STAT_H)
	CHECK_INCLUDE_FILE(unistd.h    HAVE_UNISTD_H)
	CHECK_INCLUDE_FILE(sys/socket.h HAVE_SOCKETS)
#	add_compile_options(-framework OpenGL)
#	add_compile_options(-std=c++11)  per target config
#	add_compile_options(-Wno-c++11-compat-deprecated-writable-strings)
	add_compile_options(-Wno-unsequenced)
	add_compile_options(-Wno-macro-redefined)
	add_compile_options(-Wno-deprecated-register)
	add_compile_options(-Wno-deprecated-declarations)
	add_compile_definitions(BOOST_MATH_DISABLE_DEPRECATED_03_WARNING)
endif()
if(UNIX AND NOT APPLE)
	# use __unix__ in source code to identify linux platforms which is defined by compiler
	CHECK_INCLUDE_FILE(assert.h    HAVE_ASSERT_H)
	CHECK_INCLUDE_FILE(dlfcn.h     HAVE_DLFCN_H)
	CHECK_INCLUDE_FILE(fcntl.h     HAVE_FCNTL_H)
	CHECK_INCLUDE_FILE(inttypes.h  HAVE_INTTYPES_H)
	CHECK_INCLUDE_FILE(io.h        HAVE_IO_H)
	CHECK_INCLUDE_FILE(search.h    HAVE_SEARCH_H)
	CHECK_INCLUDE_FILE(stdint.h    HAVE_STDINT_H)
	CHECK_INCLUDE_FILE(stdlib.h    HAVE_STDLIB_H)
	CHECK_INCLUDE_FILE(stdlib.h    STDC_HEADERS)
	CHECK_INCLUDE_FILE(stddef.h    STDC_HEADERS)
	CHECK_INCLUDE_FILE(stddef.h    HAVE_STDDEF_H)
	CHECK_INCLUDE_FILE(string.h    HAVE_STRING_H)
	CHECK_INCLUDE_FILE(strings.h   HAVE_STRINGS_H)
	CHECK_INCLUDE_FILE_CXX(cstring HAVE_CSTRING)
	CHECK_INCLUDE_FILE(sys/time.h  HAVE_SYS_TIME_H)
	CHECK_INCLUDE_FILE(sys/types.h HAVE_SYS_TYPES_H)
	CHECK_INCLUDE_FILE(sys/stat.h  HAVE_SYS_STAT_H)
	CHECK_INCLUDE_FILE(sys/wait.h  HAVE_SYS_WAIT_H)
	CHECK_INCLUDE_FILE(unistd.h    HAVE_UNISTD_H)
	CHECK_INCLUDE_FILE(sys/socket.h HAVE_SOCKETS)
	add_compile_options(-Wno-deprecated)
	add_compile_options(-Wno-write-strings)
	add_compile_options(-Wno-stringop-overflow)
	add_compile_options(-Wno-deprecated-declarations)
	add_compile_options(-fpermissive)
	add_compile_options(-fPIC)
	#add_compile_options(-no-pie)
endif()
if(WIN32)
	# use _WIN32 in source code to identify windows platforms which is defined by compiler
	add_compile_definitions(
		NO_CYGWIN
		NOMINMAX
		CAIRO_WIN32_STATIC_BUILD
		HAVE_SOCKETS
		_HAS_STD_BYTE=0
	)
	CHECK_INCLUDE_FILE(assert.h    HAVE_ASSERT_H)
	CHECK_INCLUDE_FILE(dlfcn.h     HAVE_DLFCN_H)
	CHECK_INCLUDE_FILE(fcntl.h     HAVE_FCNTL_H)
	CHECK_INCLUDE_FILE(inttypes.h  HAVE_INTTYPES_H)
	CHECK_INCLUDE_FILE(io.h        HAVE_IO_H)
	CHECK_INCLUDE_FILE(search.h    HAVE_SEARCH_H)
	CHECK_INCLUDE_FILE(stdint.h    HAVE_STDINT_H)
	CHECK_INCLUDE_FILE(stdlib.h    HAVE_STDLIB_H)
	CHECK_INCLUDE_FILE(stdlib.h    STDC_HEADERS)
	CHECK_INCLUDE_FILE(stddef.h    STDC_HEADERS)
	CHECK_INCLUDE_FILE(stddef.h    HAVE_STDDEF_H)
	CHECK_INCLUDE_FILE(string.h    HAVE_STRING_H)
	CHECK_INCLUDE_FILE(strings.h   HAVE_STRINGS_H)
	CHECK_INCLUDE_FILE_CXX(cstring HAVE_CSTRING)
	CHECK_INCLUDE_FILE(sys/time.h  HAVE_SYS_TIME_H)
	CHECK_INCLUDE_FILE(sys/types.h HAVE_SYS_TYPES_H)
	CHECK_INCLUDE_FILE(sys/stat.h  HAVE_SYS_STAT_H)
	CHECK_INCLUDE_FILE(sys/wait.h  HAVE_SYS_WAIT_H)
	CHECK_INCLUDE_FILE(unistd.h    HAVE_UNISTD_H)
	# should comment out and modify code so these warnings are not thrown
	add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
	add_compile_definitions(_SILENCE_STDEXT_HASH_DEPRECATION_WARNINGS)
	add_compile_definitions(_SILENCE_ALL_MS_EXT_DEPRECATION_WARNINGS)
	add_compile_options(/FS)
	add_compile_options(/wd4290)
	add_compile_options(/wd4244)
	add_compile_options(/wd4099)
	add_compile_options(/wd4305) # double to float truncation
	add_compile_options(/wd4805) # = unsafe mix of type in and type bool
	add_compile_options(/wd4804) # < unsafe use of type bool
	add_compile_options(/wd4267) # 64 bit only: conversion from size_t to int possible loss of data
	add_compile_options(/wd4477) # 'sprintf' : format string '%08lx' requires an argument of type 'unsigned long ', but variadic argument 1 has type 'DWORD64' [C:\sandbox\gle\build-x64\gui\qgle.vcxproj])
	#set(CONFIG_H_SOURCE "config.h.cmake")
endif()

if(CURSES_HAVE_CURSES_H)
	add_compile_definitions(HAVE_CURSES_H)
endif()
if(CURSES_HAVE_NCURSES_H)
	add_compile_definitions(HAVE_NCURSES_H)
endif()
if(HAVE_SYS_TYPES_H)
    add_compile_definitions(HAVE_SYS_TYPES_H)
endif()
if(HAVE_STDINT_H)
    add_compile_definitions(HAVE_STDINT_H)
endif()
if(HAVE_STDDEF_H)
    add_compile_definitions(HAVE_STDDEF_H)
endif()
if(HAVE_ASSERT_H)
	add_compile_definitions(HAVE_ASSERT_H)
endif()
if(HAVE_DLFCN_H)
	add_compile_definitions(HAVE_DLFCN_H)
endif()
if(HAVE_FCNTL_H)
	add_compile_definitions(HAVE_FCNTL_H)
endif()
if(HAVE_INTTYPES_H)
	add_compile_definitions(HAVE_INTTYPES_H)
endif()
if(HAVE_IO_H)
	add_compile_definitions(HAVE_IO_H)
endif()
if(HAVE_SEARCH_H)
	add_compile_definitions(HAVE_SEARCH_H)
endif()
if(HAVE_STDLIB_H)
	add_compile_definitions(HAVE_STDLIB_H)
endif()
if(STDC_HEADERS)
	add_compile_definitions(STDC_HEADERS)
endif()
if(HAVE_STRING_H)
	add_compile_definitions(HAVE_STRING_H)
endif()
if(HAVE_STRINGS_H)
	add_compile_definitions(HAVE_STRINGS_H)
endif()
if(HAVE_CSTRING)
	add_compile_definitions(HAVE_CSTRING)
endif()
if(HAVE_SYS_TIME_H)
	add_compile_definitions(HAVE_SYS_TIME_H)
endif()
if(HAVE_SYS_WAIT_H)
	add_compile_definitions(HAVE_SYS_WAIT_H)
endif()
if(HAVE_SYS_STAT_H)
	add_compile_definitions(HAVE_SYS_STAT_H)
endif()
if(HAVE_UNISTD_H)
	add_compile_definitions(HAVE_UNISTD_H)
endif()
set(POPPLER_LIBRARIES_GLE )
if(POPPLER_FOUND)
	add_compile_definitions(HAVE_POPPLER)
	if(POPPLER_INTERFACE STREQUAL "CPP")
		add_compile_definitions(POPPLER_CPP)
		set(POPPLER_LIBRARIES_GLE
			${Poppler_LIBRARIES}
			Iconv::Iconv
			Freetype::Freetype
			${OPENJPEG_LIBRARIES}
			${BZIP2_LIBRARIES}
	 	)
	elseif(POPPLER_INTERFACE STREQUAL "GLIB")
		add_compile_definitions(POPPLER_GLIB)
		set(POPPLER_LIBRARIES_GLE
			${Poppler_LIBRARIES}
			GLIB2::GLIB2
			${GLIB2_GOBJECT_LIBRARIES}
	 	)
	else()
		message(STATUS "ERROR Unknown Poppler Interface ${POPPLER_INTERFACE}")
	endif()
	message(STATUS "ALL POPPLER LIBRARIES: ${POPPLER_LIBRARIES_GLE}")
endif()
if(NOT CONSOLE_COLORS)
	add_compile_definitions(NO_CONSOLE_COLORS)
endif()
add_subdirectory(gle)
if(BUILD_MANIP)
	add_subdirectory(manip)
endif()
add_subdirectory(fbuild)
add_subdirectory(makefmt)
add_subdirectory(fonts)
add_subdirectory(TeX)
add_dependencies(fbuild gle)
add_dependencies(makefmt gle)
add_dependencies(fonts fbuild makefmt)
add_dependencies(inittex gle fonts fbuild makefmt)
if(BUILD_GUI)
add_subdirectory(gui)
add_dependencies(qgle gle inittex)
endif()
if(BUILD_MANPAGES)
add_subdirectory(docs/man)
endif()
if(BUILD_DEV_TOOLS)
	message(STATUS "Building Developer Tools")
	add_subdirectory(dev_tools)
endif()
#
# -- Install supporting files
#
# documentation file installation in doc folder
# assume system installation FHS
set(MY_DESTINATION ${CMAKE_INSTALL_DOCDIR})
if(DEVELOPER_INSTALLATION OR WIN32)
	# install one directory above executable
	set(MY_DESTINATION doc)
endif()
install(FILES
	../doc/LICENSE.txt
	../doc/README.txt
	../doc/ChangeLog.txt
	"${CMAKE_BINARY_DIR}/${BUILD_REPORT_FILENAME}"
	CONFIGURATIONS Release Debug
	DESTINATION ${MY_DESTINATION}
)
#
# -- Install manual from gle-manual repo
#
install(FILES
	${GLE_USER_MANUAL_PATH}/gle-manual.pdf
	DESTINATION ${MY_DESTINATION}
	CONFIGURATIONS Release Debug
	OPTIONAL
)
#
# -- Install any documentation files from the library in the doc directory
#
install(DIRECTORY
	${GLE_EXAMPLES_LIBRARY_PATH}/include/
	DESTINATION ${MY_DESTINATION}
	CONFIGURATIONS Release Debug
	OPTIONAL
	FILES_MATCHING
	PATTERN "*.txt"
	PATTERN "*.pdf"
	PATTERN "compat" EXCLUDE
)
#
# -- Install include files from gle-library repo in gleinc
#
set(MY_DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/${PROJECT_NAME}/gleinc)
if(DEVELOPER_INSTALLATION OR WIN32)
	# install one directory above executable
	set(MY_DESTINATION gleinc)
endif()

install(DIRECTORY
	${GLE_EXAMPLES_LIBRARY_PATH}/include/
	DESTINATION ${MY_DESTINATION}
	CONFIGURATIONS Release Debug
	OPTIONAL
	FILES_MATCHING
	PATTERN "*.gle"
)
#
# -- Install examples
#
if(INSTALL_EXAMPLES)
	set(MY_DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/${PROJECT_NAME}/examples)
	if(DEVELOPER_INSTALLATION OR WIN32)
		# install one directory above executable
		set(MY_DESTINATION examples)
	endif()

	foreach(ITEM IN LISTS EXAMPLES_TO_INSTALL)
		message(STATUS "Including example ${ITEM} in installation.")
		install(DIRECTORY
			${GLE_EXAMPLES_LIBRARY_PATH}/src/${ITEM}
			DESTINATION ${MY_DESTINATION}
			CONFIGURATIONS Release Debug
			OPTIONAL
			FILES_MATCHING
			PATTERN "*.gle"
			PATTERN "*.csv"
			PATTERN "*.dat"
		)
	endforeach()
endif()
#
# -- Install the installation script and run it to create filetype association
#
if(UNIX)
	# assume system installation FHS
	set(MY_DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/${PROJECT_NAME})
	if(DEVELOPER_INSTALLATION)
		# install one directory above executable
		set(MY_DESTINATION .)
	endif()
	install(FILES ../scripts/install.sh
			CONFIGURATIONS Release Debug
			DESTINATION ${MY_DESTINATION}
			PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
                GROUP_READ GROUP_EXECUTE
                WORLD_READ WORLD_EXECUTE
			)
	if(INSTALL_CREATE_FILETYPE_ASSOCIATION)
		message(${MY_DESTINATION})
		install(CODE
			"execute_process(COMMAND ${CMAKE_INSTALL_PREFIX}/${MY_DESTINATION}/install.sh --create_filetype_association)"
    )
	endif()
endif()
if(WIN32)
	# assume system installation FHS
	set(MY_DESTINATION ${CMAKE_INSTALL_DATAROOTDIR}/${PROJECT_NAME})
	if(DEVELOPER_INSTALLATION)
		# install one directory above executable
		set(MY_DESTINATION .)
	endif()
	install(FILES ../scripts/install.cmd
			CONFIGURATIONS Release Debug
			DESTINATION ${MY_DESTINATION}
			)
	if(INSTALL_CREATE_FILETYPE_ASSOCIATION)
		message(${MY_DESTINATION})
		install(CODE
			"execute_process(COMMAND ${CMAKE_INSTALL_PREFIX}/${MY_DESTINATION}/install.cmd --create_filetype_association)"
    )
	endif()
endif()
