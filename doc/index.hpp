//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! @mainpage Introduction
//!
//! **MEATBALLS** is a header-only C++20 implementation of the three BLAS levels, for vectors and
//! matrices of `float` and `double`. The BLAS (Basic Linear Algebra Subprograms) are a standard
//! set of routines for vector and matrix operations.
//!
//! # Features
//!
//! - **BLAS levels 1, 2, and 3**: each routine is named after its BLAS counterpart without the
//!   type prefix, so mbs::axpy is both `saxpy` and `daxpy`.
//! - **Views**: the arguments are [views](@ref meatballs_views) of storage owned by the caller,
//!   with any stride and storage order.
//! - **SIMD and threads**: the kernels are vectorized with [EVE](https://jfalcou.github.io/eve)
//!   and run on OpenMP threads, without assembly. EVE provides portable SIMD wrappers.
//! - **CBLAS interface**: a source file defines the [CBLAS functions](@ref meatballs_cblas) and the
//!   Fortran BLAS symbols for `float` and `double` under their reference names, and a project
//!   compiles it with its own flags.
//!
//! # Example
//!
//! The header `meatballs/meatballs.hpp` includes the whole library.
//!
//! One routine of each level, on vectors and matrices stored in `std::vector`:
//!
//! @godbolt{doc/overview/levels.cpp}
//!
//! # Installation
//!
//! The target to link is `meatballs::meatballs`, which also links EVE and OpenMP.
//!
//! With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake) included in the project:
//!
//! ```cmake
//! CPMAddPackage ( NAME meatballs
//!                 GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git"
//!                 GIT_TAG main
//!               )
//!
//! target_link_libraries(my_app PUBLIC meatballs::meatballs)
//! ```
//!
//! A project can also fetch **MEATBALLS** with [FetchContent](@ref setup-fetchcontent) or install
//! it from a [git clone](@ref setup-git-clone).
//!
//! # Supported Compilers
//!
//! - C++20.
//! - g++ 15 and 16, clang++ 22, and Apple clang on macOS, as tested in CI.
//! - [EVE](https://jfalcou.github.io/eve), and OpenMP as an option.
//!
//! # Documentation
//!
//! The documentation consists of:
//!
//! - the [installation](@ref setup) and the [mathematical background](@ref math_background).
//! - the reference for the @ref meatballs_level1 "level 1", @ref meatballs_level2 "level 2", and
//!   @ref meatballs_level3 "level 3" routines.
//! - the reference for the @ref meatballs_cblas "CBLAS interface", the
//!   @ref meatballs_views "views", and the @ref meatballs_configuration "configuration".
//!
//! # Building and Testing
//!
//! Each routine is tested against OpenBLAS, or Accelerate on macOS, through CBLAS:
//!
//! ```bash
//! cmake -S . -B build -G Ninja
//! cmake --build build --target meatballs-test
//! ctest --test-dir build
//! ```
//!
//! Three options configure the development build:
//!
//! - `MEATBALLS_BUILD_DOCUMENTATION=ON` adds the `meatballs-doxygen` target.
//! - `MEATBALLS_ENABLE_SANITIZERS=ON` builds the tests under ASan and UBSan.
//! - `MEATBALLS_ENABLE_COVERAGE=ON` adds the `meatballs-coverage-report` target.
//!
//! # Contributing
//!
//! Issues and pull requests go to [jfalcou/meatballs](https://github.com/jfalcou/meatballs/issues).
//! The contributors are listed in
//! [CONTRIBUTORS](https://github.com/jfalcou/meatballs/blob/main/CONTRIBUTORS).
//!
//! # License
//!
//! **MEATBALLS** is distributed under the @ref licence "Boost Software License 1.0".
