cmake_minimum_required(VERSION 2.6)

SET(CMAKE_CXX_FLAGS "-std=c++11")

project(test)

#set_target_properties(test.exe)
add_executable(test.exe main.cpp)