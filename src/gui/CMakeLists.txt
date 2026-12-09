#
# -- qgle - the GUI previewer for GLE requires Qt6
#
if (WIN32)
    add_compile_definitions(_HAS_STD_BYTE=1)
    add_compile_options(/FS)
endif()


# ------------------------------------------------------------
# QGLE icon generation
# ------------------------------------------------------------
#
# -- QGLE icon paths
#
set(GLE_GRAPHICS_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/../../graphics"
)
set(GLE_PACKAGING_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/../../packaging"
)
set(GLE_ICON_GENERATOR
    "${CMAKE_CURRENT_SOURCE_DIR}/../../scripts/generate_icons.py"
)
set(GLE_ICONS_QRC
    "${GLE_GRAPHICS_DIR}/gle-icons.qrc"
)
# Platform-specific icon output
if(WIN32)
    set(GLE_PLATFORM_ICONS
        "${GLE_PACKAGING_DIR}/windows/qgle.ico"
        "${GLE_PACKAGING_DIR}/windows/gle-document.ico"
    )

elseif(APPLE)
    set(GLE_PLATFORM_ICONS
        "${GLE_PACKAGING_DIR}/macos/qgle.icns"
        "${GLE_PACKAGING_DIR}/macos/gle-document.icns"
    )

else()
    set(GLE_PLATFORM_ICONS
        "${GLE_PACKAGING_DIR}/linux/qgle.png"
        "${GLE_PACKAGING_DIR}/linux/gle-document.png"
    )
endif()

if(REGENERATE_ICONS)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
else()
    set(Python3_EXECUTABLE python)
endif()
#
# -- GLE icon regeneration
#
add_custom_target(regenerate_icons
    COMMAND
        "${Python3_EXECUTABLE}"
        "${GLE_ICON_GENERATOR}"
    COMMENT "Regenerating GLE icons for all platforms"
    VERBATIM
)

#
# -- Windows executable resources
#
if(WIN32)
    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/qgle.rc.in"
        "${CMAKE_CURRENT_BINARY_DIR}/qgle.rc"
        @ONLY
    )

    set_source_files_properties(
        "${CMAKE_CURRENT_BINARY_DIR}/qgle.rc"
        PROPERTIES
            OBJECT_DEPENDS "${GLE_PLATFORM_ICONS}"
    )
endif()

add_executable(qgle WIN32 MACOSX_BUNDLE
	about.cpp
	3dviewer.cpp
	amove.cpp
	arc.cpp
	circle.cpp
	colourbutton.cpp
	colourpicker.cpp
	component.cpp
	consolewindow.cpp
	dialogues.cpp
#    downloader.cpp
	drawingobject.cpp
	ellipse.cpp
	fileinfo.cpp
	gledrawing.cpp
	grid.cpp
	line.cpp
	main.cpp
	mainwindow.cpp
	newfile.cpp
	objectblocks.cpp
	polararray.cpp
	propertyeditor.cpp
	propertymodel.cpp
	qgle_statics.cpp
	qgs.cpp
	qgslibloader.cpp
	serverthread.cpp
	settings.cpp
	settings_dialogue.cpp
	snapline.cpp
	text.cpp
	variantdelegate.cpp
	$<$<PLATFORM_ID:Darwin>:macspecific.cpp>
	$<$<PLATFORM_ID:Windows>:${CMAKE_CURRENT_BINARY_DIR}/qgle.rc>
	qgle.qrc
	${GLE_ICONS_QRC}
)
if(REGENERATE_ICONS)
    add_dependencies(qgle regenerate_icons)
endif()
#
# - care must be taken with library order for Linux
#
# order matters: first static files (and libgle), then dynamic libraries
list(APPEND QGLE_LIBRARIES
	gle-graphics_s
	${ZLIB_LIBRARIES}
	${PNG_LIBRARIES}
	${PIXMAN_LIBRARIES}
)
if(UNIX OR APPLE)
	# these come in QT on windows
	list(APPEND QGLE_LIBRARIES
		${JPEG_LIBRARIES}
		TIFF::TIFF
	)
endif()

list(APPEND QGLE_LIBRARIES
	Qt::Core
	Qt::Gui
	Qt::Network
	Qt::Widgets
	Qt::OpenGL
	Qt::OpenGLWidgets
	${CAIRO_LIBRARIES}
	${CMAKE_DL_LIBS}
)

if(UNIX AND NOT APPLE)
	list(APPEND QGLE_LIBRARIES
 		glut
 		GLU
 		GL
	)
endif()
if(WIN32)
	list(APPEND QGLE_LIBRARIES
	 msimg32.lib
	 opengl32.lib
	 glu32.lib
	)
endif()
if(ZSTD_FOUND)
	list(APPEND QGLE_LIBRARIES
 		zstd::libzstd_static
 	)
endif()

if(DEFLATE_FOUND)
	list(APPEND QGLE_LIBRARIES
		${DEFLATE_LIBRARIES}
	)
endif()

if(JBIG_FOUND)
	list(APPEND QGLE_LIBRARIES
		JBIG::JBIG
	)
endif()

if(LibLZMA_FOUND)
	list(APPEND QGLE_LIBRARIES
		${LIBLZMA_LIBRARIES}
	)
endif()

if(POPPLER_FOUND)
	list(APPEND QGLE_LIBRARIES
		${POPPLER_LIBRARIES_GLE}
 	)
endif()

target_link_libraries ( qgle LINK_PUBLIC
	${QGLE_LIBRARIES}
	)

if(UNIX AND NOT APPLE)
 	#target_link_options(qgle PUBLIC -no-pie)
	qt_import_plugins( qgle
  		INCLUDE_BY_TYPE platforms
	)
	install(
	    FILES "${GLE_PACKAGING_DIR}/linux/qgle.png"
	    DESTINATION "${CMAKE_INSTALL_DATADIR}/icons/hicolor/256x256/apps"
	)
endif()

if(APPLE)
	#openGL is deprecated on macOS starting at 10.9; this silences the warning
	#add_compile_definitions(Q_OS_APPLE)
	add_compile_options(-Wno-deprecated-declarations)
	target_link_libraries ( qgle LINK_PUBLIC
	lzma
	"-framework AppKit"
	"-framework GSS"
	"-framework IOKit"
	"-framework Security"
    "-framework Cocoa"
    # "-framework OpenGL"
    "-framework SystemConfiguration"
    "-framework Carbon"
	)
	set_source_files_properties(
        ${GLE_PLATFORM_ICONS}
        PROPERTIES
            MACOSX_PACKAGE_LOCATION Resources
    )
    target_sources(qgle PRIVATE
        ${GLE_PLATFORM_ICONS}
    )
    set_target_properties(qgle PROPERTIES
        MACOSX_BUNDLE_ICON_FILE "qgle.icns"
    )
	set_target_properties(qgle PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_SOURCE_DIR}/../packaging/macos/Info.plist.in"
        MACOSX_BUNDLE_BUNDLE_NAME "QGLE"
        MACOSX_BUNDLE_GUI_IDENTIFIER "org.gle-graphics.qgle"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
    )
endif()
set_target_properties(qgle PROPERTIES DEBUG_POSTFIX ${CMAKE_DEBUG_POSTFIX})

install(TARGETS qgle
    	CONFIGURATIONS Release Debug
    	RUNTIME
    	BUNDLE DESTINATION bin  # setting this to Applications causes problems with cpack
    )
