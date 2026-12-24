cmake_minimum_required(VERSION 3.10)
project(CliGetStarted LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Build Full Static Executables
set(BUILD_SHARED_LIBS OFF)
set(CMAKE_FIND_LIBRARY_SUFFIXES ".a" ".lib")
set(CMAKE_EXE_LINKER_FLAGS "-static")

# CLI11
add_library(CLI11 STATIC IMPORTED)

set_target_properties(CLI11 PROPERTIES
    IMPORTED_LOCATION "${CMAKE_CURRENT_SOURCE_DIR}/../../EXTERN/CLI11/build/lib/libCLI11.a"
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_SOURCE_DIR}/../../EXTERN/CLI11/build/include"
)

add_executable(cli_get_started src/main.cpp)
target_link_libraries(cli_get_started PRIVATE CLI11)
target_sources(cli_get_started PRIVATE)

install(TARGETS cli_get_started
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
)
