##======================================================================================================================
##  MEATBALLS - BLAS levels 1, 2, and 3 in C++20, with EVE and OpenMP
##  Copyright : MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================

##======================================================================================================================
## Take the dependencies from the environment, without CPM
##======================================================================================================================
option(MEATBALLS_EXTERNAL_DEPENDENCIES "Take dependencies from the environment instead of fetching them" OFF)

##======================================================================================================================
## Retrieve a package declared below, from the environment or by CPM
##======================================================================================================================
macro(meatballs_get_package name)
  if(MEATBALLS_EXTERNAL_DEPENDENCIES)
    find_package(${name} CONFIG REQUIRED)
  else()
    CPMGetPackage(${name})
  endif()
endmacro()

if(MEATBALLS_EXTERNAL_DEPENDENCIES)
  if(NOT COPACABANA_SOURCE_DIR)
    message(FATAL_ERROR "[${PROJECT_NAME}] - dependencies from the environment need COPACABANA_SOURCE_DIR")
  endif()
  return()
endif()

include(${CMAKE_CURRENT_LIST_DIR}/CPM.cmake)

##======================================================================================================================
## Retrieve dependencies
##======================================================================================================================
CPMAddPackage(NAME COPACABANA GITHUB_REPOSITORY jfalcou/copacabana GIT_TAG 3e327595d3ab57218ac786f7fe53317da0a4f33d)
