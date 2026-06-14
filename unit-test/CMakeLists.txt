include(FetchContent)

# Download GoogleTest
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(PROJECT_NAME unit_test)

FetchContent_MakeAvailable(googletest)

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
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(${PROJECT_NAME})