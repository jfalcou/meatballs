//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/level2/common.hpp>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_tbsv mbs::tbsv
  //! @ingroup meatballs_level2
  //! @brief Solves a triangular band system of linear equations.
  //================================================================================================
  //! @ingroup meatballs_tbsv
  //!
  //! Solves the triangular band system \f$A x = b\f$ in place. The vector `x` contains \f$b\f$
  //! before the call, and the solution after it.
  //!
  //! The routine does not test the matrix for singularity, and a zero in its diagonal gives
  //! infinite or NaN elements.
  //!
  //! The triangle comes from mbs::lower or mbs::upper applied to a view that mbs::band builds.
  //! mbs::unit_diagonal takes a diagonal of ones, which the routine does not read, and
  //! `mbs::transpose(a)` solves the transposed system.
  //!
  //! With mbs::upper, the triangle covers the `ku` diagonals above the main one, and with
  //! mbs::lower the `kl` diagonals below it.
  //!
  //! The size of `x` is the number of rows of the matrix.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signature}
  //! @code
  //! namespace mbs
  //! {
  //!   template<typename S, uplo P, diagonal D, writable_vector X>
  //!   void tbsv(triangle<S, P, D> const& a, X const& x);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `a`: triangle of the band matrix built by mbs::band.
  //! - `x`: right-hand side, replaced by the solution.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level2/tbsv.cpp snippet
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_vector X>
    requires(detail::is_band_view<S> && detail::storage_of<S, X>)
  void tbsv(triangle<S, P, D> const& a, X const& x)
  {
    detail::triangular_v<true, S, P, D>(a.storage, x);
  }
}
