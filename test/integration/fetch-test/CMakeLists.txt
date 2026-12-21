##======================================================================================================================
##  MEATBALLS - Algebra simple as 1, 2, 3
##  Copyright : MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
cmake_minimum_required(VERSION 3.22)
project(meatballs-fetch-test LANGUAGES C CXX)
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

add_executable(test_cblas ../cblas.c ${meatballs_SOURCE_DIR}/src/cblas.cpp)
target_link_libraries(test_cblas PUBLIC meatballs::meatballs)
set_target_properties(test_cblas PROPERTIES C_STANDARD 90 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME test_cblas COMMAND test_cblas)
