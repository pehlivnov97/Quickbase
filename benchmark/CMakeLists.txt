include(FetchContent)

FetchContent_Declare(
    benchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG v1.9.0
)

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)

set(PROJECT_NAME benchmark_test)

set(CMAKE_BUILD_TYPE Release)

FetchContent_MakeAvailable(benchmark)

add_executable(${PROJECT_NAME}
                main.cpp
                ${CMAKE_SOURCE_DIR}/src/QBRecordManager.cpp
                )

target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${CMAKE_SOURCE_DIR}/inc
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    benchmark::benchmark
)