cmake_minimum_required(VERSION 3.20)
project(Lab1_OOP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
enable_testing()

add_library(fifteen_puzzle
    fifteen_puzzle/src/FifteenPuzzle.cpp)
target_include_directories(fifteen_puzzle PUBLIC fifteen_puzzle/include)

add_executable(fifteen_game fifteen_puzzle/src/main.cpp)
target_link_libraries(fifteen_game PRIVATE fifteen_puzzle)

add_executable(test_fifteen fifteen_puzzle/tests/test_fifteen.cpp)
target_link_libraries(test_fifteen PRIVATE fifteen_puzzle GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(test_fifteen)

add_library(post_machine
    post_machine/src/Tape.cpp
    post_machine/src/Rule.cpp
    post_machine/src/PostMachine.cpp)
target_include_directories(post_machine PUBLIC post_machine/include)

add_executable(post_machine_cli post_machine/src/main.cpp)
target_link_libraries(post_machine_cli PRIVATE post_machine)

add_executable(test_post post_machine/tests/test_post.cpp)
target_link_libraries(test_post PRIVATE post_machine GTest::gtest_main)
gtest_discover_tests(test_post)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    foreach(target fifteen_puzzle post_machine test_fifteen test_post)
        target_compile_options(${target} PRIVATE --coverage -O0 -g)
    endforeach()

    foreach(target fifteen_game post_machine_cli test_fifteen test_post)
        target_link_options(${target} PRIVATE --coverage)
    endforeach()
endif()