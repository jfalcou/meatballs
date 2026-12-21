//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
/*
  The CBLAS functions of <meatballs/cblas.h> and the Fortran symbols of the BLAS, which build views
  from their arguments and call the routines of mbs. A project compiles this file once, with its
  own flags.
*/
#include <meatballs/cblas.h>
#include <meatballs/level1.hpp>
#include <meatballs/level2.hpp>
#include <meatballs/level3.hpp>
#include <meatballs/views.hpp>

#include <algorithm>
#include <cstddef>
#include <span>

namespace mbs::c_library
{
  namespace
  {
    template<typename T> vector_view<T> vec(T* x, CBLAS_INT n, CBLAS_INT inc)
    {
      std::ptrdiff_t const sn = n > 0 ? n : 0;
      return vector_view<T>(inc < 0 && sn > 0 ? x + (sn - 1) * -std::ptrdiff_t(inc) : x, sn, inc);
    }

    layout lay(CBLAS_ORDER o)
    {
      MEATBALLS_ASSUME(o == CblasColMajor || o == CblasRowMajor);
      return o == CblasColMajor ? layout::col_major : layout::row_major;
    }

    bool transposed(CBLAS_TRANSPOSE t)
    {
      MEATBALLS_ASSUME(t == CblasNoTrans || t == CblasTrans || t == CblasConjTrans);
      return t != CblasNoTrans;
    }

    bool upper(CBLAS_UPLO u)
    {
      MEATBALLS_ASSUME(u == CblasUpper || u == CblasLower);
      return u == CblasUpper;
    }

    bool left(CBLAS_SIDE s)
    {
      MEATBALLS_ASSUME(s == CblasLeft || s == CblasRight);
      return s == CblasLeft;
    }

    bool unit(CBLAS_DIAG d)
    {
      MEATBALLS_ASSUME(d == CblasUnit || d == CblasNonUnit);
      return d == CblasUnit;
    }

    template<typename T> auto mat(CBLAS_ORDER o, T* a, CBLAS_INT m, CBLAS_INT n, CBLAS_INT lda)
    {
      MEATBALLS_ASSUME(lda >= std::max<CBLAS_INT>(1, o == CblasColMajor ? m : n));
      return matrix_view<T>(a, m, n, lay(o), lda);
    }

    template<typename T>
    auto
    band(CBLAS_ORDER o, T* a, CBLAS_INT m, CBLAS_INT n, CBLAS_INT kl, CBLAS_INT ku, CBLAS_INT lda)
    {
      if(lay(o) == layout::col_major)
        return mbs::band(matrix_view<T>(a, kl + ku + 1, n, layout::col_major, lda), m, n, kl, ku);
      auto const s = matrix_view<T>(a, m, kl + ku + 1, layout::row_major, lda);
      return mbs::transpose(mbs::band(mbs::transpose(s), n, m, ku, kl));
    }

    template<typename T>
    auto half_band(CBLAS_ORDER o, CBLAS_UPLO u, T* a, CBLAS_INT n, CBLAS_INT k, CBLAS_INT lda)
    {
      return band(o, a, n, n, upper(u) ? 0 : k, upper(u) ? k : 0, lda);
    }

    template<typename S, typename F> void part(CBLAS_UPLO u, S const& s, F&& f)
    {
      if(upper(u)) f(mbs::upper(s));
      else f(mbs::lower(s));
    }

    template<typename S, typename F>
    void tri(CBLAS_UPLO u, CBLAS_TRANSPOSE t, CBLAS_DIAG d, S const& s, F&& f)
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
             if(unit(d)) g(mbs::unit_diagonal(p));
             else g(p);
           });
    }

    template<typename T> void rotg(T* a, T* b, T* c, T* s) { mbs::rotg(*a, *b, *c, *s); }
    template<typename T> void rotmg(T* d1, T* d2, T* x1, T y1, T* p)
    {
      mbs::rotmg(*d1, *d2, *x1, y1, std::span<T, 5>(p, 5));
    }
    template<typename T> void rot(CBLAS_INT n, T* x, CBLAS_INT ix, T* y, CBLAS_INT iy, T c, T s)
    {
      mbs::rot(vec(x, n, ix), vec(y, n, iy), c, s);
    }
    template<typename T> void rotm(CBLAS_INT n, T* x, CBLAS_INT ix, T* y, CBLAS_INT iy, T const* p)
    {
      mbs::rotm(vec(x, n, ix), vec(y, n, iy), std::span<T const, 5>(p, 5));
    }
    template<typename T> void swap(CBLAS_INT n, T* x, CBLAS_INT ix, T* y, CBLAS_INT iy)
    {
      mbs::swap(vec(x, n, ix), vec(y, n, iy));
    }
    template<typename T> void scal(CBLAS_INT n, T alpha, T* x, CBLAS_INT ix)
    {
      if(ix > 0) mbs::scal(alpha, vec(x, n, ix));
    }
    template<typename T> void copy(CBLAS_INT n, T const* x, CBLAS_INT ix, T* y, CBLAS_INT iy)
    {
      mbs::copy(vec(x, n, ix), vec(y, n, iy));
    }
    template<typename T>
    void axpy(CBLAS_INT n, T alpha, T const* x, CBLAS_INT ix, T* y, CBLAS_INT iy)
    {
      mbs::axpy(alpha, vec(x, n, ix), vec(y, n, iy));
    }
    template<typename T> T dot(CBLAS_INT n, T const* x, CBLAS_INT ix, T const* y, CBLAS_INT iy)
    {
      return mbs::dot(vec(x, n, ix), vec(y, n, iy));
    }
    template<typename T> T nrm2(CBLAS_INT n, T const* x, CBLAS_INT ix)
    {
      return mbs::nrm2(vec(x, n, ix));
    }
    template<typename T> T asum(CBLAS_INT n, T const* x, CBLAS_INT ix)
    {
      return ix > 0 ? mbs::asum(vec(x, n, ix)) : T(0);
    }
    template<typename T> std::size_t iamax(CBLAS_INT n, T const* x, CBLAS_INT ix)
    {
      return ix > 0 ? static_cast<std::size_t>(mbs::iamax(vec(x, n, ix))) : 0;
    }

    template<typename T>
    void gemv(CBLAS_ORDER     o,
              CBLAS_TRANSPOSE t,
              CBLAS_INT       m,
              CBLAS_INT       n,
              T               alpha,
              T const*        a,
              CBLAS_INT       lda,
              T const*        x,
              CBLAS_INT       ix,
              T               beta,
              T*              y,
              CBLAS_INT       iy)
    {
      auto const      A  = mat(o, a, m, n, lda);
      CBLAS_INT const nx = transposed(t) ? m : n;
      CBLAS_INT const ny = transposed(t) ? n : m;
      if(transposed(t)) mbs::gemv(alpha, mbs::transpose(A), vec(x, nx, ix), beta, vec(y, ny, iy));
      else mbs::gemv(alpha, A, vec(x, nx, ix), beta, vec(y, ny, iy));
    }
    template<typename T>
    void gbmv(CBLAS_ORDER     o,
              CBLAS_TRANSPOSE t,
              CBLAS_INT       m,
              CBLAS_INT       n,
              CBLAS_INT       kl,
              CBLAS_INT       ku,
              T               alpha,
              T const*        a,
              CBLAS_INT       lda,
              T const*        x,
              CBLAS_INT       ix,
              T               beta,
              T*              y,
              CBLAS_INT       iy)
    {
      auto const      B  = band(o, a, m, n, kl, ku, lda);
      CBLAS_INT const nx = transposed(t) ? m : n;
      CBLAS_INT const ny = transposed(t) ? n : m;
      if(transposed(t)) mbs::gbmv(alpha, mbs::transpose(B), vec(x, nx, ix), beta, vec(y, ny, iy));
      else mbs::gbmv(alpha, B, vec(x, nx, ix), beta, vec(y, ny, iy));
    }
    template<typename T>
    void symv(CBLAS_ORDER o,
              CBLAS_UPLO  u,
              CBLAS_INT   n,
              T           alpha,
              T const*    a,
              CBLAS_INT   lda,
              T const*    x,
              CBLAS_INT   ix,
              T           beta,
              T*          y,
              CBLAS_INT   iy)
    {
      part(u,
           mat(o, a, n, n, lda),
           [ & ](auto A) { mbs::symv(alpha, A, vec(x, n, ix), beta, vec(y, n, iy)); });
    }
    template<typename T>
    void sbmv(CBLAS_ORDER o,
              CBLAS_UPLO  u,
              CBLAS_INT   n,
              CBLAS_INT   k,
              T           alpha,
              T const*    a,
              CBLAS_INT   lda,
              T const*    x,
              CBLAS_INT   ix,
              T           beta,
              T*          y,
              CBLAS_INT   iy)
    {
      auto const B = half_band(o, u, a, n, k, lda);
      part(u, B, [ & ](auto A) { mbs::sbmv(alpha, A, vec(x, n, ix), beta, vec(y, n, iy)); });
    }
    template<typename T>
    void spmv(CBLAS_ORDER o,
              CBLAS_UPLO  u,
              CBLAS_INT   n,
              T           alpha,
              T const*    ap,
              T const*    x,
              CBLAS_INT   ix,
              T           beta,
              T*          y,
              CBLAS_INT   iy)
    {
      part(u,
           packed(ap, n, lay(o)),
           [ & ](auto A) { mbs::spmv(alpha, A, vec(x, n, ix), beta, vec(y, n, iy)); });
    }
    template<typename T>
    void trmv(CBLAS_ORDER     o,
              CBLAS_UPLO      u,
              CBLAS_TRANSPOSE t,
              CBLAS_DIAG      d,
              CBLAS_INT       n,
              T const*        a,
              CBLAS_INT       lda,
              T*              x,
              CBLAS_INT       ix)
    {
      tri(u, t, d, mat(o, a, n, n, lda), [ & ](auto A) { mbs::trmv(A, vec(x, n, ix)); });
    }
    template<typename T>
    void tbmv(CBLAS_ORDER     o,
              CBLAS_UPLO      u,
              CBLAS_TRANSPOSE t,
              CBLAS_DIAG      d,
              CBLAS_INT       n,
              CBLAS_INT       k,
              T const*        a,
              CBLAS_INT       lda,
              T*              x,
              CBLAS_INT       ix)
    {
      auto const B = half_band(o, u, a, n, k, lda);
      tri(u, t, d, B, [ & ](auto A) { mbs::tbmv(A, vec(x, n, ix)); });
    }
    template<typename T>
    void tpmv(CBLAS_ORDER     o,
              CBLAS_UPLO      u,
              CBLAS_TRANSPOSE t,
              CBLAS_DIAG      d,
              CBLAS_INT       n,
              T const*        ap,
              T*              x,
              CBLAS_INT       ix)
    {
      tri(u, t, d, packed(ap, n, lay(o)), [ & ](auto A) { mbs::tpmv(A, vec(x, n, ix)); });
    }
    template<typename T>
    void trsv(CBLAS_ORDER     o,
              CBLAS_UPLO      u,
              CBLAS_TRANSPOSE t,
              CBLAS_DIAG      d,
              CBLAS_INT       n,
              T const*        a,
              CBLAS_INT       lda,
              T*              x,
              CBLAS_INT       ix)
    {
      tri(u, t, d, mat(o, a, n, n, lda), [ & ](auto A) { mbs::trsv(A, vec(x, n, ix)); });
    }

    template<typename T>
    auto operand(CBLAS_ORDER o, CBLAS_TRANSPOSE t, T* a, CBLAS_INT m, CBLAS_INT n, CBLAS_INT lda)
    {
      return transposed(t) ? mbs::transpose(mat(o, a, n, m, lda)) : mat(o, a, m, n, lda);
    }

    template<typename T>
    void gemm(CBLAS_ORDER     o,
              CBLAS_TRANSPOSE ta,
              CBLAS_TRANSPOSE tb,
              CBLAS_INT       m,
              CBLAS_INT       n,
              CBLAS_INT       k,
              T               alpha,
              T const*        a,
              CBLAS_INT       lda,
              T const*        b,
              CBLAS_INT       ldb,
              T               beta,
              T*              c,
              CBLAS_INT       ldc)
    {
      mbs::gemm(alpha,
                operand(o, ta, a, m, k, lda),
                operand(o, tb, b, k, n, ldb),
                beta,
                mat(o, c, m, n, ldc));
    }

    template<typename T>
    void symm(CBLAS_ORDER o,
              CBLAS_SIDE  sd,
              CBLAS_UPLO  u,
              CBLAS_INT   m,
              CBLAS_INT   n,
              T           alpha,
              T const*    a,
              CBLAS_INT   lda,
              T const*    b,
              CBLAS_INT   ldb,
              T           beta,
              T*          c,
              CBLAS_INT   ldc)
    {
      CBLAS_INT const na = left(sd) ? m : n;
      auto const      B  = mat(o, b, m, n, ldb);
      auto const      C  = mat(o, c, m, n, ldc);
      part(u,
           mat(o, a, na, na, lda),
           [ & ](auto A)
           {
             if(left(sd)) mbs::symm(alpha, A, B, beta, C);
             else mbs::symm(alpha, B, A, beta, C);
           });
    }

    template<typename T>
    void syrk(CBLAS_ORDER     o,
              CBLAS_UPLO      u,
              CBLAS_TRANSPOSE t,
              CBLAS_INT       n,
              CBLAS_INT       k,
              T               alpha,
              T const*        a,
              CBLAS_INT       lda,
              T               beta,
              T*              c,
              CBLAS_INT       ldc)
    {
      auto const A = operand(o, t, a, n, k, lda);
      part(u, mat(o, c, n, n, ldc), [ & ](auto C) { mbs::syrk(alpha, A, beta, C); });
    }

    template<typename T>
    void syr2k(CBLAS_ORDER     o,
               CBLAS_UPLO      u,
               CBLAS_TRANSPOSE t,
               CBLAS_INT       n,
               CBLAS_INT       k,
               T               alpha,
               T const*        a,
               CBLAS_INT       lda,
               T const*        b,
               CBLAS_INT       ldb,
               T               beta,
               T*              c,
               CBLAS_INT       ldc)
    {
      auto const A = operand(o, t, a, n, k, lda);
      auto const B = operand(o, t, b, n, k, ldb);
      part(u, mat(o, c, n, n, ldc), [ & ](auto C) { mbs::syr2k(alpha, A, B, beta, C); });
    }

    template<bool Solve, typename T>
    void triangular_mm(CBLAS_ORDER     o,
                       CBLAS_SIDE      sd,
                       CBLAS_UPLO      u,
                       CBLAS_TRANSPOSE t,
                       CBLAS_DIAG      d,
                       CBLAS_INT       m,
                       CBLAS_INT       n,
                       T               alpha,
                       T const*        a,
                       CBLAS_INT       lda,
                       T*              b,
                       CBLAS_INT       ldb)
    {
      CBLAS_INT const na = left(sd) ? m : n;
      auto const      B  = mat(o, b, m, n, ldb);
      tri(u,
          t,
          d,
          mat(o, a, na, na, lda),
          [ & ](auto A)
          {
            if constexpr(Solve)
            {
              if(left(sd)) mbs::trsm(alpha, A, B);
              else mbs::trsm(alpha, B, A);
            }
            else
            {
              if(left(sd)) mbs::trmm(alpha, A, B);
              else mbs::trmm(alpha, B, A);
            }
          });
    }
    template<typename T>
    void tbsv(CBLAS_ORDER     o,
              CBLAS_UPLO      u,
              CBLAS_TRANSPOSE t,
              CBLAS_DIAG      d,
              CBLAS_INT       n,
              CBLAS_INT       k,
              T const*        a,
              CBLAS_INT       lda,
              T*              x,
              CBLAS_INT       ix)
    {
      auto const B = half_band(o, u, a, n, k, lda);
      tri(u, t, d, B, [ & ](auto A) { mbs::tbsv(A, vec(x, n, ix)); });
    }
    template<typename T>
    void tpsv(CBLAS_ORDER     o,
              CBLAS_UPLO      u,
              CBLAS_TRANSPOSE t,
              CBLAS_DIAG      d,
              CBLAS_INT       n,
              T const*        ap,
              T*              x,
              CBLAS_INT       ix)
    {
      tri(u, t, d, packed(ap, n, lay(o)), [ & ](auto A) { mbs::tpsv(A, vec(x, n, ix)); });
    }
    template<typename T>
    void ger(CBLAS_ORDER o,
             CBLAS_INT   m,
             CBLAS_INT   n,
             T           alpha,
             T const*    x,
             CBLAS_INT   ix,
             T const*    y,
             CBLAS_INT   iy,
             T*          a,
             CBLAS_INT   lda)
    {
      mbs::ger(alpha, vec(x, m, ix), vec(y, n, iy), mat(o, a, m, n, lda));
    }
    template<typename T>
    void syr(CBLAS_ORDER o,
             CBLAS_UPLO  u,
             CBLAS_INT   n,
             T           alpha,
             T const*    x,
             CBLAS_INT   ix,
             T*          a,
             CBLAS_INT   lda)
    {
      part(u, mat(o, a, n, n, lda), [ & ](auto A) { mbs::syr(alpha, vec(x, n, ix), A); });
    }
    template<typename T>
    void spr(CBLAS_ORDER o, CBLAS_UPLO u, CBLAS_INT n, T alpha, T const* x, CBLAS_INT ix, T* ap)
    {
      part(u, packed(ap, n, lay(o)), [ & ](auto A) { mbs::spr(alpha, vec(x, n, ix), A); });
    }
    template<typename T>
    void syr2(CBLAS_ORDER o,
              CBLAS_UPLO  u,
              CBLAS_INT   n,
              T           alpha,
              T const*    x,
              CBLAS_INT   ix,
              T const*    y,
              CBLAS_INT   iy,
              T*          a,
              CBLAS_INT   lda)
    {
      part(u,
           mat(o, a, n, n, lda),
           [ & ](auto A) { mbs::syr2(alpha, vec(x, n, ix), vec(y, n, iy), A); });
    }
    template<typename T>
    void spr2(CBLAS_ORDER o,
              CBLAS_UPLO  u,
              CBLAS_INT   n,
              T           alpha,
              T const*    x,
              CBLAS_INT   ix,
              T const*    y,
              CBLAS_INT   iy,
              T*          ap)
    {
      part(u,
           packed(ap, n, lay(o)),
           [ & ](auto A) { mbs::spr2(alpha, vec(x, n, ix), vec(y, n, iy), A); });
    }

    double dsdot(CBLAS_INT n, float const* x, CBLAS_INT ix, float const* y, CBLAS_INT iy)
    {
      return mbs::dsdot(vec(x, n, ix), vec(y, n, iy));
    }

    CBLAS_TRANSPOSE transpose_of(char const* c)
    {
      switch(*c)
      {
      case 'N':
      case 'n': return CblasNoTrans;
      case 'T':
      case 't': return CblasTrans;
      case 'C':
      case 'c': return CblasConjTrans;
      default: return CBLAS_TRANSPOSE(0);
      }
    }

    CBLAS_UPLO uplo_of(char const* c)
    {
      switch(*c)
      {
      case 'U':
      case 'u': return CblasUpper;
      case 'L':
      case 'l': return CblasLower;
      default: return CBLAS_UPLO(0);
      }
    }

    CBLAS_DIAG diag_of(char const* c)
    {
      switch(*c)
      {
      case 'N':
      case 'n': return CblasNonUnit;
      case 'U':
      case 'u': return CblasUnit;
      default: return CBLAS_DIAG(0);
      }
    }

    CBLAS_SIDE side_of(char const* c)
    {
      switch(*c)
      {
      case 'L':
      case 'l': return CblasLeft;
      case 'R':
      case 'r': return CblasRight;
      default: return CBLAS_SIDE(0);
      }
    }
  }
}

void cblas_srotg(float* a, float* b, float* c, float* s)
{
  mbs::c_library::rotg<float>(a, b, c, s);
}

void cblas_drotg(double* a, double* b, double* c, double* s)
{
  mbs::c_library::rotg<double>(a, b, c, s);
}

void cblas_srotmg(float* d1, float* d2, float* x1, float y1, float* param)
{
  mbs::c_library::rotmg<float>(d1, d2, x1, y1, param);
}

void cblas_drotmg(double* d1, double* d2, double* x1, double y1, double* param)
{
  mbs::c_library::rotmg<double>(d1, d2, x1, y1, param);
}

void cblas_srot(CBLAS_INT n, float* x, CBLAS_INT incx, float* y, CBLAS_INT incy, float c, float s)
{
  mbs::c_library::rot<float>(n, x, incx, y, incy, c, s);
}

void cblas_drot(CBLAS_INT n,
                double*   x,
                CBLAS_INT incx,
                double*   y,
                CBLAS_INT incy,
                double    c,
                double    s)
{
  mbs::c_library::rot<double>(n, x, incx, y, incy, c, s);
}

void cblas_srotm(CBLAS_INT    n,
                 float*       x,
                 CBLAS_INT    incx,
                 float*       y,
                 CBLAS_INT    incy,
                 float const* param)
{
  mbs::c_library::rotm<float>(n, x, incx, y, incy, param);
}

void cblas_drotm(CBLAS_INT     n,
                 double*       x,
                 CBLAS_INT     incx,
                 double*       y,
                 CBLAS_INT     incy,
                 double const* param)
{
  mbs::c_library::rotm<double>(n, x, incx, y, incy, param);
}

void cblas_sswap(CBLAS_INT n, float* x, CBLAS_INT incx, float* y, CBLAS_INT incy)
{
  mbs::c_library::swap<float>(n, x, incx, y, incy);
}

void cblas_dswap(CBLAS_INT n, double* x, CBLAS_INT incx, double* y, CBLAS_INT incy)
{
  mbs::c_library::swap<double>(n, x, incx, y, incy);
}

void cblas_sscal(CBLAS_INT n, float alpha, float* x, CBLAS_INT incx)
{
  mbs::c_library::scal<float>(n, alpha, x, incx);
}

void cblas_dscal(CBLAS_INT n, double alpha, double* x, CBLAS_INT incx)
{
  mbs::c_library::scal<double>(n, alpha, x, incx);
}

void cblas_scopy(CBLAS_INT n, float const* x, CBLAS_INT incx, float* y, CBLAS_INT incy)
{
  mbs::c_library::copy<float>(n, x, incx, y, incy);
}

void cblas_dcopy(CBLAS_INT n, double const* x, CBLAS_INT incx, double* y, CBLAS_INT incy)
{
  mbs::c_library::copy<double>(n, x, incx, y, incy);
}

void cblas_saxpy(CBLAS_INT n, float alpha, float const* x, CBLAS_INT incx, float* y, CBLAS_INT incy)
{
  mbs::c_library::axpy<float>(n, alpha, x, incx, y, incy);
}

void cblas_daxpy(CBLAS_INT     n,
                 double        alpha,
                 double const* x,
                 CBLAS_INT     incx,
                 double*       y,
                 CBLAS_INT     incy)
{
  mbs::c_library::axpy<double>(n, alpha, x, incx, y, incy);
}

float cblas_sdot(CBLAS_INT n, float const* x, CBLAS_INT incx, float const* y, CBLAS_INT incy)
{
  return mbs::c_library::dot<float>(n, x, incx, y, incy);
}

double cblas_ddot(CBLAS_INT n, double const* x, CBLAS_INT incx, double const* y, CBLAS_INT incy)
{
  return mbs::c_library::dot<double>(n, x, incx, y, incy);
}

float cblas_snrm2(CBLAS_INT n, float const* x, CBLAS_INT incx)
{
  return mbs::c_library::nrm2<float>(n, x, incx);
}

double cblas_dnrm2(CBLAS_INT n, double const* x, CBLAS_INT incx)
{
  return mbs::c_library::nrm2<double>(n, x, incx);
}

float cblas_sasum(CBLAS_INT n, float const* x, CBLAS_INT incx)
{
  return mbs::c_library::asum<float>(n, x, incx);
}

double cblas_dasum(CBLAS_INT n, double const* x, CBLAS_INT incx)
{
  return mbs::c_library::asum<double>(n, x, incx);
}

void cblas_sgemv(CBLAS_ORDER     layout,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_INT       m,
                 CBLAS_INT       n,
                 float           alpha,
                 float const*    a,
                 CBLAS_INT       lda,
                 float const*    x,
                 CBLAS_INT       incx,
                 float           beta,
                 float*          y,
                 CBLAS_INT       incy)
{
  mbs::c_library::gemv<float>(layout, trans, m, n, alpha, a, lda, x, incx, beta, y, incy);
}

void cblas_dgemv(CBLAS_ORDER     layout,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_INT       m,
                 CBLAS_INT       n,
                 double          alpha,
                 double const*   a,
                 CBLAS_INT       lda,
                 double const*   x,
                 CBLAS_INT       incx,
                 double          beta,
                 double*         y,
                 CBLAS_INT       incy)
{
  mbs::c_library::gemv<double>(layout, trans, m, n, alpha, a, lda, x, incx, beta, y, incy);
}

void cblas_sgbmv(CBLAS_ORDER     layout,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_INT       m,
                 CBLAS_INT       n,
                 CBLAS_INT       kl,
                 CBLAS_INT       ku,
                 float           alpha,
                 float const*    a,
                 CBLAS_INT       lda,
                 float const*    x,
                 CBLAS_INT       incx,
                 float           beta,
                 float*          y,
                 CBLAS_INT       incy)
{
  mbs::c_library::gbmv<float>(layout, trans, m, n, kl, ku, alpha, a, lda, x, incx, beta, y, incy);
}

void cblas_dgbmv(CBLAS_ORDER     layout,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_INT       m,
                 CBLAS_INT       n,
                 CBLAS_INT       kl,
                 CBLAS_INT       ku,
                 double          alpha,
                 double const*   a,
                 CBLAS_INT       lda,
                 double const*   x,
                 CBLAS_INT       incx,
                 double          beta,
                 double*         y,
                 CBLAS_INT       incy)
{
  mbs::c_library::gbmv<double>(layout, trans, m, n, kl, ku, alpha, a, lda, x, incx, beta, y, incy);
}

void cblas_ssymv(CBLAS_ORDER  layout,
                 CBLAS_UPLO   uplo,
                 CBLAS_INT    n,
                 float        alpha,
                 float const* a,
                 CBLAS_INT    lda,
                 float const* x,
                 CBLAS_INT    incx,
                 float        beta,
                 float*       y,
                 CBLAS_INT    incy)
{
  mbs::c_library::symv<float>(layout, uplo, n, alpha, a, lda, x, incx, beta, y, incy);
}

void cblas_dsymv(CBLAS_ORDER   layout,
                 CBLAS_UPLO    uplo,
                 CBLAS_INT     n,
                 double        alpha,
                 double const* a,
                 CBLAS_INT     lda,
                 double const* x,
                 CBLAS_INT     incx,
                 double        beta,
                 double*       y,
                 CBLAS_INT     incy)
{
  mbs::c_library::symv<double>(layout, uplo, n, alpha, a, lda, x, incx, beta, y, incy);
}

void cblas_ssbmv(CBLAS_ORDER  layout,
                 CBLAS_UPLO   uplo,
                 CBLAS_INT    n,
                 CBLAS_INT    k,
                 float        alpha,
                 float const* a,
                 CBLAS_INT    lda,
                 float const* x,
                 CBLAS_INT    incx,
                 float        beta,
                 float*       y,
                 CBLAS_INT    incy)
{
  mbs::c_library::sbmv<float>(layout, uplo, n, k, alpha, a, lda, x, incx, beta, y, incy);
}

void cblas_dsbmv(CBLAS_ORDER   layout,
                 CBLAS_UPLO    uplo,
                 CBLAS_INT     n,
                 CBLAS_INT     k,
                 double        alpha,
                 double const* a,
                 CBLAS_INT     lda,
                 double const* x,
                 CBLAS_INT     incx,
                 double        beta,
                 double*       y,
                 CBLAS_INT     incy)
{
  mbs::c_library::sbmv<double>(layout, uplo, n, k, alpha, a, lda, x, incx, beta, y, incy);
}

void cblas_sspmv(CBLAS_ORDER  layout,
                 CBLAS_UPLO   uplo,
                 CBLAS_INT    n,
                 float        alpha,
                 float const* ap,
                 float const* x,
                 CBLAS_INT    incx,
                 float        beta,
                 float*       y,
                 CBLAS_INT    incy)
{
  mbs::c_library::spmv<float>(layout, uplo, n, alpha, ap, x, incx, beta, y, incy);
}

void cblas_dspmv(CBLAS_ORDER   layout,
                 CBLAS_UPLO    uplo,
                 CBLAS_INT     n,
                 double        alpha,
                 double const* ap,
                 double const* x,
                 CBLAS_INT     incx,
                 double        beta,
                 double*       y,
                 CBLAS_INT     incy)
{
  mbs::c_library::spmv<double>(layout, uplo, n, alpha, ap, x, incx, beta, y, incy);
}

void cblas_strmv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 float const*    a,
                 CBLAS_INT       lda,
                 float*          x,
                 CBLAS_INT       incx)
{
  mbs::c_library::trmv<float>(layout, uplo, trans, diag, n, a, lda, x, incx);
}

void cblas_dtrmv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 double const*   a,
                 CBLAS_INT       lda,
                 double*         x,
                 CBLAS_INT       incx)
{
  mbs::c_library::trmv<double>(layout, uplo, trans, diag, n, a, lda, x, incx);
}

void cblas_stbmv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 CBLAS_INT       k,
                 float const*    a,
                 CBLAS_INT       lda,
                 float*          x,
                 CBLAS_INT       incx)
{
  mbs::c_library::tbmv<float>(layout, uplo, trans, diag, n, k, a, lda, x, incx);
}

void cblas_dtbmv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 CBLAS_INT       k,
                 double const*   a,
                 CBLAS_INT       lda,
                 double*         x,
                 CBLAS_INT       incx)
{
  mbs::c_library::tbmv<double>(layout, uplo, trans, diag, n, k, a, lda, x, incx);
}

void cblas_stpmv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 float const*    ap,
                 float*          x,
                 CBLAS_INT       incx)
{
  mbs::c_library::tpmv<float>(layout, uplo, trans, diag, n, ap, x, incx);
}

void cblas_dtpmv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 double const*   ap,
                 double*         x,
                 CBLAS_INT       incx)
{
  mbs::c_library::tpmv<double>(layout, uplo, trans, diag, n, ap, x, incx);
}

void cblas_strsv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 float const*    a,
                 CBLAS_INT       lda,
                 float*          x,
                 CBLAS_INT       incx)
{
  mbs::c_library::trsv<float>(layout, uplo, trans, diag, n, a, lda, x, incx);
}

void cblas_dtrsv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 double const*   a,
                 CBLAS_INT       lda,
                 double*         x,
                 CBLAS_INT       incx)
{
  mbs::c_library::trsv<double>(layout, uplo, trans, diag, n, a, lda, x, incx);
}

void cblas_stbsv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 CBLAS_INT       k,
                 float const*    a,
                 CBLAS_INT       lda,
                 float*          x,
                 CBLAS_INT       incx)
{
  mbs::c_library::tbsv<float>(layout, uplo, trans, diag, n, k, a, lda, x, incx);
}

void cblas_dtbsv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 CBLAS_INT       k,
                 double const*   a,
                 CBLAS_INT       lda,
                 double*         x,
                 CBLAS_INT       incx)
{
  mbs::c_library::tbsv<double>(layout, uplo, trans, diag, n, k, a, lda, x, incx);
}

void cblas_stpsv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 float const*    ap,
                 float*          x,
                 CBLAS_INT       incx)
{
  mbs::c_library::tpsv<float>(layout, uplo, trans, diag, n, ap, x, incx);
}

void cblas_dtpsv(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       n,
                 double const*   ap,
                 double*         x,
                 CBLAS_INT       incx)
{
  mbs::c_library::tpsv<double>(layout, uplo, trans, diag, n, ap, x, incx);
}

void cblas_sger(CBLAS_ORDER  layout,
                CBLAS_INT    m,
                CBLAS_INT    n,
                float        alpha,
                float const* x,
                CBLAS_INT    incx,
                float const* y,
                CBLAS_INT    incy,
                float*       a,
                CBLAS_INT    lda)
{
  mbs::c_library::ger<float>(layout, m, n, alpha, x, incx, y, incy, a, lda);
}

void cblas_dger(CBLAS_ORDER   layout,
                CBLAS_INT     m,
                CBLAS_INT     n,
                double        alpha,
                double const* x,
                CBLAS_INT     incx,
                double const* y,
                CBLAS_INT     incy,
                double*       a,
                CBLAS_INT     lda)
{
  mbs::c_library::ger<double>(layout, m, n, alpha, x, incx, y, incy, a, lda);
}

void cblas_ssyr(CBLAS_ORDER  layout,
                CBLAS_UPLO   uplo,
                CBLAS_INT    n,
                float        alpha,
                float const* x,
                CBLAS_INT    incx,
                float*       a,
                CBLAS_INT    lda)
{
  mbs::c_library::syr<float>(layout, uplo, n, alpha, x, incx, a, lda);
}

void cblas_dsyr(CBLAS_ORDER   layout,
                CBLAS_UPLO    uplo,
                CBLAS_INT     n,
                double        alpha,
                double const* x,
                CBLAS_INT     incx,
                double*       a,
                CBLAS_INT     lda)
{
  mbs::c_library::syr<double>(layout, uplo, n, alpha, x, incx, a, lda);
}

void cblas_sspr(CBLAS_ORDER  layout,
                CBLAS_UPLO   uplo,
                CBLAS_INT    n,
                float        alpha,
                float const* x,
                CBLAS_INT    incx,
                float*       ap)
{
  mbs::c_library::spr<float>(layout, uplo, n, alpha, x, incx, ap);
}

void cblas_dspr(CBLAS_ORDER   layout,
                CBLAS_UPLO    uplo,
                CBLAS_INT     n,
                double        alpha,
                double const* x,
                CBLAS_INT     incx,
                double*       ap)
{
  mbs::c_library::spr<double>(layout, uplo, n, alpha, x, incx, ap);
}

void cblas_ssyr2(CBLAS_ORDER  layout,
                 CBLAS_UPLO   uplo,
                 CBLAS_INT    n,
                 float        alpha,
                 float const* x,
                 CBLAS_INT    incx,
                 float const* y,
                 CBLAS_INT    incy,
                 float*       a,
                 CBLAS_INT    lda)
{
  mbs::c_library::syr2<float>(layout, uplo, n, alpha, x, incx, y, incy, a, lda);
}

void cblas_dsyr2(CBLAS_ORDER   layout,
                 CBLAS_UPLO    uplo,
                 CBLAS_INT     n,
                 double        alpha,
                 double const* x,
                 CBLAS_INT     incx,
                 double const* y,
                 CBLAS_INT     incy,
                 double*       a,
                 CBLAS_INT     lda)
{
  mbs::c_library::syr2<double>(layout, uplo, n, alpha, x, incx, y, incy, a, lda);
}

void cblas_sspr2(CBLAS_ORDER  layout,
                 CBLAS_UPLO   uplo,
                 CBLAS_INT    n,
                 float        alpha,
                 float const* x,
                 CBLAS_INT    incx,
                 float const* y,
                 CBLAS_INT    incy,
                 float*       ap)
{
  mbs::c_library::spr2<float>(layout, uplo, n, alpha, x, incx, y, incy, ap);
}

void cblas_dspr2(CBLAS_ORDER   layout,
                 CBLAS_UPLO    uplo,
                 CBLAS_INT     n,
                 double        alpha,
                 double const* x,
                 CBLAS_INT     incx,
                 double const* y,
                 CBLAS_INT     incy,
                 double*       ap)
{
  mbs::c_library::spr2<double>(layout, uplo, n, alpha, x, incx, y, incy, ap);
}

CBLAS_INDEX cblas_isamax(CBLAS_INT n, float const* x, CBLAS_INT incx)
{
  return mbs::c_library::iamax<float>(n, x, incx);
}

CBLAS_INDEX cblas_idamax(CBLAS_INT n, double const* x, CBLAS_INT incx)
{
  return mbs::c_library::iamax<double>(n, x, incx);
}

double cblas_dsdot(CBLAS_INT n, float const* x, CBLAS_INT incx, float const* y, CBLAS_INT incy)
{
  return mbs::c_library::dsdot(n, x, incx, y, incy);
}

void cblas_sgemm(CBLAS_ORDER     layout,
                 CBLAS_TRANSPOSE transa,
                 CBLAS_TRANSPOSE transb,
                 CBLAS_INT       m,
                 CBLAS_INT       n,
                 CBLAS_INT       k,
                 float           alpha,
                 float const*    a,
                 CBLAS_INT       lda,
                 float const*    b,
                 CBLAS_INT       ldb,
                 float           beta,
                 float*          c,
                 CBLAS_INT       ldc)
{
  mbs::c_library::gemm<float>(layout, transa, transb, m, n, k, alpha, a, lda, b, ldb, beta, c, ldc);
}

void cblas_dgemm(CBLAS_ORDER     layout,
                 CBLAS_TRANSPOSE transa,
                 CBLAS_TRANSPOSE transb,
                 CBLAS_INT       m,
                 CBLAS_INT       n,
                 CBLAS_INT       k,
                 double          alpha,
                 double const*   a,
                 CBLAS_INT       lda,
                 double const*   b,
                 CBLAS_INT       ldb,
                 double          beta,
                 double*         c,
                 CBLAS_INT       ldc)
{
  mbs::c_library::gemm<double>(
      layout, transa, transb, m, n, k, alpha, a, lda, b, ldb, beta, c, ldc);
}

void cblas_ssymm(CBLAS_ORDER  layout,
                 CBLAS_SIDE   side,
                 CBLAS_UPLO   uplo,
                 CBLAS_INT    m,
                 CBLAS_INT    n,
                 float        alpha,
                 float const* a,
                 CBLAS_INT    lda,
                 float const* b,
                 CBLAS_INT    ldb,
                 float        beta,
                 float*       c,
                 CBLAS_INT    ldc)
{
  mbs::c_library::symm<float>(layout, side, uplo, m, n, alpha, a, lda, b, ldb, beta, c, ldc);
}

void cblas_dsymm(CBLAS_ORDER   layout,
                 CBLAS_SIDE    side,
                 CBLAS_UPLO    uplo,
                 CBLAS_INT     m,
                 CBLAS_INT     n,
                 double        alpha,
                 double const* a,
                 CBLAS_INT     lda,
                 double const* b,
                 CBLAS_INT     ldb,
                 double        beta,
                 double*       c,
                 CBLAS_INT     ldc)
{
  mbs::c_library::symm<double>(layout, side, uplo, m, n, alpha, a, lda, b, ldb, beta, c, ldc);
}

void cblas_ssyrk(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_INT       n,
                 CBLAS_INT       k,
                 float           alpha,
                 float const*    a,
                 CBLAS_INT       lda,
                 float           beta,
                 float*          c,
                 CBLAS_INT       ldc)
{
  mbs::c_library::syrk<float>(layout, uplo, trans, n, k, alpha, a, lda, beta, c, ldc);
}

void cblas_dsyrk(CBLAS_ORDER     layout,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_INT       n,
                 CBLAS_INT       k,
                 double          alpha,
                 double const*   a,
                 CBLAS_INT       lda,
                 double          beta,
                 double*         c,
                 CBLAS_INT       ldc)
{
  mbs::c_library::syrk<double>(layout, uplo, trans, n, k, alpha, a, lda, beta, c, ldc);
}

void cblas_ssyr2k(CBLAS_ORDER     layout,
                  CBLAS_UPLO      uplo,
                  CBLAS_TRANSPOSE trans,
                  CBLAS_INT       n,
                  CBLAS_INT       k,
                  float           alpha,
                  float const*    a,
                  CBLAS_INT       lda,
                  float const*    b,
                  CBLAS_INT       ldb,
                  float           beta,
                  float*          c,
                  CBLAS_INT       ldc)
{
  mbs::c_library::syr2k<float>(layout, uplo, trans, n, k, alpha, a, lda, b, ldb, beta, c, ldc);
}

void cblas_dsyr2k(CBLAS_ORDER     layout,
                  CBLAS_UPLO      uplo,
                  CBLAS_TRANSPOSE trans,
                  CBLAS_INT       n,
                  CBLAS_INT       k,
                  double          alpha,
                  double const*   a,
                  CBLAS_INT       lda,
                  double const*   b,
                  CBLAS_INT       ldb,
                  double          beta,
                  double*         c,
                  CBLAS_INT       ldc)
{
  mbs::c_library::syr2k<double>(layout, uplo, trans, n, k, alpha, a, lda, b, ldb, beta, c, ldc);
}

void cblas_strmm(CBLAS_ORDER     layout,
                 CBLAS_SIDE      side,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       m,
                 CBLAS_INT       n,
                 float           alpha,
                 float const*    a,
                 CBLAS_INT       lda,
                 float*          b,
                 CBLAS_INT       ldb)
{
  mbs::c_library::triangular_mm<false, float>(
      layout, side, uplo, trans, diag, m, n, alpha, a, lda, b, ldb);
}

void cblas_dtrmm(CBLAS_ORDER     layout,
                 CBLAS_SIDE      side,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       m,
                 CBLAS_INT       n,
                 double          alpha,
                 double const*   a,
                 CBLAS_INT       lda,
                 double*         b,
                 CBLAS_INT       ldb)
{
  mbs::c_library::triangular_mm<false, double>(
      layout, side, uplo, trans, diag, m, n, alpha, a, lda, b, ldb);
}

void cblas_strsm(CBLAS_ORDER     layout,
                 CBLAS_SIDE      side,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       m,
                 CBLAS_INT       n,
                 float           alpha,
                 float const*    a,
                 CBLAS_INT       lda,
                 float*          b,
                 CBLAS_INT       ldb)
{
  mbs::c_library::triangular_mm<true, float>(
      layout, side, uplo, trans, diag, m, n, alpha, a, lda, b, ldb);
}

void cblas_dtrsm(CBLAS_ORDER     layout,
                 CBLAS_SIDE      side,
                 CBLAS_UPLO      uplo,
                 CBLAS_TRANSPOSE trans,
                 CBLAS_DIAG      diag,
                 CBLAS_INT       m,
                 CBLAS_INT       n,
                 double          alpha,
                 double const*   a,
                 CBLAS_INT       lda,
                 double*         b,
                 CBLAS_INT       ldb)
{
  mbs::c_library::triangular_mm<true, double>(
      layout, side, uplo, trans, diag, m, n, alpha, a, lda, b, ldb);
}

extern "C"
{
  void srotg_(float* a, float* b, float* c, float* s) { cblas_srotg(a, b, c, s); }

  void drotg_(double* a, double* b, double* c, double* s) { cblas_drotg(a, b, c, s); }

  void srotmg_(float* d1, float* d2, float* x1, float const* y1, float* param)
  {
    cblas_srotmg(d1, d2, x1, *y1, param);
  }

  void drotmg_(double* d1, double* d2, double* x1, double const* y1, double* param)
  {
    cblas_drotmg(d1, d2, x1, *y1, param);
  }

  void srot_(CBLAS_INT const* n,
             float*           x,
             CBLAS_INT const* incx,
             float*           y,
             CBLAS_INT const* incy,
             float const*     c,
             float const*     s)
  {
    cblas_srot(*n, x, *incx, y, *incy, *c, *s);
  }

  void drot_(CBLAS_INT const* n,
             double*          x,
             CBLAS_INT const* incx,
             double*          y,
             CBLAS_INT const* incy,
             double const*    c,
             double const*    s)
  {
    cblas_drot(*n, x, *incx, y, *incy, *c, *s);
  }

  void srotm_(CBLAS_INT const* n,
              float*           x,
              CBLAS_INT const* incx,
              float*           y,
              CBLAS_INT const* incy,
              float const*     param)
  {
    cblas_srotm(*n, x, *incx, y, *incy, param);
  }

  void drotm_(CBLAS_INT const* n,
              double*          x,
              CBLAS_INT const* incx,
              double*          y,
              CBLAS_INT const* incy,
              double const*    param)
  {
    cblas_drotm(*n, x, *incx, y, *incy, param);
  }

  void sswap_(CBLAS_INT const* n, float* x, CBLAS_INT const* incx, float* y, CBLAS_INT const* incy)
  {
    cblas_sswap(*n, x, *incx, y, *incy);
  }

  void
  dswap_(CBLAS_INT const* n, double* x, CBLAS_INT const* incx, double* y, CBLAS_INT const* incy)
  {
    cblas_dswap(*n, x, *incx, y, *incy);
  }

  void sscal_(CBLAS_INT const* n, float const* alpha, float* x, CBLAS_INT const* incx)
  {
    cblas_sscal(*n, *alpha, x, *incx);
  }

  void dscal_(CBLAS_INT const* n, double const* alpha, double* x, CBLAS_INT const* incx)
  {
    cblas_dscal(*n, *alpha, x, *incx);
  }

  void
  scopy_(CBLAS_INT const* n, float const* x, CBLAS_INT const* incx, float* y, CBLAS_INT const* incy)
  {
    cblas_scopy(*n, x, *incx, y, *incy);
  }

  void dcopy_(CBLAS_INT const* n,
              double const*    x,
              CBLAS_INT const* incx,
              double*          y,
              CBLAS_INT const* incy)
  {
    cblas_dcopy(*n, x, *incx, y, *incy);
  }

  void saxpy_(CBLAS_INT const* n,
              float const*     alpha,
              float const*     x,
              CBLAS_INT const* incx,
              float*           y,
              CBLAS_INT const* incy)
  {
    cblas_saxpy(*n, *alpha, x, *incx, y, *incy);
  }

  void daxpy_(CBLAS_INT const* n,
              double const*    alpha,
              double const*    x,
              CBLAS_INT const* incx,
              double*          y,
              CBLAS_INT const* incy)
  {
    cblas_daxpy(*n, *alpha, x, *incx, y, *incy);
  }

  float sdot_(CBLAS_INT const* n,
              float const*     x,
              CBLAS_INT const* incx,
              float const*     y,
              CBLAS_INT const* incy)
  {
    return cblas_sdot(*n, x, *incx, y, *incy);
  }

  double ddot_(CBLAS_INT const* n,
               double const*    x,
               CBLAS_INT const* incx,
               double const*    y,
               CBLAS_INT const* incy)
  {
    return cblas_ddot(*n, x, *incx, y, *incy);
  }

  float snrm2_(CBLAS_INT const* n, float const* x, CBLAS_INT const* incx)
  {
    return cblas_snrm2(*n, x, *incx);
  }

  double dnrm2_(CBLAS_INT const* n, double const* x, CBLAS_INT const* incx)
  {
    return cblas_dnrm2(*n, x, *incx);
  }

  float sasum_(CBLAS_INT const* n, float const* x, CBLAS_INT const* incx)
  {
    return cblas_sasum(*n, x, *incx);
  }

  double dasum_(CBLAS_INT const* n, double const* x, CBLAS_INT const* incx)
  {
    return cblas_dasum(*n, x, *incx);
  }

  CBLAS_INT isamax_(CBLAS_INT const* n, float const* x, CBLAS_INT const* incx)
  {
    return *n > 0 && *incx > 0 ? static_cast<CBLAS_INT>(cblas_isamax(*n, x, *incx) + 1) : 0;
  }

  CBLAS_INT idamax_(CBLAS_INT const* n, double const* x, CBLAS_INT const* incx)
  {
    return *n > 0 && *incx > 0 ? static_cast<CBLAS_INT>(cblas_idamax(*n, x, *incx) + 1) : 0;
  }

  double dsdot_(CBLAS_INT const* n,
                float const*     x,
                CBLAS_INT const* incx,
                float const*     y,
                CBLAS_INT const* incy)
  {
    return cblas_dsdot(*n, x, *incx, y, *incy);
  }

  void sgemv_(char const*      trans,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              float const*     alpha,
              float const*     a,
              CBLAS_INT const* lda,
              float const*     x,
              CBLAS_INT const* incx,
              float const*     beta,
              float*           y,
              CBLAS_INT const* incy,
              std::size_t)
  {
    cblas_sgemv(CblasColMajor,
                mbs::c_library::transpose_of(trans),
                *m,
                *n,
                *alpha,
                a,
                *lda,
                x,
                *incx,
                *beta,
                y,
                *incy);
  }

  void dgemv_(char const*      trans,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              double const*    alpha,
              double const*    a,
              CBLAS_INT const* lda,
              double const*    x,
              CBLAS_INT const* incx,
              double const*    beta,
              double*          y,
              CBLAS_INT const* incy,
              std::size_t)
  {
    cblas_dgemv(CblasColMajor,
                mbs::c_library::transpose_of(trans),
                *m,
                *n,
                *alpha,
                a,
                *lda,
                x,
                *incx,
                *beta,
                y,
                *incy);
  }

  void sgbmv_(char const*      trans,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              CBLAS_INT const* kl,
              CBLAS_INT const* ku,
              float const*     alpha,
              float const*     a,
              CBLAS_INT const* lda,
              float const*     x,
              CBLAS_INT const* incx,
              float const*     beta,
              float*           y,
              CBLAS_INT const* incy,
              std::size_t)
  {
    cblas_sgbmv(CblasColMajor,
                mbs::c_library::transpose_of(trans),
                *m,
                *n,
                *kl,
                *ku,
                *alpha,
                a,
                *lda,
                x,
                *incx,
                *beta,
                y,
                *incy);
  }

  void dgbmv_(char const*      trans,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              CBLAS_INT const* kl,
              CBLAS_INT const* ku,
              double const*    alpha,
              double const*    a,
              CBLAS_INT const* lda,
              double const*    x,
              CBLAS_INT const* incx,
              double const*    beta,
              double*          y,
              CBLAS_INT const* incy,
              std::size_t)
  {
    cblas_dgbmv(CblasColMajor,
                mbs::c_library::transpose_of(trans),
                *m,
                *n,
                *kl,
                *ku,
                *alpha,
                a,
                *lda,
                x,
                *incx,
                *beta,
                y,
                *incy);
  }

  void ssymv_(char const*      uplo,
              CBLAS_INT const* n,
              float const*     alpha,
              float const*     a,
              CBLAS_INT const* lda,
              float const*     x,
              CBLAS_INT const* incx,
              float const*     beta,
              float*           y,
              CBLAS_INT const* incy,
              std::size_t)
  {
    cblas_ssymv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                *n,
                *alpha,
                a,
                *lda,
                x,
                *incx,
                *beta,
                y,
                *incy);
  }

  void dsymv_(char const*      uplo,
              CBLAS_INT const* n,
              double const*    alpha,
              double const*    a,
              CBLAS_INT const* lda,
              double const*    x,
              CBLAS_INT const* incx,
              double const*    beta,
              double*          y,
              CBLAS_INT const* incy,
              std::size_t)
  {
    cblas_dsymv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                *n,
                *alpha,
                a,
                *lda,
                x,
                *incx,
                *beta,
                y,
                *incy);
  }

  void ssbmv_(char const*      uplo,
              CBLAS_INT const* n,
              CBLAS_INT const* k,
              float const*     alpha,
              float const*     a,
              CBLAS_INT const* lda,
              float const*     x,
              CBLAS_INT const* incx,
              float const*     beta,
              float*           y,
              CBLAS_INT const* incy,
              std::size_t)
  {
    cblas_ssbmv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                *n,
                *k,
                *alpha,
                a,
                *lda,
                x,
                *incx,
                *beta,
                y,
                *incy);
  }

  void dsbmv_(char const*      uplo,
              CBLAS_INT const* n,
              CBLAS_INT const* k,
              double const*    alpha,
              double const*    a,
              CBLAS_INT const* lda,
              double const*    x,
              CBLAS_INT const* incx,
              double const*    beta,
              double*          y,
              CBLAS_INT const* incy,
              std::size_t)
  {
    cblas_dsbmv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                *n,
                *k,
                *alpha,
                a,
                *lda,
                x,
                *incx,
                *beta,
                y,
                *incy);
  }

  void sspmv_(char const*      uplo,
              CBLAS_INT const* n,
              float const*     alpha,
              float const*     ap,
              float const*     x,
              CBLAS_INT const* incx,
              float const*     beta,
              float*           y,
              CBLAS_INT const* incy,
              std::size_t)
  {
    cblas_sspmv(
        CblasColMajor, mbs::c_library::uplo_of(uplo), *n, *alpha, ap, x, *incx, *beta, y, *incy);
  }

  void dspmv_(char const*      uplo,
              CBLAS_INT const* n,
              double const*    alpha,
              double const*    ap,
              double const*    x,
              CBLAS_INT const* incx,
              double const*    beta,
              double*          y,
              CBLAS_INT const* incy,
              std::size_t)
  {
    cblas_dspmv(
        CblasColMajor, mbs::c_library::uplo_of(uplo), *n, *alpha, ap, x, *incx, *beta, y, *incy);
  }

  void strmv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              float const*     a,
              CBLAS_INT const* lda,
              float*           x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_strmv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                a,
                *lda,
                x,
                *incx);
  }

  void dtrmv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              double const*    a,
              CBLAS_INT const* lda,
              double*          x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_dtrmv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                a,
                *lda,
                x,
                *incx);
  }

  void stbmv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              CBLAS_INT const* k,
              float const*     a,
              CBLAS_INT const* lda,
              float*           x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_stbmv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                *k,
                a,
                *lda,
                x,
                *incx);
  }

  void dtbmv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              CBLAS_INT const* k,
              double const*    a,
              CBLAS_INT const* lda,
              double*          x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_dtbmv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                *k,
                a,
                *lda,
                x,
                *incx);
  }

  void stpmv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              float const*     ap,
              float*           x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_stpmv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                ap,
                x,
                *incx);
  }

  void dtpmv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              double const*    ap,
              double*          x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_dtpmv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                ap,
                x,
                *incx);
  }

  void strsv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              float const*     a,
              CBLAS_INT const* lda,
              float*           x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_strsv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                a,
                *lda,
                x,
                *incx);
  }

  void dtrsv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              double const*    a,
              CBLAS_INT const* lda,
              double*          x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_dtrsv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                a,
                *lda,
                x,
                *incx);
  }

  void stbsv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              CBLAS_INT const* k,
              float const*     a,
              CBLAS_INT const* lda,
              float*           x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_stbsv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                *k,
                a,
                *lda,
                x,
                *incx);
  }

  void dtbsv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              CBLAS_INT const* k,
              double const*    a,
              CBLAS_INT const* lda,
              double*          x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_dtbsv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                *k,
                a,
                *lda,
                x,
                *incx);
  }

  void stpsv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              float const*     ap,
              float*           x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_stpsv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                ap,
                x,
                *incx);
  }

  void dtpsv_(char const*      uplo,
              char const*      trans,
              char const*      diag,
              CBLAS_INT const* n,
              double const*    ap,
              double*          x,
              CBLAS_INT const* incx,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_dtpsv(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                mbs::c_library::diag_of(diag),
                *n,
                ap,
                x,
                *incx);
  }

  void sger_(CBLAS_INT const* m,
             CBLAS_INT const* n,
             float const*     alpha,
             float const*     x,
             CBLAS_INT const* incx,
             float const*     y,
             CBLAS_INT const* incy,
             float*           a,
             CBLAS_INT const* lda)
  {
    cblas_sger(CblasColMajor, *m, *n, *alpha, x, *incx, y, *incy, a, *lda);
  }

  void dger_(CBLAS_INT const* m,
             CBLAS_INT const* n,
             double const*    alpha,
             double const*    x,
             CBLAS_INT const* incx,
             double const*    y,
             CBLAS_INT const* incy,
             double*          a,
             CBLAS_INT const* lda)
  {
    cblas_dger(CblasColMajor, *m, *n, *alpha, x, *incx, y, *incy, a, *lda);
  }

  void ssyr_(char const*      uplo,
             CBLAS_INT const* n,
             float const*     alpha,
             float const*     x,
             CBLAS_INT const* incx,
             float*           a,
             CBLAS_INT const* lda,
             std::size_t)
  {
    cblas_ssyr(CblasColMajor, mbs::c_library::uplo_of(uplo), *n, *alpha, x, *incx, a, *lda);
  }

  void dsyr_(char const*      uplo,
             CBLAS_INT const* n,
             double const*    alpha,
             double const*    x,
             CBLAS_INT const* incx,
             double*          a,
             CBLAS_INT const* lda,
             std::size_t)
  {
    cblas_dsyr(CblasColMajor, mbs::c_library::uplo_of(uplo), *n, *alpha, x, *incx, a, *lda);
  }

  void sspr_(char const*      uplo,
             CBLAS_INT const* n,
             float const*     alpha,
             float const*     x,
             CBLAS_INT const* incx,
             float*           ap,
             std::size_t)
  {
    cblas_sspr(CblasColMajor, mbs::c_library::uplo_of(uplo), *n, *alpha, x, *incx, ap);
  }

  void dspr_(char const*      uplo,
             CBLAS_INT const* n,
             double const*    alpha,
             double const*    x,
             CBLAS_INT const* incx,
             double*          ap,
             std::size_t)
  {
    cblas_dspr(CblasColMajor, mbs::c_library::uplo_of(uplo), *n, *alpha, x, *incx, ap);
  }

  void ssyr2_(char const*      uplo,
              CBLAS_INT const* n,
              float const*     alpha,
              float const*     x,
              CBLAS_INT const* incx,
              float const*     y,
              CBLAS_INT const* incy,
              float*           a,
              CBLAS_INT const* lda,
              std::size_t)
  {
    cblas_ssyr2(
        CblasColMajor, mbs::c_library::uplo_of(uplo), *n, *alpha, x, *incx, y, *incy, a, *lda);
  }

  void dsyr2_(char const*      uplo,
              CBLAS_INT const* n,
              double const*    alpha,
              double const*    x,
              CBLAS_INT const* incx,
              double const*    y,
              CBLAS_INT const* incy,
              double*          a,
              CBLAS_INT const* lda,
              std::size_t)
  {
    cblas_dsyr2(
        CblasColMajor, mbs::c_library::uplo_of(uplo), *n, *alpha, x, *incx, y, *incy, a, *lda);
  }

  void sspr2_(char const*      uplo,
              CBLAS_INT const* n,
              float const*     alpha,
              float const*     x,
              CBLAS_INT const* incx,
              float const*     y,
              CBLAS_INT const* incy,
              float*           ap,
              std::size_t)
  {
    cblas_sspr2(CblasColMajor, mbs::c_library::uplo_of(uplo), *n, *alpha, x, *incx, y, *incy, ap);
  }

  void dspr2_(char const*      uplo,
              CBLAS_INT const* n,
              double const*    alpha,
              double const*    x,
              CBLAS_INT const* incx,
              double const*    y,
              CBLAS_INT const* incy,
              double*          ap,
              std::size_t)
  {
    cblas_dspr2(CblasColMajor, mbs::c_library::uplo_of(uplo), *n, *alpha, x, *incx, y, *incy, ap);
  }

  void sgemm_(char const*      transa,
              char const*      transb,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              CBLAS_INT const* k,
              float const*     alpha,
              float const*     a,
              CBLAS_INT const* lda,
              float const*     b,
              CBLAS_INT const* ldb,
              float const*     beta,
              float*           c,
              CBLAS_INT const* ldc,
              std::size_t,
              std::size_t)
  {
    cblas_sgemm(CblasColMajor,
                mbs::c_library::transpose_of(transa),
                mbs::c_library::transpose_of(transb),
                *m,
                *n,
                *k,
                *alpha,
                a,
                *lda,
                b,
                *ldb,
                *beta,
                c,
                *ldc);
  }

  void dgemm_(char const*      transa,
              char const*      transb,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              CBLAS_INT const* k,
              double const*    alpha,
              double const*    a,
              CBLAS_INT const* lda,
              double const*    b,
              CBLAS_INT const* ldb,
              double const*    beta,
              double*          c,
              CBLAS_INT const* ldc,
              std::size_t,
              std::size_t)
  {
    cblas_dgemm(CblasColMajor,
                mbs::c_library::transpose_of(transa),
                mbs::c_library::transpose_of(transb),
                *m,
                *n,
                *k,
                *alpha,
                a,
                *lda,
                b,
                *ldb,
                *beta,
                c,
                *ldc);
  }

  void ssymm_(char const*      side,
              char const*      uplo,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              float const*     alpha,
              float const*     a,
              CBLAS_INT const* lda,
              float const*     b,
              CBLAS_INT const* ldb,
              float const*     beta,
              float*           c,
              CBLAS_INT const* ldc,
              std::size_t,
              std::size_t)
  {
    cblas_ssymm(CblasColMajor,
                mbs::c_library::side_of(side),
                mbs::c_library::uplo_of(uplo),
                *m,
                *n,
                *alpha,
                a,
                *lda,
                b,
                *ldb,
                *beta,
                c,
                *ldc);
  }

  void dsymm_(char const*      side,
              char const*      uplo,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              double const*    alpha,
              double const*    a,
              CBLAS_INT const* lda,
              double const*    b,
              CBLAS_INT const* ldb,
              double const*    beta,
              double*          c,
              CBLAS_INT const* ldc,
              std::size_t,
              std::size_t)
  {
    cblas_dsymm(CblasColMajor,
                mbs::c_library::side_of(side),
                mbs::c_library::uplo_of(uplo),
                *m,
                *n,
                *alpha,
                a,
                *lda,
                b,
                *ldb,
                *beta,
                c,
                *ldc);
  }

  void ssyrk_(char const*      uplo,
              char const*      trans,
              CBLAS_INT const* n,
              CBLAS_INT const* k,
              float const*     alpha,
              float const*     a,
              CBLAS_INT const* lda,
              float const*     beta,
              float*           c,
              CBLAS_INT const* ldc,
              std::size_t,
              std::size_t)
  {
    cblas_ssyrk(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                *n,
                *k,
                *alpha,
                a,
                *lda,
                *beta,
                c,
                *ldc);
  }

  void dsyrk_(char const*      uplo,
              char const*      trans,
              CBLAS_INT const* n,
              CBLAS_INT const* k,
              double const*    alpha,
              double const*    a,
              CBLAS_INT const* lda,
              double const*    beta,
              double*          c,
              CBLAS_INT const* ldc,
              std::size_t,
              std::size_t)
  {
    cblas_dsyrk(CblasColMajor,
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(trans),
                *n,
                *k,
                *alpha,
                a,
                *lda,
                *beta,
                c,
                *ldc);
  }

  void ssyr2k_(char const*      uplo,
               char const*      trans,
               CBLAS_INT const* n,
               CBLAS_INT const* k,
               float const*     alpha,
               float const*     a,
               CBLAS_INT const* lda,
               float const*     b,
               CBLAS_INT const* ldb,
               float const*     beta,
               float*           c,
               CBLAS_INT const* ldc,
               std::size_t,
               std::size_t)
  {
    cblas_ssyr2k(CblasColMajor,
                 mbs::c_library::uplo_of(uplo),
                 mbs::c_library::transpose_of(trans),
                 *n,
                 *k,
                 *alpha,
                 a,
                 *lda,
                 b,
                 *ldb,
                 *beta,
                 c,
                 *ldc);
  }

  void dsyr2k_(char const*      uplo,
               char const*      trans,
               CBLAS_INT const* n,
               CBLAS_INT const* k,
               double const*    alpha,
               double const*    a,
               CBLAS_INT const* lda,
               double const*    b,
               CBLAS_INT const* ldb,
               double const*    beta,
               double*          c,
               CBLAS_INT const* ldc,
               std::size_t,
               std::size_t)
  {
    cblas_dsyr2k(CblasColMajor,
                 mbs::c_library::uplo_of(uplo),
                 mbs::c_library::transpose_of(trans),
                 *n,
                 *k,
                 *alpha,
                 a,
                 *lda,
                 b,
                 *ldb,
                 *beta,
                 c,
                 *ldc);
  }

  void strmm_(char const*      side,
              char const*      uplo,
              char const*      transa,
              char const*      diag,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              float const*     alpha,
              float const*     a,
              CBLAS_INT const* lda,
              float*           b,
              CBLAS_INT const* ldb,
              std::size_t,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_strmm(CblasColMajor,
                mbs::c_library::side_of(side),
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(transa),
                mbs::c_library::diag_of(diag),
                *m,
                *n,
                *alpha,
                a,
                *lda,
                b,
                *ldb);
  }

  void dtrmm_(char const*      side,
              char const*      uplo,
              char const*      transa,
              char const*      diag,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              double const*    alpha,
              double const*    a,
              CBLAS_INT const* lda,
              double*          b,
              CBLAS_INT const* ldb,
              std::size_t,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_dtrmm(CblasColMajor,
                mbs::c_library::side_of(side),
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(transa),
                mbs::c_library::diag_of(diag),
                *m,
                *n,
                *alpha,
                a,
                *lda,
                b,
                *ldb);
  }

  void strsm_(char const*      side,
              char const*      uplo,
              char const*      transa,
              char const*      diag,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              float const*     alpha,
              float const*     a,
              CBLAS_INT const* lda,
              float*           b,
              CBLAS_INT const* ldb,
              std::size_t,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_strsm(CblasColMajor,
                mbs::c_library::side_of(side),
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(transa),
                mbs::c_library::diag_of(diag),
                *m,
                *n,
                *alpha,
                a,
                *lda,
                b,
                *ldb);
  }

  void dtrsm_(char const*      side,
              char const*      uplo,
              char const*      transa,
              char const*      diag,
              CBLAS_INT const* m,
              CBLAS_INT const* n,
              double const*    alpha,
              double const*    a,
              CBLAS_INT const* lda,
              double*          b,
              CBLAS_INT const* ldb,
              std::size_t,
              std::size_t,
              std::size_t,
              std::size_t)
  {
    cblas_dtrsm(CblasColMajor,
                mbs::c_library::side_of(side),
                mbs::c_library::uplo_of(uplo),
                mbs::c_library::transpose_of(transa),
                mbs::c_library::diag_of(diag),
                *m,
                *n,
                *alpha,
                a,
                *lda,
                b,
                *ldb);
  }
}
