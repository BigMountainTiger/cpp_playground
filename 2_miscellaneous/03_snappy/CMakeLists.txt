cmake_minimum_required(VERSION 3.10)
project(snappy_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(snappy_example src/main.cpp)

target_sources(snappy_example PRIVATE)