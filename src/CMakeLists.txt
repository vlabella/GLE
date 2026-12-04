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
# for includes
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../cmake")
find_package(ECM CONFIG NO_MODULE) # optional extra-cmake-modules needed for find_poppler
if(ECM_FOUND)
	list(INSERT CMAKE_MODULE_PATH 0 ${ECM_MODULE_PATH})
endif()
set( CMAKE_OSX_DEPLOYMENT_TARGET "10.15" CACHE STRING "Minimum OS X deployment version")	# minimum supported by apple
add_compile_definitions(GLEVN="${GLE_VERSION}")
set( CMAKE_DEBUG_POSTFIX  "d")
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
option(BUILD_MANIP "Build manip program (unsupported)" OFF)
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

include(Packaging)
include(Testing)
#
# -- external libraries user can pass ***_ROOT to modify search location
#
find_package(ZLIB REQUIRED)
find_package(Boost CONFIG)
find_package(JPEG)

include(Tiff)
include(Png)
include(Cairo)
include(Pixman)
include(Poppler)
include(Ghostscript)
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

include(BuildConstants)
include(BuildReport)
include(BuildConfig)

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
