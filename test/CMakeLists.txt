##======================================================================================================================
##  MEATBALLS - BLAS levels 1, 2, and 3 in C++20, with EVE and OpenMP
##  Copyright : MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
copa_setup_test_targets()

copa_glob_unit(QUIET PATTERN "unit/*.cpp" INTERFACE meatballs_tests)
