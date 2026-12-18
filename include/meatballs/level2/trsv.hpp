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
  //! @defgroup meatballs_trsv mbs::trsv
  //! @ingroup meatballs_level2
  //! @brief Solves a triangular system of linear equations.
  //================================================================================================
  //! @ingroup meatballs_trsv
  //!
  //! Solves the triangular system \f$A x = b\f$ in place. The vector `x` contains \f$b\f$ before
  //! the call, and the solution after it.
  //!
  //! The routine does not test the matrix for singularity, and a zero in its diagonal gives
  //! infinite or NaN elements.
  //!
  //! The triangle comes from mbs::lower or mbs::upper. mbs::unit_diagonal takes a diagonal of ones,
  //! which the routine does not read, and `mbs::transpose(a)` solves the transposed system.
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
  //!   void trsv(triangle<S, P, D> const& a, X const& x);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `a`: triangle of the matrix.
  //! - `x`: right-hand side, replaced by the solution.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level2/trsv.cpp snippet
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_vector X>
    requires(detail::is_matrix_view<S> && detail::storage_of<S, X>)
  void trsv(triangle<S, P, D> const& a, X const& x)
  {
    detail::triangular_v<true, S, P, D>(a.storage, x);
  }
}
