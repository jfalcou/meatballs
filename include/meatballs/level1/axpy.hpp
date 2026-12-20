//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/level1/common.hpp>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_axpy mbs::axpy
  //! @ingroup meatballs_level1
  //! @brief Adds a scaled vector to a vector.
  //================================================================================================
  //! @ingroup meatballs_axpy
  //!
  //! \f[ y_i \leftarrow \alpha\, x_i + y_i, \qquad i = 0, \ldots, n-1. \f]
  //!
  //! When `alpha` is zero, the routine reads neither `x` nor `y`.
  //!
  //! The routine performs \f$2n\f$ operations, one fused multiply-add per element.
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
  //!   template<strided_vector X, writable_vector Y>
  //!   void axpy(value_t<Y> alpha, X const& x, Y const& y);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale factor of `x`.
  //! - `x`: vector to add.
  //! - `y`: vector to update, of the same size as `x`.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: axpy](https://www.netlib.org/lapack/explore-html/d5/d4b/group__axpy.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/axpy.cpp}
  //================================================================================================
  template<strided_vector X, writable_vector Y>
    requires detail::same_element<X, Y>
  void axpy(value_t<Y> alpha, X const& x, Y const& y)
  {
    MEATBALLS_ASSUME(as_vector(x).size() == as_vector(y).size());
    auto const vx = as_vector(x);
    auto const vy = as_vector(y);
    if(alpha == 0) return;
    if(vx.stride() == 1 && vy.stride() == 1)
    {
      return detail::blocked(vx.size(),
                             [ & ](std::ptrdiff_t lo, std::ptrdiff_t len)
                             { detail::axpy(alpha, vx.data() + lo, vy.data() + lo, len); });
    }
    for(std::ptrdiff_t i = 0; i < vx.size(); ++i) vy[ i ] += alpha * vx[ i ];
  }
}
