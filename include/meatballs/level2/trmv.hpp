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
  //! @defgroup meatballs_trmv mbs::trmv
  //! @ingroup meatballs_level2
  //! @brief Multiplies a vector by a triangular matrix.
  //================================================================================================
  //! @ingroup meatballs_trmv
  //!
  //! Computes \f$x \leftarrow A x\f$ in place, where \f$A\f$ is the triangular matrix `a`. The
  //! vector `x` contains the operand before the call, and the product after it.
  //!
  //! The triangle comes from mbs::lower or mbs::upper. mbs::unit_diagonal takes a diagonal of ones,
  //! which the routine does not read, and `mbs::transpose(a)` multiplies by the transposed matrix.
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
  //!   void trmv(triangle<S, P, D> const& a, X const& x);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `a`: triangle of the matrix.
  //! - `x`: vector to multiply, replaced by the product.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level2/trmv.cpp snippet
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_vector X>
    requires(detail::is_matrix_view<S> && detail::storage_of<S, X>)
  void trmv(triangle<S, P, D> const& a, X const& x)
  {
    detail::triangular_v<false, S, P, D>(a.storage, x);
  }
}
