//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_level1 BLAS level 1
//! @brief Routines on vectors.
//!
//! A level 1 routine takes its vectors as an mbs::vector_view or a `std::span`, or as any other
//! type that models mbs::strided_vector.
//!
//! The stride of an mbs::vector_view may be negative, and a stride of zero repeats one element.
//!
//! The sizes given in each entry are preconditions, checked by
//! @ref meatballs_assume "MEATBALLS_ASSUME".
//!
//! @godbolt{doc/reference/level1.cpp,snippet}
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_level2 BLAS level 2
//! @brief Routines on a matrix and vectors.
//!
//! A level 2 routine takes a matrix and up to two vectors. The argument type depends on how the
//! matrix is stored.
//!
//! - A general matrix is passed as an mbs::matrix_view, or as any type modeling
//!   mbs::strided_matrix.
//! - A band matrix is passed as a view built by mbs::band.
//! - A packed matrix is passed as a view built by mbs::packed.
//! - A symmetric or triangular matrix is passed as the triangle selected by mbs::lower or
//!   mbs::upper. A call with a plain matrix does not compile.
//!
//! The vectors are level 1 vectors with a nonzero stride.
//!
//! The nonzero stride and the sizes given in each entry are preconditions, checked by
//! @ref meatballs_assume "MEATBALLS_ASSUME".
//!
//! @godbolt{doc/reference/level2.cpp,snippet}
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_level3 BLAS level 3
//! @brief Routines on matrices.
//!
//! A level 3 routine takes its general matrices as an mbs::matrix_view, or as any other type that
//! models mbs::strided_matrix.
//!
//! A symmetric or triangular matrix is passed as the triangle that mbs::lower or mbs::upper
//! selects.
//!
//! mbs::transpose gives the transpose of a matrix or of a triangle, and mbs::unit_diagonal marks a
//! triangle with a unit diagonal.
//!
//! In mbs::symm, mbs::trmm, and mbs::trsm, the position of the triangle in the argument list gives
//! its side. A triangle passed before the general matrix is on the left, and one passed after it is
//! on the right.
//!
//! The sizes given in each entry are preconditions, checked by
//! @ref meatballs_assume "MEATBALLS_ASSUME".
//!
//! @godbolt{doc/reference/level3.cpp,snippet}
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_cblas CBLAS interface
//! @brief C functions with the names and the argument lists of the reference CBLAS.
//!
//! The header `<meatballs/cblas.h>` declares the [CBLAS](https://www.netlib.org/blas/) functions
//! for `float` and `double`, and the source file `src/cblas.cpp` implements them with the C++
//! routines. A C program written for another CBLAS uses them by replacing `#include <cblas.h>` with
//! `#include <meatballs/cblas.h>`.
//!
//! ## Building
//!
//! A project compiles `src/cblas.cpp` once, with its own compiler flags, and links the object file
//! into its program or into one of its libraries. The flags select the instruction set, for example
//! AVX2 with `-mavx2`.
//!
//! The installation copies the file to `share/meatballs/cblas.cpp`
//! ([Installation](@ref setup-cblas)).
//!
//! The header compiles in C89 or a later C standard, and in C++. It includes the C99 header
//! `<stdint.h>`, which GCC and Clang also provide under `-std=c89`.
//!
//! ## Arguments
//!
//! Each function takes the arguments of its CBLAS counterpart, and the enumerators have the CBLAS
//! values.
//!
//! The sizes, the leading dimensions, and the increments have the type `CBLAS_INT`. It is
//! `int32_t`, or `int64_t` when `WeirdNEC` is defined, unless the project defines `CBLAS_INT`
//! before including the header. The reference CBLAS follows the same rule.
//!
//! A project that defines `CBLAS_INT` or `WeirdNEC`, for example with `-DCBLAS_INT=int64_t`,
//! compiles `src/cblas.cpp` with the same definition. A program built from two different
//! definitions links without an error, and the functions then read each integer argument as the
//! wrong type.
//!
//! The storage order has the type `CBLAS_ORDER`, and `CBLAS_LAYOUT` names the same type, so code
//! written for OpenBLAS or for the reference CBLAS compiles unchanged.
//!
//! A negative increment `inc` is interpreted as in CBLAS: element `i` of a vector of size `n` is at
//! `x[(n - 1 - i) * |inc|]`, while an mbs::vector_view with a negative stride has its element 0 at
//! `data()`.
//!
//! ## Fortran symbols
//!
//! `src/cblas.cpp` also defines the Fortran BLAS symbols for `float` and `double`, such as
//! `dgemm_`. LAPACK, or any program written for a Fortran BLAS, links against them for the real
//! routines. The complex symbols, such as `zgemm_`, still come from the BLAS that LAPACK is linked
//! against. The header declares none of the Fortran symbols.
//!
//! The symbols follow the gfortran calling convention:
//!
//! - every argument is passed by address, an integer as a `CBLAS_INT`.
//! - each character argument adds a hidden length of type `size_t` after the other arguments.
//! - `sdot_`, `snrm2_`, and `sasum_` return `float`.
//!
//! Each symbol calls its `cblas_` function, with the order `CblasColMajor` for a level 2 or level 3
//! function.
//!
//! Only the first letter of a character argument is read, in uppercase or lowercase. An invalid
//! letter fails the check described in [Argument checks](@ref meatballs_cblas_checks).
//!
//! `isamax_` and `idamax_` return a 1-based index, and 0 when `n` is less than 1 or `incx` is not
//! positive, as in the Fortran reference.
//!
//! `src/cblas.cpp` does not define `xerbla_` or `lsame_`, which LAPACK defines.
//!
//! ## Coverage
//!
//! The interface leaves out three parts of the reference CBLAS:
//!
//! - `cblas_sdsdot` and the Fortran symbol `sdsdot_`.
//! - `cblas_xerbla`.
//! - the complex functions.
//!
//! ## Argument checks {#meatballs_cblas_checks}
//!
//! The functions and the Fortran symbols call no error handler. A `cblas_xerbla` or an `xerbla_`
//! that the program defines is never called.
//!
//! In the reference CBLAS, a function given an invalid argument calls `cblas_xerbla`, which prints
//! the routine name and the argument position to standard error, then calls `exit(-1)`.
//! In **MEATBALLS**, @ref meatballs_assume "MEATBALLS_ASSUME" checks the same arguments. It also
//! checks that an enumeration value matches an enumerator, and that each character argument of a
//! Fortran symbol is one of its valid letters. How a failed check is handled depends on how
//! `src/cblas.cpp` is compiled:
//!
//! - by default, the check prints the condition and calls `std::abort`.
//! - with an [mbs_config.hpp](@ref meatballs_configuration) on the include path, the
//!   `assertion_failed` handler defined in that file replaces the printed report.
//! - under `NDEBUG`, which a CMake Release build defines, the checks are removed, and the result of
//!   a call with an argument that fails a check is undefined.
//!
//! ## Example
//!
//! A C program built with `src/cblas.cpp`, which prints `y = 6 15`:
//!
//! @snippet doc/reference/cblas.c snippet
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_views Views and concepts
//! @brief Vector and matrix views, and the concepts that routine arguments model.
//!
//! A view refers to elements stored elsewhere, without a copy. It has a size and a stride per
//! dimension.
//!
//! A routine accepts any type that models mbs::strided_vector or mbs::strided_matrix. A type models
//! these concepts when mbs::view_traits is specialized for it, as it is for mbs::vector_view,
//! `std::span`, and mbs::matrix_view.
//!
//! Functions build the views that the routines take:
//!
//! - the view of a matrix stored in a BLAS format.
//! - the triangle that a symmetric or triangular routine reads.
//! - the transpose of a view, without a copy of its elements.
//!
//! A view's extents are checked by @ref meatballs_assume "MEATBALLS_ASSUME" when the view is
//! built.
//!
//! A column of a row-major matrix is an mbs::vector_view whose stride is the number of columns.
//!
//! @godbolt{doc/reference/views.cpp,snippet}
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_configuration Configuration
//! @brief Precondition checks, and the user settings that override the library defaults.
//!
//! The routines check their preconditions with @ref meatballs_assume "MEATBALLS_ASSUME", which
//! `NDEBUG` disables. On a failed check, the macro reports the condition and calls `std::abort()`.
//!
//! A file `mbs_config.hpp` on the include path can define mbs::config::overrides,
//! whose static member function `assertion_failed` replaces the report.
//======================================================================================================================
