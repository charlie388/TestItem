cmake_minimum_required(VERSION 3.19)
project(TestItem LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets SerialPort)

qt_standard_project_setup()

set(CMAKE_AUTORCC ON)
qt_add_executable(TestItem
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.h mainwindow.cpp mainwindow.ui
    TestItem.h TestItem.cpp TestItem.ui
    resultlistwidget.h resultlistwidget.cpp resultlistwidget.ui
    resultitem.h resultitem.cpp resultitem.ui
    testform/testform.h
    testform/testform01.h testform/testform01.cpp testform/testform01.ui
    testform/testform02.h testform/testform02.cpp testform/testform02.ui
    testform/testform03.h testform/testform03.cpp testform/testform03.ui
    testform/testform04.h testform/testform04.cpp testform/testform04.ui
    resource.qrc
    factory_format.h
    testform/infoform.cpp testform/infoform.h testform/infoform.ui
    config.h config.cpp
    logindialog.cpp logindialog.h logindialog.ui
    serialportdialog.cpp serialportdialog.h serialportdialog.ui
    inputdeviceiddialog.cpp inputdeviceiddialog.h inputdeviceiddialog.ui
)

target_include_directories(${PROJECT_NAME} PRIVATE  ${CMAKE_CURRENT_SOURCE_DIR}
                                                    ${CMAKE_CURRENT_SOURCE_DIR}/testform)

target_link_libraries(TestItem
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::SerialPort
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
