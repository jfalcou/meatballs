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
  //! @defgroup meatballs_tbmv mbs::tbmv
  //! @ingroup meatballs_level2
  //! @brief Multiplies a vector by a triangular band matrix.
  //================================================================================================
  //! @ingroup meatballs_tbmv
  //!
  //! Computes \f$x \leftarrow A x\f$ in place, where \f$A\f$ is the triangular band matrix `a`. The
  //! vector `x` contains the operand before the call, and the product after it.
  //!
  //! The triangle comes from mbs::lower or mbs::upper applied to a view that mbs::band builds.
  //! mbs::unit_diagonal takes a diagonal of ones, which the routine does not read, and
  //! `mbs::transpose(a)` multiplies by the transposed matrix.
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
  //!   void tbmv(triangle<S, P, D> const& a, X const& x);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `a`: triangle of the band matrix built by mbs::band.
  //! - `x`: vector to multiply, replaced by the product.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level2/tbmv.cpp snippet
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_vector X>
    requires(detail::is_band_view<S> && detail::storage_of<S, X>)
  void tbmv(triangle<S, P, D> const& a, X const& x)
  {
    detail::triangular_v<false, S, P, D>(a.storage, x);
  }
}
