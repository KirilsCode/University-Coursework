cmake_minimum_required(VERSION 4.0)
project(project_last)

set(CMAKE_CXX_STANDARD 20)

add_executable(project_last main.cpp
        aircraft_system.h
        menu.cpp
        menu.h
)
