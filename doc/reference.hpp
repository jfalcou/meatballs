//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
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
//! @godbolt{doc/reference/level1.cpp}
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
//! @godbolt{doc/reference/level2.cpp}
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
//! @godbolt{doc/reference/level3.cpp}
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_cblas CBLAS interface
//! @brief Functions with the argument lists of the reference CBLAS.
//!
//! Each `mbs::cblas` function has the name of a [CBLAS](https://www.netlib.org/blas/) function
//! without its `cblas_` prefix. It takes the same arguments and calls the corresponding C++ routine.
//! A negative increment `inc` is interpreted as in CBLAS: element `i` of a vector of size `n` is then
//! at `x[(n - 1 - i) * |inc|]`, while an mbs::vector_view with a negative stride has its element 0
//! at `data()`. The enumerators have the same values as in CBLAS.
//!
//! @ref meatballs_assume "MEATBALLS_ASSUME" checks the arguments for which the reference calls
//! `xerbla`. Apart from these checks, a function returns what the reference BLAS of LAPACK 3.10 and
//! later returns, up to the rounding of the sums.
//!
//! @godbolt{doc/reference/cblas.cpp}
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
//! @godbolt{doc/reference/views.cpp}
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
