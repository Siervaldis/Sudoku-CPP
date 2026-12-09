cmake_minimum_required(VERSION 3.21)

project(Sudoku_CPP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt GUI pieslēgšana.
# Avots: https://doc.qt.io/qt-6/cmake-get-started.html

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(Sudoku main.cpp sudoku.cpp)

target_link_libraries(Sudoku PRIVATE Qt6::Widgets)