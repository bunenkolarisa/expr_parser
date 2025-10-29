cmake_minimum_required(VERSION 3.20)
project(expr_parser)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

file(GLOB SOURCES src/*.cpp main.cpp)

add_executable(expr_parser ${SOURCES})
