##======================================================================================================================
##  SPDX-FileCopyrightText: MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
cmake_minimum_required(VERSION 3.24)
project(meatballs LANGUAGES CXX)

##======================================================================================================================
include(${PROJECT_SOURCE_DIR}/cmake/dependencies.cmake)

##======================================================================================================================
## Project setup via copacabana
##======================================================================================================================
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${PROJECT_SOURCE_DIR}/cmake ${COPACABANA_SOURCE_DIR}/copacabana/cmake)
include(${COPACABANA_SOURCE_DIR}/copacabana/cmake/copacabana.cmake)
copa_project_version(
  MAJOR 0
  MINOR 1
  PATCH 0
  REPOSITORY https://github.com/jfalcou/meatballs)

##======================================================================================================================
## Options, each recorded for the summary below
##======================================================================================================================
copa_add_option(MEATBALLS_BUILD_TEST "Build tests for MEATBALLS" ${PROJECT_IS_TOP_LEVEL} LABEL "Unit tests")
copa_add_option(MEATBALLS_BUILD_DOCUMENTATION "Build Doxygen for MEATBALLS" OFF LABEL "Doxygen")
copa_add_option(MEATBALLS_ENABLE_SANITIZERS "Build tests with AddressSanitizer + UndefinedBehaviorSanitizer" OFF
                LABEL "Sanitizers")
copa_add_option(MEATBALLS_ENABLE_COVERAGE "Build tests with code coverage instrumentation" OFF LABEL "Coverage")
copa_add_option(MEATBALLS_COMPILE_COST "Measure what every test unit costs to compile" OFF LABEL "Compile cost")
copa_add_option(MEATBALLS_BUILD_BENCHMARKS "Build the benchmarks of MEATBALLS" OFF LABEL "Benchmarks")
copa_add_option(MEATBALLS_USE_OPENMP "Run the routines on the threads of OpenMP" ON LABEL "OpenMP")
copa_add_option(MEATBALLS_EXTERNAL_DEPENDENCIES "Take dependencies from the environment instead of fetching them" OFF
                LABEL "External dependencies")

if(MEATBALLS_BUILD_TEST OR MEATBALLS_BUILD_BENCHMARKS)
  include(${PROJECT_SOURCE_DIR}/cmake/compiler.cmake)
  meatballs_get_package(TTS)
endif()

copa_show_options()

if(NOT MEATBALLS_QUIET)
  set(QUIET_OPTION "")
else()
  set(QUIET_OPTION "QUIET")
endif()

##======================================================================================================================
## Pre-commit hooks setup targets
##======================================================================================================================
copa_setup_precommit_hooks(${QUIET_OPTION})

##======================================================================================================================
## Install Process setup
##======================================================================================================================
copa_setup_install(
  LIBRARY meatballs
  FEATURES cxx_std_20
  CONFIG ${PROJECT_SOURCE_DIR}/cmake/meatballs-config.cmake.in
  DOC ${PROJECT_SOURCE_DIR}/LICENSE.md
  INCLUDE ${PROJECT_SOURCE_DIR}/include/meatballs)

install(FILES ${PROJECT_SOURCE_DIR}/src/cblas.cpp DESTINATION ${CMAKE_INSTALL_DATADIR}/meatballs)
target_link_libraries(meatballs_lib INTERFACE eve::eve)

if(MEATBALLS_USE_OPENMP)
  find_package(OpenMP REQUIRED COMPONENTS CXX)
  target_link_libraries(meatballs_lib INTERFACE OpenMP::OpenMP_CXX)
endif()

##======================================================================================================================
## Setup doxygen
##======================================================================================================================
if(MEATBALLS_BUILD_DOCUMENTATION)
  copa_setup_doxygen(
    ${QUIET_OPTION}
    TARGET meatballs-doxygen
    DESTINATION "${PROJECT_BINARY_DIR}/doc"
    GODBOLT_LIBRARIES meatballs eve
    GODBOLT_COMPILER clang2010
    GODBOLT_OPTIONS "-O3 -std=c++20 -DNDEBUG"
    COLOR_HUE 10
    COLOR_SATURATION 62
    COLOR_LIGHTNESS 42
    HIDDEN_NAMESPACES detail)
endif()

##======================================================================================================================
## Tests setup
##======================================================================================================================
if(MEATBALLS_BUILD_TEST)
  if(MEATBALLS_ENABLE_SANITIZERS)
    copa_setup_sanitizers(meatballs_tests ENABLE_ASAN ENABLE_UBSAN)
  endif()

  include(CTest)
  enable_testing()
  add_subdirectory(test)

  if(MEATBALLS_ENABLE_COVERAGE)
    copa_setup_coverage(meatballs_tests)
  endif()

  if(MEATBALLS_COMPILE_COST)
    copa_setup_compile_cost(meatballs_tests)
  endif()
endif()

if(MEATBALLS_BUILD_BENCHMARKS)
  add_subdirectory(benchmarks)
endif()
