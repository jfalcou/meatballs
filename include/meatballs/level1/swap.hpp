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
  //!   template<writable_vector X, writable_vector Y> void swap(X const& x, Y const& y);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `x`, `y`: vectors to exchange.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level1/swap.cpp snippet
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
