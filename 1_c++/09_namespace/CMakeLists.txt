cmake_minimum_required(VERSION 3.10)
project(namespace_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(namespace_example src/main.cpp)

target_sources(namespace_example PRIVATE
    src/anonymous_namespace.cpp
)