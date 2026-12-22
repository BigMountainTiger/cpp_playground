cmake_minimum_required(VERSION 3.10)
project(openmp_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(openmp_example src/main.cpp)
target_sources(openmp_example PRIVATE)

# Need OpenMP for parallel programming
find_package(OpenMP REQUIRED)
target_link_libraries(openmp_example PRIVATE OpenMP::OpenMP_CXX)
