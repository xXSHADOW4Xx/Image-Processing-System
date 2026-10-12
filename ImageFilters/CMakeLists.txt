cmake_minimum_required(VERSION 3.19)
project(ImageFilters LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(ImageFilters
    WIN32 MACOSX_BUNDLE
    main.cpp
    widget.cpp
    widget.h
    widget.ui
    filters.h

)

target_link_libraries(ImageFilters
    PRIVATE
        Qt::Core
        Qt::Widgets
)
target_link_options(ImageFilters PRIVATE "-Wl,--allow-multiple-definition")

install(TARGETS ImageFilters
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ImageFilters
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
