cmake_minimum_required(VERSION 3.19)

project(MeinhardtPlane LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

include(CTest)

add_subdirectory(src/core)

qt_add_executable(MeinhardtPlane
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
)

target_link_libraries(MeinhardtPlane
    PRIVATE
        Qt::Core
        Qt::Widgets
        meinhardt_core
)

# Консольная демонстрация ядра
add_executable(meinhardt_demo
    examples/core_demo.cpp
)

target_link_libraries(meinhardt_demo
    PRIVATE
        meinhardt_core
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

include(GNUInstallDirs)

install(TARGETS MeinhardtPlane
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET MeinhardtPlane
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)

install(SCRIPT ${deploy_script})
