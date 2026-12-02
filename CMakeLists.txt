cmake_minimum_required(VERSION 3.20)
project(Lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

add_executable(lab5
    src/main.cpp
    src/employee.cpp
    src/employee.hpp
    src/selection.cpp
    src/selection.hpp
    src/tree.cpp
    src/tree.hpp
    src/criterion.hpp
)

target_include_directories(lab5 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_compile_options(lab5 PRIVATE
    -Wall -Wextra -Wpedantic
    -fsanitize=address
    -fno-omit-frame-pointer
)

target_link_options(lab5 PRIVATE -fsanitize=address)

# Google Test
include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(lab5_tests
    tests/test_lab5.cpp
    src/employee.cpp
    src/selection.cpp
    src/tree.cpp
)

target_include_directories(lab5_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_compile_options(lab5_tests PRIVATE
    -Wall -Wextra -Wpedantic
    -fsanitize=address
    -fno-omit-frame-pointer
)

target_link_options(lab5_tests PRIVATE -fsanitize=address)

target_link_libraries(lab5_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab5_tests)