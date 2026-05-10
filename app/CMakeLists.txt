add_executable(atelier
    main.cpp
    application.cpp
    options.cpp
    version.cpp
    signals.cpp
    early_config.cpp
    unique_instance.cpp
    sanity.cpp
    log.cpp
    i18n.cpp
)

if(NOT ATELIER_CONSOLE_BUILD)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GTK4 IMPORTED_TARGET gtk4)
    if(GTK4_FOUND)
        target_sources(atelier PRIVATE gui/gui.cpp)
        target_link_libraries(atelier PRIVATE PkgConfig::GTK4)
        target_compile_definitions(atelier PRIVATE ATELIER_HAVE_GUI=1)
    else()
        message(WARNING "GTK4 not found — building without the graphical bootstrap (install gtk4 to enable)")
    endif()
endif()

if(APPLE)
    target_sources(atelier PRIVATE platform/platform_macos.cpp)
elseif(WIN32)
    target_sources(atelier PRIVATE platform/platform_windows.cpp)
else()
    target_sources(atelier PRIVATE platform/platform_linux.cpp)
endif()

target_include_directories(atelier
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(atelier
    PRIVATE
        CLI11::CLI11
        atelier_warnings
)

if(ATELIER_CONSOLE_BUILD)
    target_compile_definitions(atelier PRIVATE ATELIER_CONSOLE_COMPILATION=1)
endif()

set_target_properties(atelier PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)
