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
//! A level 1 routine takes its vectors as views that model mbs::strided_vector, such as a
//! `std::span` or an mbs::vector_view, whose stride may be negative, or zero to repeat one
//! element. The sizes an entry states are preconditions, which @ref meatballs_assume "MEATBALLS_ASSUME"
//! checks.
//!
//! @code
//! std::vector<double> x = {1, 2, 3}, y = {4, 5, 6};
//! double const d = mbs::dot(std::span(x), std::span(y));
//! @endcode
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_level2 BLAS level 2
//! @brief Routines on a matrix and vectors.
//!
//! A level 2 routine takes a general matrix as a view that models mbs::strided_matrix, and a band
//! or packed matrix as the view mbs::band or mbs::packed builds. A symmetric or triangular routine
//! takes the triangle that mbs::lower or mbs::upper designates, and refuses a plain matrix at
//! compile time.
//!
//! The vectors of a level 2 routine have a nonzero stride. This condition and the sizes an entry
//! states are preconditions, which @ref meatballs_assume "MEATBALLS_ASSUME" checks.
//!
//! @code
//! std::vector<double> a = {2, 1, 0, 4}, x = {2, 5};
//! mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
//! mbs::trsv(mbs::lower(A), std::span(x));
//! @endcode
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_level3 BLAS level 3
//! @brief Routines on matrices.
//!
//! A level 3 routine takes its general matrices as views that model mbs::strided_matrix, and a
//! symmetric or triangular matrix as the triangle that mbs::lower or mbs::upper designates.
//! mbs::transpose gives the transpose of a matrix or of a triangle, and mbs::unit_diagonal marks a
//! triangle whose diagonal is made of ones.
//!
//! mbs::symm, mbs::trmm, and mbs::trsm multiply or solve on the left when the triangle comes before
//! the general matrix in their arguments, and on the right when it comes after it. The sizes an
//! entry states are preconditions, which @ref meatballs_assume "MEATBALLS_ASSUME" checks.
//!
//! @code
//! std::vector<double> a = {1, 2, 3, 4}, b = {1, 0, 0, 1}, c(4);
//! mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
//! mbs::matrix_view const B(b.data(), 2, 2, mbs::layout::col_major);
//! mbs::gemm(1., A, B, 0., mbs::matrix_view(c.data(), 2, 2, mbs::layout::col_major));
//! @endcode
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_cblas CBLAS interface
//! @brief Functions with the argument lists of the CBLAS reference.
//!
//! The functions of `mbs::cblas` take the arguments of the
//! [CBLAS](https://www.netlib.org/blas/) functions of the same name, without the `cblas_` prefix,
//! and call the routines of the C++ layer. With a negative increment `inc`, the element of index
//! `i` of a vector of size `n` is at `x[(n - 1 - i) * |inc|]`, as in CBLAS. The enumerations have
//! the values of their CBLAS counterparts.
//!
//! A function checks with @ref meatballs_assume "MEATBALLS_ASSUME" the arguments that the reference
//! passes to `xerbla`. Outside these checks, the functions behave as the reference BLAS of LAPACK
//! 3.10 and later.
//!
//! @code
//! std::vector<double> a = {1, 2, 3, 4, 5, 6}, x = {1, 1, 1}, y(2);
//! mbs::cblas::dgemv(mbs::cblas::order::row_major, mbs::cblas::transpose::no_trans, 2, 3, 1.,
//!                   a.data(), 3, x.data(), 1, 0., y.data(), 1);
//! @endcode
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_views Views and concepts
//! @brief Views of vectors and matrices, and the concepts the routines check.
//!
//! A view refers to elements stored elsewhere and copies none of them. It has a size and a stride
//! per dimension. The routines accept any type that models mbs::strided_vector or
//! mbs::strided_matrix, which a specialization of mbs::view_traits provides.
//!
//! The constructors of the views and the functions that build them check their extents with
//! @ref meatballs_assume "MEATBALLS_ASSUME".
//!
//! @code
//! std::vector<double> a(6);
//! mbs::matrix_view const A(a.data(), 2, 3, mbs::layout::row_major);
//! auto const At = mbs::transpose(A);
//! @endcode
//======================================================================================================================

//======================================================================================================================
//! @defgroup meatballs_configuration Configuration
//! @brief Checks of the preconditions, and the user settings that replace their defaults.
//!
//! The routines check their preconditions with @ref meatballs_assume "MEATBALLS_ASSUME", which a
//! build with `NDEBUG` removes. A failed check reports the condition and calls `std::abort()`.
//!
//! A file `mbs_config.hpp` on the include path defines mbs::config::overrides, whose function
//! `assertion_failed` replaces the report.
//======================================================================================================================
