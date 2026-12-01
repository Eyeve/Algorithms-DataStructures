cmake_minimum_required(VERSION 3.28)
project(algo-struct)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Google Test
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP true
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(
        googletest
)

# Tests
add_executable(${PROJECT_NAME}-test
        tests.cpp
        algorithms/Div.h
        algorithms/SieveOfEratosthenes.h
)

target_include_directories(${PROJECT_NAME}-test
        PRIVATE
        data-structures
        algorithms
)

target_link_libraries(${PROJECT_NAME}-test
        PRIVATE
        GTest::gtest
        GTest::gtest_main
)
