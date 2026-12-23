##======================================================================================================================
##  MEATBALLS - Algebra simple as 1, 2, 3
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

target_link_libraries(meatballs_tests INTERFACE meatballs_lib tts::tts)

if(APPLE)
  set(BLA_VENDOR Apple)
else()
  set(BLA_VENDOR OpenBLAS)
endif()

find_package(BLAS REQUIRED)
find_path(MEATBALLS_CBLAS_INCLUDE_DIR cblas.h PATH_SUFFIXES openblas openblas-pthread)

add_library(meatballs_oracle INTERFACE)
target_link_libraries(meatballs_oracle INTERFACE BLAS::BLAS)

if(APPLE)
  target_compile_definitions(meatballs_oracle INTERFACE ACCELERATE_NEW_LAPACK)
endif()

if(MEATBALLS_CBLAS_INCLUDE_DIR)
  target_include_directories(meatballs_oracle SYSTEM INTERFACE ${MEATBALLS_CBLAS_INCLUDE_DIR})
endif()

target_link_libraries(meatballs_tests INTERFACE meatballs_oracle)

add_library(meatballs_bench INTERFACE)

target_compile_features(meatballs_bench INTERFACE cxx_std_20)
target_compile_options(meatballs_bench INTERFACE -O3 ${MEATBALLS_WARNINGS})
target_include_directories(meatballs_bench INTERFACE ${PROJECT_SOURCE_DIR}/test ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(meatballs_bench INTERFACE meatballs_lib meatballs_oracle tts::tts)
