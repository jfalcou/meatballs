//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/level1.hpp>
#include <meatballs/level2.hpp>
#include <meatballs/level3.hpp>
#include <meatballs/views.hpp>

#include <algorithm>
#include <cstddef>
#include <span>

//! @brief Functions with the reference CBLAS argument lists
namespace mbs::cblas
{
  //! @addtogroup meatballs_cblas
  //! @{

  //! @brief Matrix storage order, with the values of `CBLAS_ORDER`
  enum class order
  {
    row_major = 101, //!< `CblasRowMajor`, the elements of a row are contiguous
    col_major = 102  //!< `CblasColMajor`, the elements of a column are contiguous
  };

  //! @brief Operation on a matrix, with the values of `CBLAS_TRANSPOSE`
  enum class transpose
  {
    no_trans   = 111, //!< `CblasNoTrans`, the matrix itself
    trans      = 112, //!< `CblasTrans`, the transposed matrix
    conj_trans = 113  //!< `CblasConjTrans`, the transposed matrix for a real element type
  };

  //! @brief Triangle of a matrix, with the values of `CBLAS_UPLO`
  enum class uplo
  {
    upper = 121, //!< `CblasUpper`, the diagonal and the elements above it
    lower = 122  //!< `CblasLower`, the diagonal and the elements below it
  };

  //! @brief Diagonal of a triangular matrix, with the values of `CBLAS_DIAG`
  enum class diag
  {
    non_unit = 131, //!< `CblasNonUnit`, the diagonal is read from memory
    unit     = 132  //!< `CblasUnit`, the diagonal is taken as ones and not read
  };

  //! @brief Side of a symmetric or triangular matrix in a product, with the values of `CBLAS_SIDE`
  enum class side
  {
    left  = 141, //!< `CblasLeft`, the matrix multiplies from the left
    right = 142  //!< `CblasRight`, the matrix multiplies from the right
  };

  //! @}

  namespace detail
  {
    template<typename T> constexpr vector_view<T> vec(T* x, int n, int inc) noexcept
    {
      std::ptrdiff_t const sn = n > 0 ? n : 0;
      return vector_view<T>(inc < 0 && sn > 0 ? x + (sn - 1) * -std::ptrdiff_t(inc) : x, sn, inc);
    }

    constexpr layout lay(order o) noexcept
    {
      return o == order::col_major ? layout::col_major : layout::row_major;
    }

    constexpr bool transposed(transpose t) noexcept { return t != transpose::no_trans; }

    template<typename T> constexpr auto mat(order o, T* a, int m, int n, int lda)
    {
      MEATBALLS_ASSUME(lda >= std::max(1, o == order::col_major ? m : n));
      return matrix_view<T>(a, m, n, lay(o), lda);
    }

    template<typename T> constexpr auto band(order o, T* a, int m, int n, int kl, int ku, int lda)
    {
      if(o == order::col_major)
        return mbs::band(matrix_view<T>(a, kl + ku + 1, n, layout::col_major, lda), m, n, kl, ku);
      auto const s = matrix_view<T>(a, m, kl + ku + 1, layout::row_major, lda);
      return mbs::transpose(mbs::band(mbs::transpose(s), n, m, ku, kl));
    }

    template<typename T> constexpr auto half_band(order o, uplo u, T* a, int n, int k, int lda)
    {
      return band(o, a, n, n, u == uplo::lower ? k : 0, u == uplo::upper ? k : 0, lda);
    }

    template<typename S, typename F> void part(uplo u, S const& s, F&& f)
    {
      if(u == uplo::upper) f(mbs::upper(s));
      else f(mbs::lower(s));
    }

    template<typename S, typename F> void tri(uplo u, transpose t, diag d, S const& s, F&& f)
    {
      part(u,
           s,
           [ & ](auto p)
           {
             auto const g = [ & ](auto q)
             {
               if(transposed(t)) f(mbs::transpose(q));
               else f(q);
             };
             if(d == diag::unit) g(mbs::unit_diagonal(p));
             else g(p);
           });
    }

    template<typename T> void rotg(T* a, T* b, T* c, T* s) noexcept { mbs::rotg(*a, *b, *c, *s); }
    template<typename T> void rotmg(T* d1, T* d2, T* x1, T y1, T* p) noexcept
    {
      mbs::rotmg(*d1, *d2, *x1, y1, std::span<T, 5>(p, 5));
    }
    template<typename T> void rot(int n, T* x, int ix, T* y, int iy, T c, T s) noexcept
    {
      mbs::rot(vec(x, n, ix), vec(y, n, iy), c, s);
    }
    template<typename T> void rotm(int n, T* x, int ix, T* y, int iy, T const* p) noexcept
    {
      mbs::rotm(vec(x, n, ix), vec(y, n, iy), std::span<T const, 5>(p, 5));
    }
    template<typename T> void swap(int n, T* x, int ix, T* y, int iy) noexcept
    {
      mbs::swap(vec(x, n, ix), vec(y, n, iy));
    }
    template<typename T> void scal(int n, T alpha, T* x, int ix) noexcept
    {
      if(ix > 0) mbs::scal(alpha, vec(x, n, ix));
    }
    template<typename T> void copy(int n, T const* x, int ix, T* y, int iy) noexcept
    {
      mbs::copy(vec(x, n, ix), vec(y, n, iy));
    }
    template<typename T> void axpy(int n, T alpha, T const* x, int ix, T* y, int iy) noexcept
    {
      mbs::axpy(alpha, vec(x, n, ix), vec(y, n, iy));
    }
    template<typename T> T dot(int n, T const* x, int ix, T const* y, int iy) noexcept
    {
      return mbs::dot(vec(x, n, ix), vec(y, n, iy));
    }
    template<typename T> T nrm2(int n, T const* x, int ix) noexcept
    {
      return mbs::nrm2(vec(x, n, ix));
    }
    template<typename T> T asum(int n, T const* x, int ix) noexcept
    {
      return ix > 0 ? mbs::asum(vec(x, n, ix)) : T(0);
    }
    template<typename T> std::size_t iamax(int n, T const* x, int ix) noexcept
    {
      return ix > 0 ? static_cast<std::size_t>(mbs::iamax(vec(x, n, ix))) : 0;
    }

    template<typename T>
    void gemv(order     o,
              transpose t,
              int       m,
              int       n,
              T         alpha,
              T const*  a,
              int       lda,
              T const*  x,
              int       ix,
              T         beta,
              T*        y,
              int       iy)
    {
      auto const A  = mat(o, a, m, n, lda);
      int const  nx = transposed(t) ? m : n;
      int const  ny = transposed(t) ? n : m;
      if(transposed(t)) mbs::gemv(alpha, mbs::transpose(A), vec(x, nx, ix), beta, vec(y, ny, iy));
      else mbs::gemv(alpha, A, vec(x, nx, ix), beta, vec(y, ny, iy));
    }
    template<typename T>
    void gbmv(order     o,
              transpose t,
              int       m,
              int       n,
              int       kl,
              int       ku,
              T         alpha,
              T const*  a,
              int       lda,
              T const*  x,
              int       ix,
              T         beta,
              T*        y,
              int       iy)
    {
      auto const B  = band(o, a, m, n, kl, ku, lda);
      int const  nx = transposed(t) ? m : n;
      int const  ny = transposed(t) ? n : m;
      if(transposed(t)) mbs::gbmv(alpha, mbs::transpose(B), vec(x, nx, ix), beta, vec(y, ny, iy));
      else mbs::gbmv(alpha, B, vec(x, nx, ix), beta, vec(y, ny, iy));
    }
    template<typename T>
    void symv(order    o,
              uplo     u,
              int      n,
              T        alpha,
              T const* a,
              int      lda,
              T const* x,
              int      ix,
              T        beta,
              T*       y,
              int      iy)
    {
      part(u,
           mat(o, a, n, n, lda),
           [ & ](auto A) { mbs::symv(alpha, A, vec(x, n, ix), beta, vec(y, n, iy)); });
    }
    template<typename T>
    void sbmv(order    o,
              uplo     u,
              int      n,
              int      k,
              T        alpha,
              T const* a,
              int      lda,
              T const* x,
              int      ix,
              T        beta,
              T*       y,
              int      iy)
    {
      auto const B = half_band(o, u, a, n, k, lda);
      part(u, B, [ & ](auto A) { mbs::sbmv(alpha, A, vec(x, n, ix), beta, vec(y, n, iy)); });
    }
    template<typename T>
    void
    spmv(order o, uplo u, int n, T alpha, T const* ap, T const* x, int ix, T beta, T* y, int iy)
    {
      part(u,
           packed(ap, n, lay(o)),
           [ & ](auto A) { mbs::spmv(alpha, A, vec(x, n, ix), beta, vec(y, n, iy)); });
    }
    template<typename T>
    void trmv(order o, uplo u, transpose t, diag d, int n, T const* a, int lda, T* x, int ix)
    {
      tri(u, t, d, mat(o, a, n, n, lda), [ & ](auto A) { mbs::trmv(A, vec(x, n, ix)); });
    }
    template<typename T>
    void tbmv(order o, uplo u, transpose t, diag d, int n, int k, T const* a, int lda, T* x, int ix)
    {
      auto const B = half_band(o, u, a, n, k, lda);
      tri(u, t, d, B, [ & ](auto A) { mbs::tbmv(A, vec(x, n, ix)); });
    }
    template<typename T>
    void tpmv(order o, uplo u, transpose t, diag d, int n, T const* ap, T* x, int ix)
    {
      tri(u, t, d, packed(ap, n, lay(o)), [ & ](auto A) { mbs::tpmv(A, vec(x, n, ix)); });
    }
    template<typename T>
    void trsv(order o, uplo u, transpose t, diag d, int n, T const* a, int lda, T* x, int ix)
    {
      tri(u, t, d, mat(o, a, n, n, lda), [ & ](auto A) { mbs::trsv(A, vec(x, n, ix)); });
    }

    template<typename T> constexpr auto operand(order o, transpose t, T* a, int m, int n, int lda)
    {
      return transposed(t) ? mbs::transpose(mat(o, a, n, m, lda)) : mat(o, a, m, n, lda);
    }

    template<typename T>
    void gemm(order     o,
              transpose ta,
              transpose tb,
              int       m,
              int       n,
              int       k,
              T         alpha,
              T const*  a,
              int       lda,
              T const*  b,
              int       ldb,
              T         beta,
              T*        c,
              int       ldc)
    {
      mbs::gemm(alpha,
                operand(o, ta, a, m, k, lda),
                operand(o, tb, b, k, n, ldb),
                beta,
                mat(o, c, m, n, ldc));
    }

    template<typename T>
    void symm(order    o,
              side     sd,
              uplo     u,
              int      m,
              int      n,
              T        alpha,
              T const* a,
              int      lda,
              T const* b,
              int      ldb,
              T        beta,
              T*       c,
              int      ldc)
    {
      int const  na = sd == side::left ? m : n;
      auto const B  = mat(o, b, m, n, ldb);
      auto const C  = mat(o, c, m, n, ldc);
      part(u,
           mat(o, a, na, na, lda),
           [ & ](auto A)
           {
             if(sd == side::left) mbs::symm(alpha, A, B, beta, C);
             else mbs::symm(alpha, B, A, beta, C);
           });
    }

    template<typename T>
    void syrk(order     o,
              uplo      u,
              transpose t,
              int       n,
              int       k,
              T         alpha,
              T const*  a,
              int       lda,
              T         beta,
              T*        c,
              int       ldc)
    {
      auto const A = operand(o, t, a, n, k, lda);
      part(u, mat(o, c, n, n, ldc), [ & ](auto C) { mbs::syrk(alpha, A, beta, C); });
    }

    template<typename T>
    void syr2k(order     o,
               uplo      u,
               transpose t,
               int       n,
               int       k,
               T         alpha,
               T const*  a,
               int       lda,
               T const*  b,
               int       ldb,
               T         beta,
               T*        c,
               int       ldc)
    {
      auto const A = operand(o, t, a, n, k, lda);
      auto const B = operand(o, t, b, n, k, ldb);
      part(u, mat(o, c, n, n, ldc), [ & ](auto C) { mbs::syr2k(alpha, A, B, beta, C); });
    }

    template<bool Solve, typename T>
    void triangular_mm(order     o,
                       side      sd,
                       uplo      u,
                       transpose t,
                       diag      d,
                       int       m,
                       int       n,
                       T         alpha,
                       T const*  a,
                       int       lda,
                       T*        b,
                       int       ldb)
    {
      int const  na = sd == side::left ? m : n;
      auto const B  = mat(o, b, m, n, ldb);
      tri(u,
          t,
          d,
          mat(o, a, na, na, lda),
          [ & ](auto A)
          {
            if constexpr(Solve)
            {
              if(sd == side::left) mbs::trsm(alpha, A, B);
              else mbs::trsm(alpha, B, A);
            }
            else
            {
              if(sd == side::left) mbs::trmm(alpha, A, B);
              else mbs::trmm(alpha, B, A);
            }
          });
    }
    template<typename T>
    void tbsv(order o, uplo u, transpose t, diag d, int n, int k, T const* a, int lda, T* x, int ix)
    {
      auto const B = half_band(o, u, a, n, k, lda);
      tri(u, t, d, B, [ & ](auto A) { mbs::tbsv(A, vec(x, n, ix)); });
    }
    template<typename T>
    void tpsv(order o, uplo u, transpose t, diag d, int n, T const* ap, T* x, int ix)
    {
      tri(u, t, d, packed(ap, n, lay(o)), [ & ](auto A) { mbs::tpsv(A, vec(x, n, ix)); });
    }
    template<typename T>
    void ger(order o, int m, int n, T alpha, T const* x, int ix, T const* y, int iy, T* a, int lda)
    {
      mbs::ger(alpha, vec(x, m, ix), vec(y, n, iy), mat(o, a, m, n, lda));
    }
    template<typename T>
    void syr(order o, uplo u, int n, T alpha, T const* x, int ix, T* a, int lda)
    {
      part(u, mat(o, a, n, n, lda), [ & ](auto A) { mbs::syr(alpha, vec(x, n, ix), A); });
    }
    template<typename T> void spr(order o, uplo u, int n, T alpha, T const* x, int ix, T* ap)
    {
      part(u, packed(ap, n, lay(o)), [ & ](auto A) { mbs::spr(alpha, vec(x, n, ix), A); });
    }
    template<typename T>
    void
    syr2(order o, uplo u, int n, T alpha, T const* x, int ix, T const* y, int iy, T* a, int lda)
    {
      part(u,
           mat(o, a, n, n, lda),
           [ & ](auto A) { mbs::syr2(alpha, vec(x, n, ix), vec(y, n, iy), A); });
    }
    template<typename T>
    void spr2(order o, uplo u, int n, T alpha, T const* x, int ix, T const* y, int iy, T* ap)
    {
      part(u,
           packed(ap, n, lay(o)),
           [ & ](auto A) { mbs::spr2(alpha, vec(x, n, ix), vec(y, n, iy), A); });
    }
  }

  //================================================================================================
  //! @defgroup meatballs_cblas_rotg mbs::cblas::srotg, mbs::cblas::drotg
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::rotg.
  //!
  //! `srotg` and `drotg` take the arguments of `cblas_srotg` and `cblas_drotg` and call mbs::rotg.
  //================================================================================================
  //! @ingroup meatballs_cblas_rotg
  //! @{
  //! Overload for `float`.
  inline void srotg(float* a, float* b, float* c, float* s) noexcept
  {
    detail::rotg<float>(a, b, c, s);
  }

  //! Overload for `double`.
  inline void drotg(double* a, double* b, double* c, double* s) noexcept
  {
    detail::rotg<double>(a, b, c, s);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_rotmg mbs::cblas::srotmg, mbs::cblas::drotmg
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::rotmg.
  //!
  //! `srotmg` and `drotmg` take the arguments of `cblas_srotmg` and `cblas_drotmg` and call
  //! mbs::rotmg.
  //================================================================================================
  //! @ingroup meatballs_cblas_rotmg
  //! @{
  //! Overload for `float`.
  inline void srotmg(float* d1, float* d2, float* x1, float y1, float* param) noexcept
  {
    detail::rotmg<float>(d1, d2, x1, y1, param);
  }

  //! Overload for `double`.
  inline void drotmg(double* d1, double* d2, double* x1, double y1, double* param) noexcept
  {
    detail::rotmg<double>(d1, d2, x1, y1, param);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_rot mbs::cblas::srot, mbs::cblas::drot
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::rot.
  //!
  //! `srot` and `drot` take the arguments of `cblas_srot` and `cblas_drot` and call mbs::rot on the
  //! views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_rot
  //! @{
  //! Overload for `float`.
  inline void srot(int n, float* x, int incx, float* y, int incy, float c, float s) noexcept
  {
    detail::rot<float>(n, x, incx, y, incy, c, s);
  }

  //! Overload for `double`.
  inline void drot(int n, double* x, int incx, double* y, int incy, double c, double s) noexcept
  {
    detail::rot<double>(n, x, incx, y, incy, c, s);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_rotm mbs::cblas::srotm, mbs::cblas::drotm
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::rotm.
  //!
  //! `srotm` and `drotm` take the arguments of `cblas_srotm` and `cblas_drotm` and call mbs::rotm
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_rotm
  //! @{
  //! Overload for `float`.
  inline void srotm(int n, float* x, int incx, float* y, int incy, float const* param) noexcept
  {
    detail::rotm<float>(n, x, incx, y, incy, param);
  }

  //! Overload for `double`.
  inline void drotm(int n, double* x, int incx, double* y, int incy, double const* param) noexcept
  {
    detail::rotm<double>(n, x, incx, y, incy, param);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_swap mbs::cblas::sswap, mbs::cblas::dswap
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::swap.
  //!
  //! `sswap` and `dswap` take the arguments of `cblas_sswap` and `cblas_dswap` and call mbs::swap
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_swap
  //! @{
  //! Overload for `float`.
  inline void sswap(int n, float* x, int incx, float* y, int incy) noexcept
  {
    detail::swap<float>(n, x, incx, y, incy);
  }

  //! Overload for `double`.
  inline void dswap(int n, double* x, int incx, double* y, int incy) noexcept
  {
    detail::swap<double>(n, x, incx, y, incy);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_scal mbs::cblas::sscal, mbs::cblas::dscal
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::scal.
  //!
  //! `sscal` and `dscal` take the arguments of `cblas_sscal` and `cblas_dscal` and call mbs::scal
  //! on the views these arguments describe.
  //!
  //! If `incx` is zero or negative, the vector is left unchanged.
  //================================================================================================
  //! @ingroup meatballs_cblas_scal
  //! @{
  //! Overload for `float`.
  inline void sscal(int n, float alpha, float* x, int incx) noexcept
  {
    detail::scal<float>(n, alpha, x, incx);
  }

  //! Overload for `double`.
  inline void dscal(int n, double alpha, double* x, int incx) noexcept
  {
    detail::scal<double>(n, alpha, x, incx);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_copy mbs::cblas::scopy, mbs::cblas::dcopy
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::copy.
  //!
  //! `scopy` and `dcopy` take the arguments of `cblas_scopy` and `cblas_dcopy` and call mbs::copy
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_copy
  //! @{
  //! Overload for `float`.
  inline void scopy(int n, float const* x, int incx, float* y, int incy) noexcept
  {
    detail::copy<float>(n, x, incx, y, incy);
  }

  //! Overload for `double`.
  inline void dcopy(int n, double const* x, int incx, double* y, int incy) noexcept
  {
    detail::copy<double>(n, x, incx, y, incy);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_axpy mbs::cblas::saxpy, mbs::cblas::daxpy
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::axpy.
  //!
  //! `saxpy` and `daxpy` take the arguments of `cblas_saxpy` and `cblas_daxpy` and call mbs::axpy
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_axpy
  //! @{
  //! Overload for `float`.
  inline void saxpy(int n, float alpha, float const* x, int incx, float* y, int incy) noexcept
  {
    detail::axpy<float>(n, alpha, x, incx, y, incy);
  }

  //! Overload for `double`.
  inline void daxpy(int n, double alpha, double const* x, int incx, double* y, int incy) noexcept
  {
    detail::axpy<double>(n, alpha, x, incx, y, incy);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_dot mbs::cblas::sdot, mbs::cblas::ddot
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::dot.
  //!
  //! `sdot` and `ddot` take the arguments of `cblas_sdot` and `cblas_ddot` and call mbs::dot on the
  //! views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_dot
  //! @{
  //! Overload for `float`.
  inline float sdot(int n, float const* x, int incx, float const* y, int incy) noexcept
  {
    return detail::dot<float>(n, x, incx, y, incy);
  }

  //! Overload for `double`.
  inline double ddot(int n, double const* x, int incx, double const* y, int incy) noexcept
  {
    return detail::dot<double>(n, x, incx, y, incy);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_nrm2 mbs::cblas::snrm2, mbs::cblas::dnrm2
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::nrm2.
  //!
  //! `snrm2` and `dnrm2` take the arguments of `cblas_snrm2` and `cblas_dnrm2` and call mbs::nrm2
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_nrm2
  //! @{
  //! Overload for `float`.
  inline float snrm2(int n, float const* x, int incx) noexcept
  {
    return detail::nrm2<float>(n, x, incx);
  }

  //! Overload for `double`.
  inline double dnrm2(int n, double const* x, int incx) noexcept
  {
    return detail::nrm2<double>(n, x, incx);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_asum mbs::cblas::sasum, mbs::cblas::dasum
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::asum.
  //!
  //! `sasum` and `dasum` take the arguments of `cblas_sasum` and `cblas_dasum` and call mbs::asum
  //! on the views these arguments describe.
  //!
  //! If `incx` is zero or negative, the result is zero.
  //================================================================================================
  //! @ingroup meatballs_cblas_asum
  //! @{
  //! Overload for `float`.
  inline float sasum(int n, float const* x, int incx) noexcept
  {
    return detail::asum<float>(n, x, incx);
  }

  //! Overload for `double`.
  inline double dasum(int n, double const* x, int incx) noexcept
  {
    return detail::asum<double>(n, x, incx);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_gemv mbs::cblas::sgemv, mbs::cblas::dgemv
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::gemv.
  //!
  //! `sgemv` and `dgemv` take the arguments of `cblas_sgemv` and `cblas_dgemv` and call mbs::gemv
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_gemv
  //! @{
  //! Overload for `float`.
  inline void sgemv(order        o,
                    transpose    t,
                    int          m,
                    int          n,
                    float        alpha,
                    float const* a,
                    int          lda,
                    float const* x,
                    int          incx,
                    float        beta,
                    float*       y,
                    int          incy)
  {
    detail::gemv<float>(o, t, m, n, alpha, a, lda, x, incx, beta, y, incy);
  }

  //! Overload for `double`.
  inline void dgemv(order         o,
                    transpose     t,
                    int           m,
                    int           n,
                    double        alpha,
                    double const* a,
                    int           lda,
                    double const* x,
                    int           incx,
                    double        beta,
                    double*       y,
                    int           incy)
  {
    detail::gemv<double>(o, t, m, n, alpha, a, lda, x, incx, beta, y, incy);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_gbmv mbs::cblas::sgbmv, mbs::cblas::dgbmv
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::gbmv.
  //!
  //! `sgbmv` and `dgbmv` take the arguments of `cblas_sgbmv` and `cblas_dgbmv` and call mbs::gbmv
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_gbmv
  //! @{
  //! Overload for `float`.
  inline void sgbmv(order        o,
                    transpose    t,
                    int          m,
                    int          n,
                    int          kl,
                    int          ku,
                    float        alpha,
                    float const* a,
                    int          lda,
                    float const* x,
                    int          incx,
                    float        beta,
                    float*       y,
                    int          incy)
  {
    detail::gbmv<float>(o, t, m, n, kl, ku, alpha, a, lda, x, incx, beta, y, incy);
  }

  //! Overload for `double`.
  inline void dgbmv(order         o,
                    transpose     t,
                    int           m,
                    int           n,
                    int           kl,
                    int           ku,
                    double        alpha,
                    double const* a,
                    int           lda,
                    double const* x,
                    int           incx,
                    double        beta,
                    double*       y,
                    int           incy)
  {
    detail::gbmv<double>(o, t, m, n, kl, ku, alpha, a, lda, x, incx, beta, y, incy);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_symv mbs::cblas::ssymv, mbs::cblas::dsymv
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::symv.
  //!
  //! `ssymv` and `dsymv` take the arguments of `cblas_ssymv` and `cblas_dsymv` and call mbs::symv
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_symv
  //! @{
  //! Overload for `float`.
  inline void ssymv(order        o,
                    uplo         u,
                    int          n,
                    float        alpha,
                    float const* a,
                    int          lda,
                    float const* x,
                    int          incx,
                    float        beta,
                    float*       y,
                    int          incy)
  {
    detail::symv<float>(o, u, n, alpha, a, lda, x, incx, beta, y, incy);
  }

  //! Overload for `double`.
  inline void dsymv(order         o,
                    uplo          u,
                    int           n,
                    double        alpha,
                    double const* a,
                    int           lda,
                    double const* x,
                    int           incx,
                    double        beta,
                    double*       y,
                    int           incy)
  {
    detail::symv<double>(o, u, n, alpha, a, lda, x, incx, beta, y, incy);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_sbmv mbs::cblas::ssbmv, mbs::cblas::dsbmv
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::sbmv.
  //!
  //! `ssbmv` and `dsbmv` take the arguments of `cblas_ssbmv` and `cblas_dsbmv` and call mbs::sbmv
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_sbmv
  //! @{
  //! Overload for `float`.
  inline void ssbmv(order        o,
                    uplo         u,
                    int          n,
                    int          k,
                    float        alpha,
                    float const* a,
                    int          lda,
                    float const* x,
                    int          incx,
                    float        beta,
                    float*       y,
                    int          incy)
  {
    detail::sbmv<float>(o, u, n, k, alpha, a, lda, x, incx, beta, y, incy);
  }

  //! Overload for `double`.
  inline void dsbmv(order         o,
                    uplo          u,
                    int           n,
                    int           k,
                    double        alpha,
                    double const* a,
                    int           lda,
                    double const* x,
                    int           incx,
                    double        beta,
                    double*       y,
                    int           incy)
  {
    detail::sbmv<double>(o, u, n, k, alpha, a, lda, x, incx, beta, y, incy);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_spmv mbs::cblas::sspmv, mbs::cblas::dspmv
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::spmv.
  //!
  //! `sspmv` and `dspmv` take the arguments of `cblas_sspmv` and `cblas_dspmv` and call mbs::spmv
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_spmv
  //! @{
  //! Overload for `float`.
  inline void sspmv(order        o,
                    uplo         u,
                    int          n,
                    float        alpha,
                    float const* ap,
                    float const* x,
                    int          incx,
                    float        beta,
                    float*       y,
                    int          incy)
  {
    detail::spmv<float>(o, u, n, alpha, ap, x, incx, beta, y, incy);
  }

  //! Overload for `double`.
  inline void dspmv(order         o,
                    uplo          u,
                    int           n,
                    double        alpha,
                    double const* ap,
                    double const* x,
                    int           incx,
                    double        beta,
                    double*       y,
                    int           incy)
  {
    detail::spmv<double>(o, u, n, alpha, ap, x, incx, beta, y, incy);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_trmv mbs::cblas::strmv, mbs::cblas::dtrmv
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::trmv.
  //!
  //! `strmv` and `dtrmv` take the arguments of `cblas_strmv` and `cblas_dtrmv` and call mbs::trmv
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_trmv
  //! @{
  //! Overload for `float`.
  inline void
  strmv(order o, uplo u, transpose t, diag d, int n, float const* a, int lda, float* x, int incx)
  {
    detail::trmv<float>(o, u, t, d, n, a, lda, x, incx);
  }

  //! Overload for `double`.
  inline void
  dtrmv(order o, uplo u, transpose t, diag d, int n, double const* a, int lda, double* x, int incx)
  {
    detail::trmv<double>(o, u, t, d, n, a, lda, x, incx);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_tbmv mbs::cblas::stbmv, mbs::cblas::dtbmv
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::tbmv.
  //!
  //! `stbmv` and `dtbmv` take the arguments of `cblas_stbmv` and `cblas_dtbmv` and call mbs::tbmv
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_tbmv
  //! @{
  //! Overload for `float`.
  inline void stbmv(order        o,
                    uplo         u,
                    transpose    t,
                    diag         d,
                    int          n,
                    int          k,
                    float const* a,
                    int          lda,
                    float*       x,
                    int          incx)
  {
    detail::tbmv<float>(o, u, t, d, n, k, a, lda, x, incx);
  }

  //! Overload for `double`.
  inline void dtbmv(order         o,
                    uplo          u,
                    transpose     t,
                    diag          d,
                    int           n,
                    int           k,
                    double const* a,
                    int           lda,
                    double*       x,
                    int           incx)
  {
    detail::tbmv<double>(o, u, t, d, n, k, a, lda, x, incx);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_tpmv mbs::cblas::stpmv, mbs::cblas::dtpmv
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::tpmv.
  //!
  //! `stpmv` and `dtpmv` take the arguments of `cblas_stpmv` and `cblas_dtpmv` and call mbs::tpmv
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_tpmv
  //! @{
  //! Overload for `float`.
  inline void
  stpmv(order o, uplo u, transpose t, diag d, int n, float const* ap, float* x, int incx)
  {
    detail::tpmv<float>(o, u, t, d, n, ap, x, incx);
  }

  //! Overload for `double`.
  inline void
  dtpmv(order o, uplo u, transpose t, diag d, int n, double const* ap, double* x, int incx)
  {
    detail::tpmv<double>(o, u, t, d, n, ap, x, incx);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_trsv mbs::cblas::strsv, mbs::cblas::dtrsv
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::trsv.
  //!
  //! `strsv` and `dtrsv` take the arguments of `cblas_strsv` and `cblas_dtrsv` and call mbs::trsv
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_trsv
  //! @{
  //! Overload for `float`.
  inline void
  strsv(order o, uplo u, transpose t, diag d, int n, float const* a, int lda, float* x, int incx)
  {
    detail::trsv<float>(o, u, t, d, n, a, lda, x, incx);
  }

  //! Overload for `double`.
  inline void
  dtrsv(order o, uplo u, transpose t, diag d, int n, double const* a, int lda, double* x, int incx)
  {
    detail::trsv<double>(o, u, t, d, n, a, lda, x, incx);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_tbsv mbs::cblas::stbsv, mbs::cblas::dtbsv
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::tbsv.
  //!
  //! `stbsv` and `dtbsv` take the arguments of `cblas_stbsv` and `cblas_dtbsv` and call mbs::tbsv
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_tbsv
  //! @{
  //! Overload for `float`.
  inline void stbsv(order        o,
                    uplo         u,
                    transpose    t,
                    diag         d,
                    int          n,
                    int          k,
                    float const* a,
                    int          lda,
                    float*       x,
                    int          incx)
  {
    detail::tbsv<float>(o, u, t, d, n, k, a, lda, x, incx);
  }

  //! Overload for `double`.
  inline void dtbsv(order         o,
                    uplo          u,
                    transpose     t,
                    diag          d,
                    int           n,
                    int           k,
                    double const* a,
                    int           lda,
                    double*       x,
                    int           incx)
  {
    detail::tbsv<double>(o, u, t, d, n, k, a, lda, x, incx);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_tpsv mbs::cblas::stpsv, mbs::cblas::dtpsv
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::tpsv.
  //!
  //! `stpsv` and `dtpsv` take the arguments of `cblas_stpsv` and `cblas_dtpsv` and call mbs::tpsv
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_tpsv
  //! @{
  //! Overload for `float`.
  inline void
  stpsv(order o, uplo u, transpose t, diag d, int n, float const* ap, float* x, int incx)
  {
    detail::tpsv<float>(o, u, t, d, n, ap, x, incx);
  }

  //! Overload for `double`.
  inline void
  dtpsv(order o, uplo u, transpose t, diag d, int n, double const* ap, double* x, int incx)
  {
    detail::tpsv<double>(o, u, t, d, n, ap, x, incx);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_ger mbs::cblas::sger, mbs::cblas::dger
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::ger.
  //!
  //! `sger` and `dger` take the arguments of `cblas_sger` and `cblas_dger` and call mbs::ger on the
  //! views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_ger
  //! @{
  //! Overload for `float`.
  inline void sger(order        o,
                   int          m,
                   int          n,
                   float        alpha,
                   float const* x,
                   int          incx,
                   float const* y,
                   int          incy,
                   float*       a,
                   int          lda)
  {
    detail::ger<float>(o, m, n, alpha, x, incx, y, incy, a, lda);
  }

  //! Overload for `double`.
  inline void dger(order         o,
                   int           m,
                   int           n,
                   double        alpha,
                   double const* x,
                   int           incx,
                   double const* y,
                   int           incy,
                   double*       a,
                   int           lda)
  {
    detail::ger<double>(o, m, n, alpha, x, incx, y, incy, a, lda);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_syr mbs::cblas::ssyr, mbs::cblas::dsyr
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::syr.
  //!
  //! `ssyr` and `dsyr` take the arguments of `cblas_ssyr` and `cblas_dsyr` and call mbs::syr on the
  //! views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_syr
  //! @{
  //! Overload for `float`.
  inline void ssyr(order o, uplo u, int n, float alpha, float const* x, int incx, float* a, int lda)
  {
    detail::syr<float>(o, u, n, alpha, x, incx, a, lda);
  }

  //! Overload for `double`.
  inline void
  dsyr(order o, uplo u, int n, double alpha, double const* x, int incx, double* a, int lda)
  {
    detail::syr<double>(o, u, n, alpha, x, incx, a, lda);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_spr mbs::cblas::sspr, mbs::cblas::dspr
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::spr.
  //!
  //! `sspr` and `dspr` take the arguments of `cblas_sspr` and `cblas_dspr` and call mbs::spr on the
  //! views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_spr
  //! @{
  //! Overload for `float`.
  inline void sspr(order o, uplo u, int n, float alpha, float const* x, int incx, float* ap)
  {
    detail::spr<float>(o, u, n, alpha, x, incx, ap);
  }

  //! Overload for `double`.
  inline void dspr(order o, uplo u, int n, double alpha, double const* x, int incx, double* ap)
  {
    detail::spr<double>(o, u, n, alpha, x, incx, ap);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_syr2 mbs::cblas::ssyr2, mbs::cblas::dsyr2
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::syr2.
  //!
  //! `ssyr2` and `dsyr2` take the arguments of `cblas_ssyr2` and `cblas_dsyr2` and call mbs::syr2
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_syr2
  //! @{
  //! Overload for `float`.
  inline void ssyr2(order        o,
                    uplo         u,
                    int          n,
                    float        alpha,
                    float const* x,
                    int          incx,
                    float const* y,
                    int          incy,
                    float*       a,
                    int          lda)
  {
    detail::syr2<float>(o, u, n, alpha, x, incx, y, incy, a, lda);
  }

  //! Overload for `double`.
  inline void dsyr2(order         o,
                    uplo          u,
                    int           n,
                    double        alpha,
                    double const* x,
                    int           incx,
                    double const* y,
                    int           incy,
                    double*       a,
                    int           lda)
  {
    detail::syr2<double>(o, u, n, alpha, x, incx, y, incy, a, lda);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_spr2 mbs::cblas::sspr2, mbs::cblas::dspr2
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::spr2.
  //!
  //! `sspr2` and `dspr2` take the arguments of `cblas_sspr2` and `cblas_dspr2` and call mbs::spr2
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_spr2
  //! @{
  //! Overload for `float`.
  inline void sspr2(order        o,
                    uplo         u,
                    int          n,
                    float        alpha,
                    float const* x,
                    int          incx,
                    float const* y,
                    int          incy,
                    float*       ap)
  {
    detail::spr2<float>(o, u, n, alpha, x, incx, y, incy, ap);
  }

  //! Overload for `double`.
  inline void dspr2(order         o,
                    uplo          u,
                    int           n,
                    double        alpha,
                    double const* x,
                    int           incx,
                    double const* y,
                    int           incy,
                    double*       ap)
  {
    detail::spr2<double>(o, u, n, alpha, x, incx, y, incy, ap);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_iamax mbs::cblas::isamax, mbs::cblas::idamax
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::iamax.
  //!
  //! `isamax` and `idamax` take the arguments of `cblas_isamax` and `cblas_idamax` and call
  //! mbs::iamax on the views these arguments describe.
  //!
  //! If `incx` is zero or negative, the result is zero.
  //================================================================================================
  //! @ingroup meatballs_cblas_iamax
  //! @{
  //! Overload for `float`.
  inline std::size_t isamax(int n, float const* x, int incx) noexcept
  {
    return detail::iamax<float>(n, x, incx);
  }

  //! Overload for `double`.
  inline std::size_t idamax(int n, double const* x, int incx) noexcept
  {
    return detail::iamax<double>(n, x, incx);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_dsdot mbs::cblas::dsdot
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::dsdot.
  //!
  //! `dsdot` takes the arguments of `cblas_dsdot` and calls mbs::dsdot on the views these arguments
  //! describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_dsdot
  //! @{
  //! Overload for vectors of `float`, with the sum accumulated in `double`.
  inline double dsdot(int n, float const* x, int incx, float const* y, int incy) noexcept
  {
    return mbs::dsdot(detail::vec(x, n, incx), detail::vec(y, n, incy));
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_gemm mbs::cblas::sgemm, mbs::cblas::dgemm
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::gemm.
  //!
  //! `sgemm` and `dgemm` take the arguments of `cblas_sgemm` and `cblas_dgemm` and call mbs::gemm
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_gemm
  //! @{
  //! Overload for `float`.
  inline void sgemm(order        o,
                    transpose    transa,
                    transpose    transb,
                    int          m,
                    int          n,
                    int          k,
                    float        alpha,
                    float const* a,
                    int          lda,
                    float const* b,
                    int          ldb,
                    float        beta,
                    float*       c,
                    int          ldc)
  {
    detail::gemm<float>(o, transa, transb, m, n, k, alpha, a, lda, b, ldb, beta, c, ldc);
  }

  //! Overload for `double`.
  inline void dgemm(order         o,
                    transpose     transa,
                    transpose     transb,
                    int           m,
                    int           n,
                    int           k,
                    double        alpha,
                    double const* a,
                    int           lda,
                    double const* b,
                    int           ldb,
                    double        beta,
                    double*       c,
                    int           ldc)
  {
    detail::gemm<double>(o, transa, transb, m, n, k, alpha, a, lda, b, ldb, beta, c, ldc);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_symm mbs::cblas::ssymm, mbs::cblas::dsymm
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::symm.
  //!
  //! `ssymm` and `dsymm` take the arguments of `cblas_ssymm` and `cblas_dsymm` and call mbs::symm
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_symm
  //! @{
  //! Overload for `float`.
  inline void ssymm(order        o,
                    side         s,
                    uplo         u,
                    int          m,
                    int          n,
                    float        alpha,
                    float const* a,
                    int          lda,
                    float const* b,
                    int          ldb,
                    float        beta,
                    float*       c,
                    int          ldc)
  {
    detail::symm<float>(o, s, u, m, n, alpha, a, lda, b, ldb, beta, c, ldc);
  }

  //! Overload for `double`.
  inline void dsymm(order         o,
                    side          s,
                    uplo          u,
                    int           m,
                    int           n,
                    double        alpha,
                    double const* a,
                    int           lda,
                    double const* b,
                    int           ldb,
                    double        beta,
                    double*       c,
                    int           ldc)
  {
    detail::symm<double>(o, s, u, m, n, alpha, a, lda, b, ldb, beta, c, ldc);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_syrk mbs::cblas::ssyrk, mbs::cblas::dsyrk
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::syrk.
  //!
  //! `ssyrk` and `dsyrk` take the arguments of `cblas_ssyrk` and `cblas_dsyrk` and call mbs::syrk
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_syrk
  //! @{
  //! Overload for `float`.
  inline void ssyrk(order        o,
                    uplo         u,
                    transpose    t,
                    int          n,
                    int          k,
                    float        alpha,
                    float const* a,
                    int          lda,
                    float        beta,
                    float*       c,
                    int          ldc)
  {
    detail::syrk<float>(o, u, t, n, k, alpha, a, lda, beta, c, ldc);
  }

  //! Overload for `double`.
  inline void dsyrk(order         o,
                    uplo          u,
                    transpose     t,
                    int           n,
                    int           k,
                    double        alpha,
                    double const* a,
                    int           lda,
                    double        beta,
                    double*       c,
                    int           ldc)
  {
    detail::syrk<double>(o, u, t, n, k, alpha, a, lda, beta, c, ldc);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_syr2k mbs::cblas::ssyr2k, mbs::cblas::dsyr2k
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::syr2k.
  //!
  //! `ssyr2k` and `dsyr2k` take the arguments of `cblas_ssyr2k` and `cblas_dsyr2k` and call
  //! mbs::syr2k on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_syr2k
  //! @{
  //! Overload for `float`.
  inline void ssyr2k(order        o,
                     uplo         u,
                     transpose    t,
                     int          n,
                     int          k,
                     float        alpha,
                     float const* a,
                     int          lda,
                     float const* b,
                     int          ldb,
                     float        beta,
                     float*       c,
                     int          ldc)
  {
    detail::syr2k<float>(o, u, t, n, k, alpha, a, lda, b, ldb, beta, c, ldc);
  }

  //! Overload for `double`.
  inline void dsyr2k(order         o,
                     uplo          u,
                     transpose     t,
                     int           n,
                     int           k,
                     double        alpha,
                     double const* a,
                     int           lda,
                     double const* b,
                     int           ldb,
                     double        beta,
                     double*       c,
                     int           ldc)
  {
    detail::syr2k<double>(o, u, t, n, k, alpha, a, lda, b, ldb, beta, c, ldc);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_trmm mbs::cblas::strmm, mbs::cblas::dtrmm
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::trmm.
  //!
  //! `strmm` and `dtrmm` take the arguments of `cblas_strmm` and `cblas_dtrmm` and call mbs::trmm
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_trmm
  //! @{
  //! Overload for `float`.
  inline void strmm(order        o,
                    side         s,
                    uplo         u,
                    transpose    t,
                    diag         d,
                    int          m,
                    int          n,
                    float        alpha,
                    float const* a,
                    int          lda,
                    float*       b,
                    int          ldb)
  {
    detail::triangular_mm<false, float>(o, s, u, t, d, m, n, alpha, a, lda, b, ldb);
  }

  //! Overload for `double`.
  inline void dtrmm(order         o,
                    side          s,
                    uplo          u,
                    transpose     t,
                    diag          d,
                    int           m,
                    int           n,
                    double        alpha,
                    double const* a,
                    int           lda,
                    double*       b,
                    int           ldb)
  {
    detail::triangular_mm<false, double>(o, s, u, t, d, m, n, alpha, a, lda, b, ldb);
  }
  //! @}

  //================================================================================================
  //! @defgroup meatballs_cblas_trsm mbs::cblas::strsm, mbs::cblas::dtrsm
  //! @ingroup meatballs_cblas
  //! @brief CBLAS form of mbs::trsm.
  //!
  //! `strsm` and `dtrsm` take the arguments of `cblas_strsm` and `cblas_dtrsm` and call mbs::trsm
  //! on the views these arguments describe.
  //================================================================================================
  //! @ingroup meatballs_cblas_trsm
  //! @{
  //! Overload for `float`.
  inline void strsm(order        o,
                    side         s,
                    uplo         u,
                    transpose    t,
                    diag         d,
                    int          m,
                    int          n,
                    float        alpha,
                    float const* a,
                    int          lda,
                    float*       b,
                    int          ldb)
  {
    detail::triangular_mm<true, float>(o, s, u, t, d, m, n, alpha, a, lda, b, ldb);
  }

  //! Overload for `double`.
  inline void dtrsm(order         o,
                    side          s,
                    uplo          u,
                    transpose     t,
                    diag          d,
                    int           m,
                    int           n,
                    double        alpha,
                    double const* a,
                    int           lda,
                    double*       b,
                    int           ldb)
  {
    detail::triangular_mm<true, double>(o, s, u, t, d, m, n, alpha, a, lda, b, ldb);
  }
  //! @}
}
