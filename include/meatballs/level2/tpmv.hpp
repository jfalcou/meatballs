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
  //! @defgroup meatballs_tpmv mbs::tpmv
  //! @ingroup meatballs_level2
  //! @brief Multiplies a triangular packed matrix by a vector.
  //================================================================================================
  //! @ingroup meatballs_tpmv
  //!
  //! Computes \f$x \leftarrow A x\f$ in place, where \f$A\f$ is the triangular packed matrix `a`.
  //! The vector `x` contains the operand before the call, and the product after it. With
  //! @ref meatballs_transpose "mbs::transpose(a)", the routine multiplies by the transposed matrix.
  //!
  //! \f[ x_i \leftarrow \sum_{j=0}^{i} a_{ij}\, x_j, \qquad i = n-1, \ldots, 0, \f]
  //! for mbs::lower, with \f$a_{ij}\f$ read from the packed triangle. With mbs::upper, the sum runs
  //! over \f$j \geq i\f$ and the index \f$i\f$ increases from 0.
  //! With mbs::unit_diagonal, \f$a_{ii} = 1\f$.
  //!
  //! The triangle is selected by mbs::lower or mbs::upper in a view built by mbs::packed. With
  //! mbs::unit_diagonal, the diagonal is taken as ones and is not read.
  //!
  //! The routine performs \f$n^2\f$ operations.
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
  //!   void tpmv(triangle<S, P, D> const& a, X const& x);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `a`: triangle of the packed matrix built by mbs::packed.
  //! - `x`: vector of \f$n\f$ elements to multiply, replaced by the product.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: tpmv](https://www.netlib.org/lapack/explore-html/db/d62/group__tpmv.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/tpmv.cpp}
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_vector X>
    requires(detail::is_packed_view<S> && detail::storage_of<S, X>)
  void tpmv(triangle<S, P, D> const& a, X const& x)
  {
    detail::triangular_v<false, S, P, D>(a.storage, x);
  }
}
