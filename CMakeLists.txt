cmake_minimum_required(VERSION 3.20)
project(oop_lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Debug | Release | RelWithDebInfo" FORCE)
endif()

option(ENABLE_SANITIZERS OFF)

function(oop_flags target)
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -g)
    if(ENABLE_SANITIZERS)
        target_compile_options(${target} PRIVATE -fsanitize=address,undefined)
        target_link_options(${target} PRIVATE -fsanitize=address,undefined)
    endif()
endfunction()

include(FetchContent)
FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.15.2)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
enable_testing()
include(GoogleTest)

add_library(lab5_lib STATIC
        src/order.cpp
        src/criteria.cpp
        src/selection.cpp
        src/tree.cpp)
target_include_directories(lab5_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
oop_flags(lab5_lib)

add_executable(oop_lab5 src/main.cpp)
target_link_libraries(oop_lab5 PRIVATE lab5_lib)
oop_flags(oop_lab5)

if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/tests/tests.cpp)
    add_executable(oop_lab5_tests tests/tests.cpp)
    target_link_libraries(oop_lab5_tests PRIVATE lab5_lib GTest::gtest_main)
    oop_flags(oop_lab5_tests)
    gtest_discover_tests(oop_lab5_tests)
endif()
