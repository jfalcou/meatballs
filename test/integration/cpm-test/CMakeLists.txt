##======================================================================================================================
##  MEATBALLS - Algebra simple as 1, 2, 3
##  Copyright : MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
cmake_minimum_required(VERSION 3.18)
project(meatballs-cpm-test LANGUAGES C CXX)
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

add_executable(test_cblas ../cblas.c ${meatballs_SOURCE_DIR}/src/cblas.cpp)
target_link_libraries(test_cblas PUBLIC meatballs::meatballs)
set_target_properties(test_cblas PROPERTIES C_STANDARD 90 C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
add_test(NAME test_cblas COMMAND test_cblas)
