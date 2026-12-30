cmake_minimum_required(VERSION 3.10)
project(apache_thrift_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(apache_thrift_example src/main.cpp)
target_sources(apache_thrift_example PRIVATE
	src/thrift/user_types.cpp
)
