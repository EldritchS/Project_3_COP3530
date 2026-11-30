cmake_minimum_required(VERSION 3.10)
project(RouteBench)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(RouteBench
        AdjacencyList.cpp
        AdjacencyList.h
        Asort.cpp
        Benchmark.cpp
        Dsort.cpp
        main.cpp)
