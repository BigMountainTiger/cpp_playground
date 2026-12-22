cmake_minimum_required(VERSION 3.10)
project(xsimd_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(xsimd_example src/main.cpp)

target_sources(xsimd_example PRIVATE)

# Enable AVX2 SIMD instructions for the target executable
target_compile_options(xsimd_example PRIVATE
    $<$<CXX_COMPILER_ID:MSVC>:/arch:AVX2>
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-mavx2>
)