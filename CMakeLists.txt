cmake_minimum_required(VERSION 3.21)

project(zeno VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

add_subdirectory(src/core)
add_subdirectory(src/ui)
add_subdirectory(src/main)
add_subdirectory(src/tests)
