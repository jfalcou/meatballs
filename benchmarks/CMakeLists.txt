##======================================================================================================================
##  SPDX-FileCopyrightText: MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
add_library(meatballs_bench INTERFACE)
target_compile_features(meatballs_bench INTERFACE cxx_std_20)
target_compile_options(meatballs_bench INTERFACE -O3 ${MEATBALLS_WARNINGS})
target_link_libraries(meatballs_bench INTERFACE meatballs::meatballs meatballs_oracle tts::tts)

if(TARGET tts::benchmarks)
  target_link_libraries(meatballs_bench INTERFACE tts::benchmarks)
else()
  find_path(MEATBALLS_NANOBENCH_INCLUDE_DIR nanobench.h)
  if(MEATBALLS_NANOBENCH_INCLUDE_DIR)
    target_include_directories(meatballs_bench SYSTEM INTERFACE ${MEATBALLS_NANOBENCH_INCLUDE_DIR})
  endif()
endif()

if(TARGET tts::benchmarks OR MEATBALLS_NANOBENCH_INCLUDE_DIR)
  copa_glob_unit(
    QUIET
    PATTERN "runtime/*.cpp"
    DESTINATION benchmarks
    INTERFACE meatballs_bench
    TARGET meatballs-bench)
endif()
