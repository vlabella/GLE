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
# NSIS bitmap resources

#need to normalize and make absolute for github runners for some reason
# NSIS bitmap resources
get_filename_component(NSIS_RESOURCE_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/../packaging/windows"
    REALPATH
)
# Convert paths to native Windows format
file(TO_NATIVE_PATH
    "${NSIS_RESOURCE_DIR}/nsis_banner_image.bmp"
    NSIS_BANNER_IMAGE
)
file(TO_NATIVE_PATH
    "${NSIS_RESOURCE_DIR}/nsis_welcome_image.bmp"
    NSIS_WELCOME_IMAGE
)
set(CPACK_NSIS_MUI_HEADERIMAGE "${NSIS_BANNER_IMAGE}")
set(CPACK_NSIS_MUI_WELCOMEFINISHPAGE_BITMAP "${NSIS_WELCOME_IMAGE}")

set(CPACK_NSIS_MUI_ICON "${CMAKE_CURRENT_SOURCE_DIR}/gui/images/gle.ico")
set(CPACK_NSIS_MUI_UNIICON "${CMAKE_CURRENT_SOURCE_DIR}/gui/images/gle.ico")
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
set(CPACK_NSIS_EXTRA_INSTALL_COMMANDS [=[
  Exec '"$INSTDIR\bin\qgle.exe" -finddeps "$INSTDIR\glerc.old"'
  WriteRegStr HKCR ".gle" "" "GLEFile"
  WriteRegStr HKCR "GLEFile" "" "GLE Script"
  WriteRegStr HKCR "GLEFile\DefaultIcon" "" "$INSTDIR\bin\qgle.exe,-102"
  WriteRegStr HKCR "GLEFile\shell\open\command" "" '"$INSTDIR\bin\qgle.exe" "%1"'
  WriteRegStr HKCR "GLEFile\shell\edit" "" "Edit GLE Script"
  WriteRegStr HKCR "GLEFile\shell\edit\command" "" '"$INSTDIR\bin\qgle.exe" "%1"'
  System::Call 'Shell32::SHChangeNotify(i 0x8000000, i 0, i 0, i 0)'
]=])

set(CPACK_NSIS_EXTRA_UNINSTALL_COMMANDS [=[
  DeleteRegKey HKCR ".gle"
  DeleteRegKey HKCR "GLEFile"
  System::Call 'Shell32::SHChangeNotify(i 0x8000000, i 0, i 0, i 0)'
]=])

#
# -- Debian package specific settings
#
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)
set(CPACK_DEBIAN_PACKAGE_SECTION "graphics")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Vincent LaBella")
set(CPACK_DEBIAN_PACKAGE_DESCRIPTION "GLE Graphics Layout Engine")
set(CPACK_DEBIAN_PACKAGE_HOMEPAGE "glx.sourceforge.io")
set(CPACK_DEBIAN_PACKAGE_ARCHITECTURE "${GLE_BUILD_ARCH_TAG}")
#
# -- RPM
#
set(CPACK_RPM_PACKAGE_ARCHITECTURE "${GLE_BUILD_ARCH_TAG}")

#
# -- WiX MSI installer settings
#
if(WIN32 AND WIX_NSIS)

    # Generate once and NEVER change for the same product.
    set(CPACK_WIX_UPGRADE_GUID
        "REPLACE-WITH-PERMANENT-UPGRADE-GUID"
    )

    # Allow WiX to generate a new Product GUID for each release.
    # Do not set CPACK_WIX_PRODUCT_GUID.

    set(CPACK_WIX_PRODUCT_ICON
        "${CMAKE_CURRENT_SOURCE_DIR}/gui/images/gle.ico"
    )

    set(CPACK_WIX_PROGRAM_MENU_FOLDER "GLE")

    set(CPACK_WIX_PROPERTY_ARPURLINFOABOUT
        "https://glx.sourceforge.io"
    )

endif()
#
# -- DragNDrop MacOS dmg settings
#
set(CPACK_DMG_FORMAT "UDBZ")

include(CPack)