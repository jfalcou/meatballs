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
  //! `x` and `y` have the same size.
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
  //! - `x`, `y`: vectors to multiply.
  //!
  //! @subgroupheader{Return value}
  //! \f$\sum_i x_i\,y_i\f$, and zero for empty vectors.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level1/dot.cpp snippet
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
