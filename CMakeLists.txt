cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD_REQUIRED 17)

project(quickbase)

add_subdirectory(src)

add_subdirectory(unit-test)

add_subdirectory(benchmark)