cmake_minimum_required(VERSION 3.16)
project(NotePadDemo VERSION 0.1 LANGUAGES CXX)

set(CXX_STANDARD 17)
set(CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(NotePadDemo
src/NotePadDemo.cpp
src/MainWindow.h
src/MainWindow.cpp
src/dialogs/FileDirDialog.h
src/dialogs/FileDirDialog.cpp
src/dialogs/ErrorDialog.h
src/dialogs/ErrorDialog.cpp
)

target_link_libraries(NotePadDemo PRIVATE Qt6::Widgets)