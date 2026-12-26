cmake_minimum_required(VERSION 3.10)
project(files_and_directories_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(the_file_system STATIC
    src/shared/the_file_system.cpp
)

# 1-basic-example
add_executable(basic_1_basic_example src/basic_example/1_main_basic.cpp)
target_link_libraries(basic_1_basic_example PRIVATE
    the_file_system
)
target_sources(basic_1_basic_example PRIVATE)

# seek example ---------------------
# 1_string_seek_example
add_executable(seek_1_string_seek_example src/seek_example/1_string_seek.cpp)
target_link_libraries(seek_1_string_seek_example PRIVATE
    the_file_system
)
target_sources(seek_1_string_seek_example PRIVATE)

# 2_binary_seek_example
add_executable(seek_2_binary_seek_example src/seek_example/2_binary_seek.cpp)
target_link_libraries(seek_2_binary_seek_example PRIVATE
    the_file_system
)
target_sources(seek_2_binary_seek_example PRIVATE)

# 3_gapped_seek_example
add_executable(seek_3_gapped_seek_example src/seek_example/3_gapped_seek.cpp)
target_link_libraries(seek_3_gapped_seek_example PRIVATE
    the_file_system
)
target_sources(seek_3_gapped_seek_example PRIVATE)