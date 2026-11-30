cmake_minimum_required(VERSION 4.2)
project(tryout)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(tryout
        AdjacencyList.cpp
        AdjacencyList.h
        Asort.cpp
        Benchmark.cpp
        Dsort.cpp
        main.cpp)
