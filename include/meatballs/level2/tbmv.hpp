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
  //! @brief Multiplies a triangular band matrix by a vector.
  //================================================================================================
  //! @ingroup meatballs_tbmv
  //!
  //! Computes \f$x \leftarrow A x\f$ in place, where \f$A\f$ is the triangular band matrix `a`. The
  //! vector `x` contains the operand before the call, and the product after it. With
  //! @ref meatballs_transpose "mbs::transpose(a)", the routine multiplies by the transposed matrix.
  //!
  //! \f[ x_i \leftarrow \sum_{j=\max(0,\, i-k)}^{i} a_{ij}\, x_j, \qquad i = n-1, \ldots, 0, \f]
  //! for mbs::lower, where \f$k\f$ is `kl`. With mbs::upper, \f$k\f$ is `ku` and the sum runs over
  //! \f$i \leq j \leq \min(n-1,\, i+k)\f$. The index \f$i\f$ then increases from 0.
  //! With mbs::unit_diagonal, \f$a_{ii} = 1\f$.
  //!
  //! The triangle is selected by mbs::lower or mbs::upper in a view built by mbs::band. With
  //! mbs::upper, it has the `ku` diagonals above the main one, and with mbs::lower the `kl`
  //! diagonals below it. With mbs::unit_diagonal, the diagonal is taken as ones and is not read.
  //!
  //! The routine performs at most \f$n(2k + 1)\f$ operations.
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
  //! - `x`: vector of \f$n\f$ elements to multiply, replaced by the product.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: tbmv](https://www.netlib.org/lapack/explore-html/d6/d9f/group__tbmv.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/tbmv.cpp}
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_vector X>
    requires(detail::is_band_view<S> && detail::storage_of<S, X>)
  void tbmv(triangle<S, P, D> const& a, X const& x)
  {
    detail::triangular_v<false, S, P, D>(a.storage, x);
  }
}
