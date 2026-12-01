cmake_minimum_required(VERSION 3.19)
project(lw3_1 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(lw3_1
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    paintbox.cpp
    paintbox.h
    circle.cpp
    circle.h
    storage.h
)

target_link_libraries(lw3_1
    PRIVATE
        Qt::Core
        Qt::Widgets
)
