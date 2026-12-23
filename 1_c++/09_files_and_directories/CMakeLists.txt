cmake_minimum_required(VERSION 3.10)
project(files_and_directories_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(basic src/main_basic.cpp)
target_sources(basic PRIVATE)