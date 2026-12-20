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
  //! @brief Multiplies a triangular matrix by a vector.
  //================================================================================================
  //! @ingroup meatballs_trmv
  //!
  //! Computes \f$x \leftarrow A x\f$ in place, where \f$A\f$ is the triangular matrix `a`. The
  //! vector `x` contains the operand before the call, and the product after it. With
  //! @ref meatballs_transpose "mbs::transpose(a)", the routine multiplies by the transposed matrix.
  //!
  //! \f[ x_i \leftarrow \sum_{j=0}^{i} a_{ij}\, x_j, \qquad i = n-1, \ldots, 0, \f]
  //! for mbs::lower. In decreasing order of \f$i\f$, each \f$x_j\f$ is read before it is
  //! overwritten. With mbs::upper, the sum runs over \f$j \geq i\f$ and the index \f$i\f$ increases
  //! from 0. With mbs::unit_diagonal, \f$a_{ii} = 1\f$.
  //!
  //! The triangle is selected by mbs::lower or mbs::upper in a matrix view. With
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
  //!   void trmv(triangle<S, P, D> const& a, X const& x);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `a`: triangle of the matrix.
  //! - `x`: vector of \f$n\f$ elements to multiply, replaced by the product.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: trmv](https://www.netlib.org/lapack/explore-html/d6/d1c/group__trmv.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level2/trmv.cpp}
  //================================================================================================
  template<typename S, uplo P, diagonal D, writable_vector X>
    requires(detail::is_matrix_view<S> && detail::storage_of<S, X>)
  void trmv(triangle<S, P, D> const& a, X const& x)
  {
    detail::triangular_v<false, S, P, D>(a.storage, x);
  }
}
