cmake_minimum_required(VERSION 4.3)
project(SakuyaExplorerV2)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GIO REQUIRED IMPORTED_TARGET gio-2.0)

add_executable(SakuyaExplorerV2 main.cpp
        TerryFile.cpp
        TerryFile.h
        MainWindow.cpp
        MainWindow.h
        FileOperations.cpp
        FileOperations.h
        OperationHandler.cpp
        OperationHandler.h
        SearchHandler.cpp
        SearchHandler.h
        SakuyaListView.cpp
        SakuyaListView.h)

target_link_libraries(SakuyaExplorerV2 PRIVATE Qt6::Widgets PkgConfig::GIO)