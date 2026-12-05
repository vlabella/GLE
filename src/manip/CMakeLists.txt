#
# -- CmakeLists.txt for manip program
#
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

add_executable(manip
	cell.cpp
	cmd.cpp
	eval.cpp
	filemenu.cpp
	fn.cpp
	general.cpp
	keyword.cpp
	manip.cpp
	mjl.cpp
	polish.cpp
	sub.cpp
	token.cpp
	var.cpp
	varargs.cpp
	$<$<PLATFORM_ID:Linux>:unix_extra.cpp>
	$<$<PLATFORM_ID:Linux>:unixinkey.cpp>
	$<$<PLATFORM_ID:Linux>:unixscr.cpp>
	$<$<PLATFORM_ID:Darwin>:unix_extra.cpp>
	$<$<PLATFORM_ID:Darwin>:unixinkey.cpp>
	$<$<PLATFORM_ID:Darwin>:unixscr.cpp>
	$<$<PLATFORM_ID:Windows>:turbo.cpp>
	$<$<PLATFORM_ID:Windows>:turboscr.cpp>
	$<$<PLATFORM_ID:Windows>:inkey.cpp>
	../gle/cutils.cpp
	../gle/file_io.cpp
)

if(WIN32)
	target_link_libraries(manip LINK_PUBLIC
		opengl32.lib
		wsock32.lib
		Ws2_32.lib
		msimg32.lib
	)
endif()

#target_compile_definitions(manip PRIVATE NOKEYPAD)

target_link_libraries(manip PRIVATE ${CURSES_LIBRARIES})
target_include_directories(manip SYSTEM PRIVATE ${CURSES_INCLUDE_DIRS})

set_target_properties(manip PROPERTIES DEBUG_POSTFIX ${CMAKE_DEBUG_POSTFIX})

set(TARGET_NAME manip)
install(TARGETS ${TARGET_NAME}
        CONFIGURATIONS Release Debug
        RUNTIME
    )

# if(MSVC_INSTALL_MSVC_RUNTIME OR NOT WIN32)
#     install(TARGETS ${TARGET_NAME}
#       CONFIGURATIONS Release Debug
#       RUNTIME
#       BUNDLE DESTINATION bin  # setting this to Applications causes problems with cpack
#     )
# else()
#     install(TARGETS ${TARGET_NAME}
#       CONFIGURATIONS Release Debug
#       RUNTIME
#         PRE_EXCLUDE_REGEXES
#             ".*msvcp.*"
#             ".*vcruntime.*"
#             ".*concrt.*"
#             ".*api-ms-win.*"
#             ".*ucrtbase.*"
#     )
# endif()

