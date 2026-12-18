##======================================================================================================================
##  MEATBALLS - BLAS levels 1, 2, and 3 in C++20, with EVE and OpenMP
##  Copyright : MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
cmake_minimum_required(VERSION 3.18)
project(meatballs-cpm-test LANGUAGES CXX)
enable_testing()

message(STATUS "Testing CPM for branch ${GIT_BRANCH}")

# Setup CPM
include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/CPM.cmake)

# Add dependencies
CPMAddPackage(
  NAME meatballs
  GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git"
  GIT_TAG "${GIT_BRANCH}"
  OPTIONS "MEATBALLS_BUILD_TEST OFF")

# Use meatballs
add_executable(test_meatballs ../main.cpp)
target_link_libraries(test_meatballs PUBLIC meatballs::meatballs)
add_test(NAME test_meatballs COMMAND test_meatballs)
