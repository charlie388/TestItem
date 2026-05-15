cmake_minimum_required(VERSION 3.19)
project(TestItem LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

set(CMAKE_AUTORCC ON)
qt_add_executable(TestItem
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    object/testitem.h object/testitem.cpp object/testitem.ui
    object/testitem01form.h object/testitem01form.cpp object/testitem01form.ui
    object/testitem02form.h object/testitem02form.cpp object/testitem02form.ui
    object/testitem03form.h object/testitem03form.cpp object/testitem03form.ui
    object/testform.h
    resource.qrc
    object/testitem04form.h object/testitem04form.cpp object/testitem04form.ui

)

target_link_libraries(TestItem
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS TestItem
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET TestItem
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
