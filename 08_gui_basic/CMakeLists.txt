cmake_minimum_required(VERSION 3.5)

project(QtBasic)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(hello_qt main.cpp)

target_link_libraries(hello_qt Qt6::Widgets)

