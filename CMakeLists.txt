cmake_minimum_required(VERSION 3.20...3.30)
project(TaskManager LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/utf-8)
endif()

add_library(tasks Task.cpp TaskManager.cpp)
add_executable(coursework main.cpp)
target_link_libraries(coursework PRIVATE tasks)

option(BUILD_TESTING "Build Google Test tests" OFF)
if(BUILD_TESTING)
    enable_testing()
    include(FetchContent)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest
        URL https://github.com/google/googletest/archive/a8380b01a25ebdb130097b607b3afed2a58d04ba.zip
    )
    FetchContent_MakeAvailable(googletest)
    add_executable(task_tests test.cpp)
    target_link_libraries(task_tests PRIVATE tasks GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(task_tests)
endif()
