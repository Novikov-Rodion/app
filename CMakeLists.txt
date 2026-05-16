cmake_minimum_required(VERSION 3.16)

project(TrayApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(TrayApp
    src/main.cpp
    src/MainWindow.cpp
    src/MainWindow.h
    src/TrayManager.cpp
    src/TrayManager.h
    resources/resources.qrc
)

target_link_libraries(TrayApp PRIVATE Qt6::Widgets)

set_target_properties(TrayApp PROPERTIES
    WIN32_EXECUTABLE TRUE
)