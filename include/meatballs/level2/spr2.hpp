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
  //! @defgroup meatballs_spr2 mbs::spr2
  //! @ingroup meatballs_level2
  //! @brief Adds a symmetric rank-two update to a symmetric packed matrix.
  //================================================================================================
  //! @ingroup meatballs_spr2
  //!
  //! Computes \f$A \leftarrow \alpha x y^T + \alpha y x^T + A\f$ for the symmetric matrix \f$A\f$
  //! given by its packed triangle `a`.
  //!
  //! The routine reads and writes the triangle that mbs::lower or mbs::upper selects in a view
  //! built by mbs::packed. The packed storage contains the columns of the triangle one after the
  //! other, or its rows in a row-major order, which makes n(n + 1)/2 elements for an n by n matrix.
  //!
  //! When `alpha` is zero, the routine reads neither the vectors nor `a`.
  //!
  //! The size of `x` and of `y` is the number of rows of the matrix.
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
  //!   template<strided_vector X, strided_vector Y, typename S, uplo P>
  //!   void spr2(value_t<X> alpha, X const& x, Y const& y, triangle<S, P> const& a);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale of the update.
  //! - `x`, `y`: vectors of the update.
  //! - `a`: triangle of the packed matrix built by mbs::packed to update.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level2/spr2.cpp snippet
  //================================================================================================
  template<strided_vector X, strided_vector Y, typename S, uplo P>
    requires(detail::is_packed_view<S> && detail::writable_storage<S> &&
             detail::same_element<X, Y> && detail::storage_of<S, X>)
  void spr2(value_t<X> alpha, X const& x, Y const& y, triangle<S, P> const& a)
  {
    detail::symmetric_rank<P>(alpha, a.storage, x, y);
  }
}
