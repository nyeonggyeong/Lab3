cmake_minimum_required(VERSION 3.5)

project(QtCalculator)

set(CMAKE_AUTOMOC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets)

add_executable(calculator
    main.cpp
    calculator.cpp
    calculator.h
)

target_link_libraries(calculator Qt5::Widgets)

