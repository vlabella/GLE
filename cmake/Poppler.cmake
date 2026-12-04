#
# -- poppler  and Iconv if win32
#
find_package(Poppler)
if(POPPLER_FOUND)
	#
	# -- Poppler interface
	#
	# Use the cross-platform C++ interface by default. The GLib interface
	# can be explicitly enabled for platforms where it is available.
	#
	set(POPPLER_INTERFACE "CPP")
	if(USE_POPPLER_GLIB)
		set(POPPLER_INTERFACE "GLIB")
	endif()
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
