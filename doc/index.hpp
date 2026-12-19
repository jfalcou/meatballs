//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! @mainpage MEATBALLS
//!
//! **MEATBALLS** implements the BLAS routines of levels 1, 2, and 3 in C++20, with
//! [EVE](https://jfalcou.github.io/eve) for the SIMD instructions and OpenMP for the threads, and
//! without assembly. Its name is a typo of metaBLAS.
//!
//! @section start Getting started
//!
//! The header `meatballs/meatballs.hpp` includes the whole library:
//!
//! @code
//! #include <meatballs/meatballs.hpp>
//! @endcode
//!
//! The reference has six parts:
//!
//! - the @ref meatballs_level1 "routines of level 1".
//! - the @ref meatballs_level2 "routines of level 2".
//! - the @ref meatballs_level3 "routines of level 3".
//! - the @ref meatballs_cblas "CBLAS interface".
//! - the @ref meatballs_views "views and concepts".
//! - the @ref meatballs_configuration "configuration", the checks of the preconditions.
//!
//! @section install Installing
//!
//! CPM fetches **MEATBALLS** and EVE at configure time:
//!
//! @code{.cmake}
//! CPMAddPackage(NAME MEATBALLS GIT_REPOSITORY https://github.com/jfalcou/meatballs GIT_TAG main)
//! target_link_libraries(mine PRIVATE meatballs::meatballs)
//! @endcode
//!
//! `MEATBALLS_USE_OPENMP=OFF` runs every routine on one thread, and drops the dependency on OpenMP.
//!
//! @section contributors Contributors
//!
//! Cyril Dubos ([\@cyrildubos](https://github.com/cyrildubos)) wrote the first levels 1 and 2, and
//! Trévis Morvany
//! ([\@tretre91](https://github.com/tretre91)) the first GEMM.
