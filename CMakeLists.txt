cmake_minimum_required(VERSION 3.16)

project(kepl_qd_test_2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Core library (shared by gen_test_cases + tests; main lives only in executable)
add_library(core
    src/io.cpp
    src/solver.cpp
)

target_include_directories(core PUBLIC include)

# Main executable
add_executable(main src/main.cpp)
target_link_libraries(main PRIVATE core)

add_executable(gen_test_cases src/gen_test_cases.cpp)
target_link_libraries(gen_test_cases PRIVATE core)


# Optimization
if (CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(core PRIVATE -O3 -march=native)
else()
    target_compile_options(core PRIVATE -O0 -g)
endif()

# Google Test
# CMP0135 (CMake 3.24+): use extraction time for fetched archives so builds
# stay correct if the download URL/content changes
if(POLICY CMP0135)
  cmake_policy(SET CMP0135 NEW)
endif()

include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

# Prevent overriding parent compiler settings (important on Windows)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)


# Testing
enable_testing()

# Automatically pick up test_*.cpp
file(GLOB TEST_SOURCES tests/test_*.cpp)

foreach(test_src ${TEST_SOURCES})
    get_filename_component(test_name ${test_src} NAME_WE)

    add_executable(${test_name} ${test_src})
    target_link_libraries(${test_name}
        PRIVATE core
        GTest::gtest_main
    )

    add_test(NAME ${test_name}
        COMMAND ${test_name}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR})
endforeach()
