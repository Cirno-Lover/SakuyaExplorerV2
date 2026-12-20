cmake_minimum_required(VERSION 4.3)
project(SakuyaExplorerV2 VERSION 2.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.7 REQUIRED COMPONENTS Widgets Multimedia MultimediaWidgets)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GIO REQUIRED IMPORTED_TARGET gio-2.0)

add_executable(SakuyaExplorerV2 main.cpp
        MainWindow.cpp
        MainWindow.h
        FileOperations.cpp
        FileOperations.h
        OperationHandler.cpp
        OperationHandler.h
        SearchHandler.cpp
        SearchHandler.h
        SakuyaListView.cpp
        SakuyaListView.h
        MainWindow.cpp)

target_link_libraries(SakuyaExplorerV2 PRIVATE Qt6::Widgets Qt6::Multimedia Qt6::MultimediaWidgets PkgConfig::GIO)

install(TARGETS SakuyaExplorerV2 RUNTIME DESTINATION bin)
install(DIRECTORY Media DESTINATION bin)