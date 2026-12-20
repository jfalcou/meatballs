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
  //! passed before `b`. With `a` passed after `b`, the product is \f$\alpha B A\f$.
  //!
  //! \f[ c_{ij} \leftarrow \alpha \sum_{l=0}^{m-1} a_{il}\, b_{lj} + \beta\, c_{ij}, \qquad i = 0,
  //!     \ldots, m-1, \quad j = 0, \ldots, n-1, \f]
  //! for `a` passed before `b`, where \f$a_{il} = a_{li}\f$ is read from the triangle. With `a`
  //! passed after `b`, the product is \f$\sum_l b_{il}\, a_{lj}\f$ with \f$l = 0, \ldots, n-1\f$.
  //!
  //! Only the triangle that mbs::lower or mbs::upper selects in a matrix view is read, and the
  //! elements outside it may contain any value.
  //!
  //! When `alpha` is zero, the routine reads neither `a` nor `b`.
  //! When `beta` is zero, the routine does not read the initial values of `c`.
  //!
  //! The routine performs \f$2m^2 n\f$ operations with `a` on the left, and \f$2mn^2\f$ with `a` on
  //! the right.
  //!
  //! Each sum is computed in a different order than in the reference BLAS and can be rounded
  //! differently.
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
  //! - `alpha`: scale factor of the product.
  //! - `a`: triangle of the symmetric matrix, m by m on the left of `b` and n by n on its right.
  //! - `b`: general matrix, m by n.
  //! - `beta`: scale factor of `c`.
  //! - `c`: matrix to update, m by n.
  //!
  //! @groupheader{External references}
  //!   *  [Netlib: symm](https://www.netlib.org/lapack/explore-html/d0/d16/group__hemm.html)
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/level3/symm.cpp}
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
