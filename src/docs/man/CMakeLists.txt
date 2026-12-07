# docs/man/CMakeLists.txt
# -- Man pages are supported on Linux and macOS only
if(WIN32)
    return()
endif()
cmake_minimum_required(VERSION 3.16)

include(GNUInstallDirs)
#
# -- Find Pandoc and gzip
#
find_program(PANDOC_EXECUTABLE pandoc REQUIRED)
find_program(GZIP_EXECUTABLE gzip REQUIRED)
#
# -- Markdown man page sources
#
set(MAN_SOURCES
    gle
    qgle
)
if(BUILD_MANIP)
    list(APPEND MAN_SOURCES manip)
endif()
#
# -- Generate man pages
#
set(MAN1_GENERATED "")
foreach(name IN LISTS MAN_SOURCES)
    set(md_source
        "${CMAKE_CURRENT_SOURCE_DIR}/${name}.md"
    )
    set(md_configured
        "${CMAKE_CURRENT_BINARY_DIR}/${name}.md"
    )
    set(man
        "${CMAKE_CURRENT_BINARY_DIR}/${name}.1"
    )
    set(man_gz
        "${CMAKE_CURRENT_BINARY_DIR}/${name}.1.gz"
    )
    #
    # -- Configure Markdown (expand CMake variables)
    #
    string(TIMESTAMP GLE_MAN_DATE "%Y-%m-%d") # not used
    configure_file(
        "${md_source}"
        "${md_configured}"
        @ONLY
    )
    #
    # -- Markdown -> man page
    #
    add_custom_command(
        OUTPUT "${man}"
        COMMAND "${PANDOC_EXECUTABLE}"
            --standalone
            --from=markdown
            --to=man
            --output "${man}"
            "${md_configured}"
        DEPENDS "${md_configured}"
        VERBATIM
        COMMENT "Generating ${name}.1"
    )
    #
    # -- Compress man page
    #
    add_custom_command(
        OUTPUT "${man_gz}"
        COMMAND "${GZIP_EXECUTABLE}"
            -f -c "${man}"
        COMMAND_EXPAND_LISTS
        DEPENDS "${man}"
        VERBATIM
        COMMENT "Compressing ${name}.1"
    )
    list(APPEND MAN1_GENERATED "${man_gz}")
endforeach()
#
# -- Build man pages by default
#
add_custom_target(manpages ALL
    DEPENDS ${MAN1_GENERATED}
)
#
# -- Install man pages
#
install(
    FILES ${MAN1_GENERATED}
    CONFIGURATIONS Release Debug
    DESTINATION "${CMAKE_INSTALL_MANDIR}/man1"
)