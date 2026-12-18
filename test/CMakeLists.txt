##======================================================================================================================
##  MEATBALLS - Algebra simple as 1, 2, 3
##  Copyright : MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
copa_setup_test_targets()
add_custom_target(meatballs-bench COMMENT "[meatballs] - Building the benchmarks")

copa_glob_unit(QUIET PATTERN "unit/*.cpp" INTERFACE meatballs_tests)
copa_glob_unit(QUIET PATTERN "doc/*/*.cpp" INTERFACE meatballs_tests)

add_library(meatballs_tests_config INTERFACE)
target_link_libraries(meatballs_tests_config INTERFACE meatballs_tests)
target_include_directories(meatballs_tests_config INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/config/unit)
copa_glob_unit(QUIET PATTERN "config/unit/*.cpp" INTERFACE meatballs_tests_config)

add_library(meatballs_docs_config INTERFACE)
target_link_libraries(meatballs_docs_config INTERFACE meatballs_tests)
target_include_directories(meatballs_docs_config INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/config/doc)
copa_glob_unit(QUIET PATTERN "config/doc/*.cpp" INTERFACE meatballs_docs_config)

copa_glob_unit(
  QUIET
  PATTERN "benchmarks/*.cpp"
  DESTINATION benchmarks
  INTERFACE meatballs_bench
  TARGET meatballs-bench)
