cmake_minimum_required(VERSION 3.10)
project(CliGetStarted LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build Full Static Executables
set(BUILD_SHARED_LIBS OFF)
set(CMAKE_FIND_LIBRARY_SUFFIXES ".a" ".lib")
set(CMAKE_EXE_LINKER_FLAGS "-static")

add_executable(cli_get_started src/main.cpp)
target_sources(cli_get_started PRIVATE)

install(TARGETS cli_get_started RUNTIME DESTINATION bin)
