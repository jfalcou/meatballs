//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/detail/level3.hpp>
#include <meatballs/level1/common.hpp>

namespace mbs
{
  namespace detail
  {
    template<bool Left, uplo P, typename S, strided_matrix B, writable_matrix C>
    void symmetric_mm(value_t<C> alpha, S const& s, B const& b, value_t<C> beta, C const& c)
    {
      using T       = value_t<C>;
      auto const mb = as_matrix(b);
      auto const mc = as_matrix(c);
      MEATBALLS_ASSUME(s.rows() == s.cols() && s.rows() == (Left ? mc.rows() : mc.cols()));
      MEATBALLS_ASSUME(mb.rows() == mc.rows() && mb.cols() == mc.cols());
      if(mc.rows() == 0 || mc.cols() == 0 || (alpha == T(0) && beta == T(1))) return;
      symm<P, Left, T>(alpha, read_only(as_matrix(s)), read_only(mb), beta, mc);
    }
  }

  //================================================================================================
  //! @defgroup meatballs_symm mbs::symm
  //! @ingroup meatballs_level3
  //! @brief Multiplies a general matrix by a symmetric matrix.
  //================================================================================================
  //! @ingroup meatballs_symm
  //!
  //! Computes \f$C \leftarrow \alpha A B + \beta C\f$, where \f$A\f$ is the symmetric matrix `a`
  //! placed before `b`. Placed after `b`, the matrix `a` gives the product \f$\alpha B A\f$.
  //!
  //! Only the triangle that mbs::lower or mbs::upper selects in a matrix view is read, and the
  //! elements outside it may contain any value.
  //!
  //! If `alpha` is zero, neither `a` nor `b` is read. If `beta` is zero, the initial content of `c`
  //! is never read.
  //!
  //! The matrices `b` and `c` have the same size, and the triangle is n by n, where n is the number
  //! of rows of `c` on the left and its number of columns on the right.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signatures}
  //! @code
  //! namespace mbs
  //! {
  //!   template<typename S, uplo P, strided_matrix B, writable_matrix C>
  //!   void symm(value_t<C> alpha, triangle<S, P> const& a, B const& b, value_t<C> beta,
  //!     C const& c);
  //!
  //!   template<strided_matrix B, typename S, uplo P, writable_matrix C>
  //!   void symm(value_t<C> alpha, B const& b, triangle<S, P> const& a, value_t<C> beta,
  //!     C const& c);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `alpha`: scale of the product.
  //! - `a`: triangle of the symmetric matrix.
  //! - `b`: general matrix.
  //! - `beta`: scale of `c`.
  //! - `c`: matrix to update.
  //!
  //! @groupheader{Example}
  //! @snippet doc/level3/symm.cpp snippet
  //================================================================================================
  template<typename S, uplo P, strided_matrix B, writable_matrix C>
    requires(detail::is_matrix_view<S> && detail::same_element<B, C> && detail::storage_of<S, C>)
  void symm(value_t<C> alpha, triangle<S, P> const& a, B const& b, value_t<C> beta, C const& c)
  {
    detail::symmetric_mm<true, P>(alpha, a.storage, b, beta, c);
  }

  template<strided_matrix B, typename S, uplo P, writable_matrix C>
    requires(detail::is_matrix_view<S> && detail::same_element<B, C> && detail::storage_of<S, C>)
  void symm(value_t<C> alpha, B const& b, triangle<S, P> const& a, value_t<C> beta, C const& c)
  {
    detail::symmetric_mm<false, P>(alpha, a.storage, b, beta, c);
  }
}
