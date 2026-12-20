//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/level1/common.hpp>

#include <algorithm>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_copy mbs::copy
  //! @ingroup meatballs_level1
  //! @brief Copies a vector into another.
  //================================================================================================
  //! @ingroup meatballs_copy
  //!
  //! \f[ y_i \leftarrow x_i, \qquad i = 0, \ldots, n-1. \f]
  //!
  //! The routine moves \f$n\f$ elements and performs no arithmetic.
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
  //!   template<strided_vector X, writable_vector Y> void copy(X const& x, Y const& y);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `x`: vector to read.
  //! - `y`: vector to write, of the same size as `x`.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: copy](https://www.netlib.org/lapack/explore-html/d5/d2b/group__copy.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/copy.cpp}
  //================================================================================================
  template<strided_vector X, writable_vector Y>
    requires detail::same_element<X, Y>
  void copy(X const& x, Y const& y)
  {
    MEATBALLS_ASSUME(as_vector(x).size() == as_vector(y).size());
    auto const vx = as_vector(x);
    auto const vy = as_vector(y);
    if(vx.stride() == 1 && vy.stride() == 1)
      return void(std::copy_n(vx.data(), vx.size(), vy.data()));
    for(std::ptrdiff_t i = 0; i < vx.size(); ++i) vy[ i ] = vx[ i ];
  }
}
