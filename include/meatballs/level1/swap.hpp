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

#include <utility>

namespace mbs
{
  //================================================================================================
  //! @defgroup meatballs_swap mbs::swap
  //! @ingroup meatballs_level1
  //! @brief Exchanges the elements of two vectors.
  //================================================================================================
  //! @ingroup meatballs_swap
  //!
  //! \f[ (x_i, y_i) \leftarrow (y_i, x_i), \qquad i = 0, \ldots, n-1. \f]
  //!
  //! The routine moves \f$2n\f$ elements and performs no arithmetic.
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
  //!   template<writable_vector X, writable_vector Y> void swap(X const& x, Y const& y);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `x`, `y`: vectors to exchange, of the same size.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: swap](https://www.netlib.org/lapack/explore-html/d7/d51/group__swap.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level1/swap.cpp}
  //================================================================================================
  template<writable_vector X, writable_vector Y>
    requires detail::same_element<X, Y>
  void swap(X const& x, Y const& y)
  {
    MEATBALLS_ASSUME(as_vector(x).size() == as_vector(y).size());
    auto const vx = as_vector(x);
    auto const vy = as_vector(y);
    if(vx.stride() == 1 && vy.stride() == 1)
      return void(std::swap_ranges(vx.data(), vx.data() + vx.size(), vy.data()));
    for(std::ptrdiff_t i = 0; i < vx.size(); ++i) std::swap(vx[ i ], vy[ i ]);
  }
}
