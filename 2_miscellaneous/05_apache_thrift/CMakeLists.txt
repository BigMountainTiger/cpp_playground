cmake_minimum_required(VERSION 3.10)
project(apache_thrift_example LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# basic_1_basic_example
add_executable(basic_1_basic_example src/basic_example/1_main_basic.cpp)
target_sources(basic_1_basic_example PRIVATE
	src/thrift/basic_example/basic_example_types.cpp
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(THRIFT REQUIRED IMPORTED_TARGET thrift)

target_link_libraries(basic_1_basic_example PRIVATE PkgConfig::THRIFT)

# parquet_example --------------
add_library(parquet_types STATIC
    src/thrift/parquet/parquet_types.cpp
)

# 1_read_example
add_executable(parquet_1_read_example src/parquet_example/1_read_example.cpp)
target_link_libraries(parquet_1_read_example PRIVATE
	PkgConfig::THRIFT
	parquet_types
)

# 2_write_empty_parquet
add_executable(parquet_2_write_empty_parquet src/parquet_example/2_write_empty_parquet.cpp)
target_link_libraries(parquet_2_write_empty_parquet PRIVATE
	PkgConfig::THRIFT
	parquet_types
)

# 3_write_data_parquet
add_executable(parquet_3_write_data_parquet src/parquet_example/3_write_data_parquet.cpp)
target_link_libraries(parquet_3_write_data_parquet PRIVATE
	PkgConfig::THRIFT
	parquet_types
)