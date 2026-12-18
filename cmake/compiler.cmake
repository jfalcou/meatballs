##======================================================================================================================
##  MEATBALLS - BLAS levels 1, 2, and 3 in C++20, with EVE and OpenMP
##  Copyright : MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================

##======================================================================================================================
## Compiler options for Tests
##======================================================================================================================
add_library(meatballs_tests INTERFACE)

target_compile_features(meatballs_tests INTERFACE cxx_std_20)

set(MEATBALLS_WARNINGS -Werror -Wall -Wextra -Wunused-variable -Wshadow)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    target_compile_options(meatballs_tests INTERFACE $<$<COMPILE_LANGUAGE:CXX>:/W3 /EHsc>)
  else()
    target_compile_options(meatballs_tests INTERFACE $<$<COMPILE_LANGUAGE:CXX>:${MEATBALLS_WARNINGS} -Wdocumentation>)
  endif()
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  target_compile_options(meatballs_tests INTERFACE $<$<COMPILE_LANGUAGE:CXX>:/W3 /EHsc /Zc:preprocessor>)
else()
  target_compile_options(meatballs_tests INTERFACE $<$<COMPILE_LANGUAGE:CXX>:${MEATBALLS_WARNINGS}>)
endif()

target_include_directories(meatballs_tests INTERFACE ${PROJECT_SOURCE_DIR}/test ${PROJECT_SOURCE_DIR}/include)
