cmake_minimum_required(VERSION 3.19)
project(lab_3_2 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(lab_3_2
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    numbersmodel.cpp
    numbersmodel.h
)

target_link_libraries(lab_3_2
    PRIVATE
        Qt::Core
        Qt::Widgets
)
