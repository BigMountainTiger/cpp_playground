cmake_minimum_required(VERSION 3.10)
project(files_and_directories_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(files_and_directories_example src/main.cpp)

target_sources(files_and_directories_example PRIVATE)