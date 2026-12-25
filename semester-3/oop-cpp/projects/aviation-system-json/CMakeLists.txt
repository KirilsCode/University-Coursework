cmake_minimum_required(VERSION 4.0)
project(project)

set(CMAKE_CXX_STANDARD 20)

add_executable(project main.cpp
        Aircraft.cpp
        Aircraft.h
        Instructors.cpp
        Instructors.h
        FlyList.cpp
        FlyList.h
        BaseEntity.cpp
        BaseEntity.h
        Helicopter.cpp
        Helicopter.h
        Drone.cpp
        Drone.h
        json.hpp
        json_utils.cpp
        json_utils.h)
