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
  //! @defgroup meatballs_dot mbs::dot
  //! @ingroup meatballs_level1
  //! @brief Computes the dot product of two vectors.
  //================================================================================================
  //! @ingroup meatballs_dot
  //!
  //! \f[ x^T y = \sum_{i=0}^{n-1} x_i\, y_i. \f]
  //!
  //! The routine performs \f$2n\f$ operations.
  //!
  //! A contiguous vector of \f$2^{15}\f$ elements or more is summed in 64 blocks whose partial sums
  //! are added in block order. The result does not depend on the number of threads.
  //! Each sum is computed in a different order than in the reference BLAS and can be rounded
  //! differently.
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
  //!   template<strided_vector X, strided_vector Y>
  //!   value_t<X> dot(X const& x, Y const& y);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `x`, `y`: vectors to multiply, of the same size.
  //!
  //! @subgroupheader{Return value} \f$\sum_i x_i\,y_i\f$, or zero for empty vectors.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: dot](https://www.netlib.org/lapack/explore-html/d1/dcc/group__dot.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/dot.cpp}
  //================================================================================================
  template<strided_vector X, strided_vector Y>
    requires detail::same_element<X, Y>
  value_t<X> dot(X const& x, Y const& y)
  {
    MEATBALLS_ASSUME(as_vector(x).size() == as_vector(y).size());
    auto const vx = as_vector(x);
    auto const vy = as_vector(y);
    if(vx.stride() == 1 && vy.stride() == 1)
    {
      return detail::blocked_reduce<value_t<X>>(
          vx.size(),
          [ & ](std::ptrdiff_t lo, std::ptrdiff_t len)
          { return detail::dot(vx.data() + lo, vy.data() + lo, len); });
    }
    value_t<X> s = 0;
    for(std::ptrdiff_t i = 0; i < vx.size(); ++i) s += vx[ i ] * vy[ i ];
    return s;
  }
}
