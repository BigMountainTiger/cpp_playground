cmake_minimum_required(VERSION 3.10)
project(files_and_directories_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(the_file_system STATIC
    src/shared/the_file_system.cpp
)

# 1-basic-example
add_executable(1-basic-example src/1_main_basic.cpp)
target_link_libraries(1-basic-example PRIVATE
    the_file_system
)
target_sources(1-basic-example PRIVATE)

# 2-seek-example
add_executable(2-seek-example src/2_main_seek.cpp)
target_link_libraries(2-seek-example PRIVATE
    the_file_system
)
target_sources(2-seek-example PRIVATE)