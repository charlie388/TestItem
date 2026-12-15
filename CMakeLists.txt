cmake_minimum_required(VERSION 3.19)
project(TestItem LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

set(CMAKE_AUTORCC ON)
qt_add_executable(TestItem
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.h mainwindow.cpp mainwindow.ui
    testitem.h testitem.cpp testitem.ui
    testform/testform.h
    testform/testitem01form.h testform/testitem01form.cpp testform/testitem01form.ui
    testform/testitem02form.h testform/testitem02form.cpp testform/testitem02form.ui
    testform/testitem03form.h testform/testitem03form.cpp testform/testitem03form.ui
    testform/testitem04form.h testform/testitem04form.cpp testform/testitem04form.ui
    resource.qrc
    factory_format.h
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
