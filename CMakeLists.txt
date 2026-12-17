cmake_minimum_required(VERSION 3.19)
project(StudentManagerXML LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Xml)

qt_standard_project_setup()

qt_add_executable(StudentManagerXML
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    student.h student.cpp
    studentlist.h studentlist.cpp
)

target_link_libraries(StudentManagerXML
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Xml
)

install(TARGETS StudentManagerXML
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET StudentManagerXML
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
