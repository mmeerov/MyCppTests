cmake_minimum_required(VERSION 3.28)

set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++17 -ggdb")

add_executable(test.exe main.cpp)