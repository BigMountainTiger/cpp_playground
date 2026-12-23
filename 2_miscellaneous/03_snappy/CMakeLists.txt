cmake_minimum_required(VERSION 3.10)
project(snappy_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# snappy
add_library(snappy STATIC IMPORTED)

set_target_properties(snappy PROPERTIES
    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/../../EXTERN/snappy/build/lib/libsnappy.a"
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/../../EXTERN/snappy/build/include"
)

add_executable(snappy_example src/main.cpp)
target_link_libraries(snappy_example PRIVATE snappy)
target_sources(snappy_example PRIVATE)