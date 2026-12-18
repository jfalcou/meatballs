##======================================================================================================================
##  MEATBALLS - BLAS levels 1, 2, and 3 in C++20, with EVE and OpenMP
##  Copyright : MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
cmake_minimum_required(VERSION 3.22)
project(meatballs-fetch-test LANGUAGES CXX)
enable_testing()

message(STATUS "Testing FetchContent for branch ${GIT_BRANCH}")

# Enable FetchContent
include(FetchContent)

# Retrieve MEATBALLS from relative git directory
FetchContent_Declare(meatballs GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git" GIT_TAG ${GIT_BRANCH})

# make available
FetchContent_MakeAvailable(meatballs)

add_executable(test_meatballs ../main.cpp)
target_link_libraries(test_meatballs PUBLIC meatballs::meatballs)
add_test(NAME test_meatballs COMMAND test_meatballs)
