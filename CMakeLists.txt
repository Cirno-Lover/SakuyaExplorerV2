cmake_minimum_required(VERSION 4.3)
project(SakuyaExplorerV2)

set(CMAKE_CXX_STANDARD 20)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(SakuyaExplorerV2 main.cpp
        TerryFile.cpp
        TerryFile.h
        MainWindow.cpp
        MainWindow.h)

target_link_libraries(SakuyaExplorerV2 PRIVATE Qt6::Widgets)
