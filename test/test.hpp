//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#define TTS_MAIN
#include <tts/tts.hpp>

#include <meatballs/meatballs.hpp>

#if defined(__APPLE__)
#include <Accelerate/Accelerate.h>
#else
#include <cblas.h>
#endif

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>
#include <random>
#include <vector>

namespace mbs_test
{
  inline constexpr std::ptrdiff_t     sizes[]   = {0, 1, 7, 33, 257, 1000};
  inline constexpr std::ptrdiff_t     strides[] = {1, 2, -3};

  template<typename T> std::vector<T> random(std::size_t n, unsigned seed)
  {
    std::mt19937                      gen(seed);
    std::uniform_real_distribution<T> dist(T(-1), T(1));
    std::vector<T>                    v(n);
    for(auto& e: v) e = dist(gen);
    return v;
  }

  template<typename T> constexpr T eps = std::numeric_limits<T>::epsilon();

  template<typename T> double      distance(std::vector<T> const& a, std::vector<T> const& b)
  {
    double err = 0, scale = 1;
    for(std::size_t i = 0; i < a.size(); ++i)
    {
      err   = std::max(err, std::abs(double(a[ i ]) - double(b[ i ])));
      scale = std::max(scale, std::abs(double(b[ i ])));
    }
    return err / scale;
  }

  template<typename T> double distance(T a, T b)
  {
    return std::abs(double(a) - double(b)) / std::max(1.0, std::abs(double(b)));
  }

  template<typename T>
  mbs::vector_view<T> view(std::vector<T>& v, std::ptrdiff_t n, std::ptrdiff_t inc)
  {
    T* origin = inc < 0 ? v.data() + (n - 1) * -inc : v.data();
    return mbs::vector_view<T>(n > 0 ? origin : v.data(), n, inc);
  }

  template<typename T> std::size_t extent(std::ptrdiff_t n, std::ptrdiff_t inc)
  {
    return static_cast<std::size_t>(std::max<std::ptrdiff_t>(1, 1 + (n - 1) * std::abs(inc)));
  }
}

namespace oracle
{
  inline void swap(int n, float* x, int ix, float* y, int iy) { cblas_sswap(n, x, ix, y, iy); }
  inline void swap(int n, double* x, int ix, double* y, int iy) { cblas_dswap(n, x, ix, y, iy); }
  inline void copy(int n, float const* x, int ix, float* y, int iy)
  {
    cblas_scopy(n, x, ix, y, iy);
  }
  inline void copy(int n, double const* x, int ix, double* y, int iy)
  {
    cblas_dcopy(n, x, ix, y, iy);
  }
  inline void scal(int n, float a, float* x, int ix) { cblas_sscal(n, a, x, ix); }
  inline void scal(int n, double a, double* x, int ix) { cblas_dscal(n, a, x, ix); }
  inline void axpy(int n, float a, float const* x, int ix, float* y, int iy)
  {
    cblas_saxpy(n, a, x, ix, y, iy);
  }
  inline void axpy(int n, double a, double const* x, int ix, double* y, int iy)
  {
    cblas_daxpy(n, a, x, ix, y, iy);
  }
  inline float dot(int n, float const* x, int ix, float const* y, int iy)
  {
    return cblas_sdot(n, x, ix, y, iy);
  }
  inline double dot(int n, double const* x, int ix, double const* y, int iy)
  {
    return cblas_ddot(n, x, ix, y, iy);
  }
  inline float       nrm2(int n, float const* x, int ix) { return cblas_snrm2(n, x, ix); }
  inline double      nrm2(int n, double const* x, int ix) { return cblas_dnrm2(n, x, ix); }
  inline float       asum(int n, float const* x, int ix) { return cblas_sasum(n, x, ix); }
  inline double      asum(int n, double const* x, int ix) { return cblas_dasum(n, x, ix); }
  inline std::size_t iamax(int n, float const* x, int ix) { return cblas_isamax(n, x, ix); }
  inline std::size_t iamax(int n, double const* x, int ix) { return cblas_idamax(n, x, ix); }
  inline void        rot(int n, float* x, int ix, float* y, int iy, float c, float s)
  {
    cblas_srot(n, x, ix, y, iy, c, s);
  }
  inline void rot(int n, double* x, int ix, double* y, int iy, double c, double s)
  {
    cblas_drot(n, x, ix, y, iy, c, s);
  }
  inline void rotm(int n, float* x, int ix, float* y, int iy, float const* p)
  {
    cblas_srotm(n, x, ix, y, iy, p);
  }
  inline void rotm(int n, double* x, int ix, double* y, int iy, double const* p)
  {
    cblas_drotm(n, x, ix, y, iy, p);
  }
  inline void rotg(float* a, float* b, float* c, float* s) { cblas_srotg(a, b, c, s); }
  inline void rotg(double* a, double* b, double* c, double* s) { cblas_drotg(a, b, c, s); }
  inline void rotmg(float* d1, float* d2, float* x1, float y1, float* p)
  {
    cblas_srotmg(d1, d2, x1, y1, p);
  }
  inline void rotmg(double* d1, double* d2, double* x1, double y1, double* p)
  {
    cblas_drotmg(d1, d2, x1, y1, p);
  }
}

namespace oracle
{
  inline CBLAS_ORDER order(mbs::layout l)
  {
    return l == mbs::layout::col_major ? CblasColMajor : CblasRowMajor;
  }
  inline CBLAS_UPLO uplo(mbs::uplo u) { return u == mbs::uplo::upper ? CblasUpper : CblasLower; }
  inline CBLAS_TRANSPOSE trans(bool t) { return t ? CblasTrans : CblasNoTrans; }
  inline CBLAS_DIAG      diag(bool u) { return u ? CblasUnit : CblasNonUnit; }

  template<typename T>
  void gemv(CBLAS_ORDER     o,
            CBLAS_TRANSPOSE t,
            int             m,
            int             n,
            T               al,
            T const*        a,
            int             lda,
            T const*        x,
            int             ix,
            T               be,
            T*              y,
            int             iy)
  {
    if constexpr(std::same_as<T, float>) cblas_sgemv(o, t, m, n, al, a, lda, x, ix, be, y, iy);
    else cblas_dgemv(o, t, m, n, al, a, lda, x, ix, be, y, iy);
  }
  template<typename T>
  void gbmv(CBLAS_ORDER     o,
            CBLAS_TRANSPOSE t,
            int             m,
            int             n,
            int             kl,
            int             ku,
            T               al,
            T const*        a,
            int             lda,
            T const*        x,
            int             ix,
            T               be,
            T*              y,
            int             iy)
  {
    if constexpr(std::same_as<T, float>)
      cblas_sgbmv(o, t, m, n, kl, ku, al, a, lda, x, ix, be, y, iy);
    else cblas_dgbmv(o, t, m, n, kl, ku, al, a, lda, x, ix, be, y, iy);
  }
  template<typename T>
  void symv(CBLAS_ORDER o,
            CBLAS_UPLO  u,
            int         n,
            T           al,
            T const*    a,
            int         lda,
            T const*    x,
            int         ix,
            T           be,
            T*          y,
            int         iy)
  {
    if constexpr(std::same_as<T, float>) cblas_ssymv(o, u, n, al, a, lda, x, ix, be, y, iy);
    else cblas_dsymv(o, u, n, al, a, lda, x, ix, be, y, iy);
  }
  template<typename T>
  void sbmv(CBLAS_ORDER o,
            CBLAS_UPLO  u,
            int         n,
            int         k,
            T           al,
            T const*    a,
            int         lda,
            T const*    x,
            int         ix,
            T           be,
            T*          y,
            int         iy)
  {
    if constexpr(std::same_as<T, float>) cblas_ssbmv(o, u, n, k, al, a, lda, x, ix, be, y, iy);
    else cblas_dsbmv(o, u, n, k, al, a, lda, x, ix, be, y, iy);
  }
  template<typename T>
  void spmv(CBLAS_ORDER o,
            CBLAS_UPLO  u,
            int         n,
            T           al,
            T const*    ap,
            T const*    x,
            int         ix,
            T           be,
            T*          y,
            int         iy)
  {
    if constexpr(std::same_as<T, float>) cblas_sspmv(o, u, n, al, ap, x, ix, be, y, iy);
    else cblas_dspmv(o, u, n, al, ap, x, ix, be, y, iy);
  }
  template<typename T>
  void trmv(CBLAS_ORDER     o,
            CBLAS_UPLO      u,
            CBLAS_TRANSPOSE t,
            CBLAS_DIAG      d,
            int             n,
            T const*        a,
            int             lda,
            T*              x,
            int             ix)
  {
    if constexpr(std::same_as<T, float>) cblas_strmv(o, u, t, d, n, a, lda, x, ix);
    else cblas_dtrmv(o, u, t, d, n, a, lda, x, ix);
  }
  template<typename T>
  void trsv(CBLAS_ORDER     o,
            CBLAS_UPLO      u,
            CBLAS_TRANSPOSE t,
            CBLAS_DIAG      d,
            int             n,
            T const*        a,
            int             lda,
            T*              x,
            int             ix)
  {
    if constexpr(std::same_as<T, float>) cblas_strsv(o, u, t, d, n, a, lda, x, ix);
    else cblas_dtrsv(o, u, t, d, n, a, lda, x, ix);
  }
  template<typename T>
  void tbmv(CBLAS_ORDER     o,
            CBLAS_UPLO      u,
            CBLAS_TRANSPOSE t,
            CBLAS_DIAG      d,
            int             n,
            int             k,
            T const*        a,
            int             lda,
            T*              x,
            int             ix)
  {
    if constexpr(std::same_as<T, float>) cblas_stbmv(o, u, t, d, n, k, a, lda, x, ix);
    else cblas_dtbmv(o, u, t, d, n, k, a, lda, x, ix);
  }
  template<typename T>
  void tbsv(CBLAS_ORDER     o,
            CBLAS_UPLO      u,
            CBLAS_TRANSPOSE t,
            CBLAS_DIAG      d,
            int             n,
            int             k,
            T const*        a,
            int             lda,
            T*              x,
            int             ix)
  {
    if constexpr(std::same_as<T, float>) cblas_stbsv(o, u, t, d, n, k, a, lda, x, ix);
    else cblas_dtbsv(o, u, t, d, n, k, a, lda, x, ix);
  }
  template<typename T>
  void tpmv(CBLAS_ORDER     o,
            CBLAS_UPLO      u,
            CBLAS_TRANSPOSE t,
            CBLAS_DIAG      d,
            int             n,
            T const*        ap,
            T*              x,
            int             ix)
  {
    if constexpr(std::same_as<T, float>) cblas_stpmv(o, u, t, d, n, ap, x, ix);
    else cblas_dtpmv(o, u, t, d, n, ap, x, ix);
  }
  template<typename T>
  void tpsv(CBLAS_ORDER     o,
            CBLAS_UPLO      u,
            CBLAS_TRANSPOSE t,
            CBLAS_DIAG      d,
            int             n,
            T const*        ap,
            T*              x,
            int             ix)
  {
    if constexpr(std::same_as<T, float>) cblas_stpsv(o, u, t, d, n, ap, x, ix);
    else cblas_dtpsv(o, u, t, d, n, ap, x, ix);
  }
  template<typename T>
  void ger(CBLAS_ORDER o, int m, int n, T al, T const* x, int ix, T const* y, int iy, T* a, int lda)
  {
    if constexpr(std::same_as<T, float>) cblas_sger(o, m, n, al, x, ix, y, iy, a, lda);
    else cblas_dger(o, m, n, al, x, ix, y, iy, a, lda);
  }
  template<typename T>
  void syr(CBLAS_ORDER o, CBLAS_UPLO u, int n, T al, T const* x, int ix, T* a, int lda)
  {
    if constexpr(std::same_as<T, float>) cblas_ssyr(o, u, n, al, x, ix, a, lda);
    else cblas_dsyr(o, u, n, al, x, ix, a, lda);
  }
  template<typename T> void spr(CBLAS_ORDER o, CBLAS_UPLO u, int n, T al, T const* x, int ix, T* ap)
  {
    if constexpr(std::same_as<T, float>) cblas_sspr(o, u, n, al, x, ix, ap);
    else cblas_dspr(o, u, n, al, x, ix, ap);
  }
  template<typename T>
  void syr2(CBLAS_ORDER o,
            CBLAS_UPLO  u,
            int         n,
            T           al,
            T const*    x,
            int         ix,
            T const*    y,
            int         iy,
            T*          a,
            int         lda)
  {
    if constexpr(std::same_as<T, float>) cblas_ssyr2(o, u, n, al, x, ix, y, iy, a, lda);
    else cblas_dsyr2(o, u, n, al, x, ix, y, iy, a, lda);
  }
  template<typename T>
  void spr2(CBLAS_ORDER o, CBLAS_UPLO u, int n, T al, T const* x, int ix, T const* y, int iy, T* ap)
  {
    if constexpr(std::same_as<T, float>) cblas_sspr2(o, u, n, al, x, ix, y, iy, ap);
    else cblas_dspr2(o, u, n, al, x, ix, y, iy, ap);
  }

  inline CBLAS_SIDE side(bool right) { return right ? CblasRight : CblasLeft; }

  template<typename T>
  void gemm(CBLAS_ORDER     o,
            CBLAS_TRANSPOSE ta,
            CBLAS_TRANSPOSE tb,
            int             m,
            int             n,
            int             k,
            T               al,
            T const*        a,
            int             lda,
            T const*        b,
            int             ldb,
            T               be,
            T*              c,
            int             ldc)
  {
    if constexpr(std::same_as<T, float>)
      cblas_sgemm(o, ta, tb, m, n, k, al, a, lda, b, ldb, be, c, ldc);
    else cblas_dgemm(o, ta, tb, m, n, k, al, a, lda, b, ldb, be, c, ldc);
  }

  template<typename T>
  void symm(CBLAS_ORDER o,
            CBLAS_SIDE  s,
            CBLAS_UPLO  u,
            int         m,
            int         n,
            T           al,
            T const*    a,
            int         lda,
            T const*    b,
            int         ldb,
            T           be,
            T*          c,
            int         ldc)
  {
    if constexpr(std::same_as<T, float>) cblas_ssymm(o, s, u, m, n, al, a, lda, b, ldb, be, c, ldc);
    else cblas_dsymm(o, s, u, m, n, al, a, lda, b, ldb, be, c, ldc);
  }

  template<typename T>
  void syrk(CBLAS_ORDER     o,
            CBLAS_UPLO      u,
            CBLAS_TRANSPOSE t,
            int             n,
            int             k,
            T               al,
            T const*        a,
            int             lda,
            T               be,
            T*              c,
            int             ldc)
  {
    if constexpr(std::same_as<T, float>) cblas_ssyrk(o, u, t, n, k, al, a, lda, be, c, ldc);
    else cblas_dsyrk(o, u, t, n, k, al, a, lda, be, c, ldc);
  }

  template<typename T>
  void syr2k(CBLAS_ORDER     o,
             CBLAS_UPLO      u,
             CBLAS_TRANSPOSE t,
             int             n,
             int             k,
             T               al,
             T const*        a,
             int             lda,
             T const*        b,
             int             ldb,
             T               be,
             T*              c,
             int             ldc)
  {
    if constexpr(std::same_as<T, float>)
      cblas_ssyr2k(o, u, t, n, k, al, a, lda, b, ldb, be, c, ldc);
    else cblas_dsyr2k(o, u, t, n, k, al, a, lda, b, ldb, be, c, ldc);
  }

  template<typename T>
  void trmm(CBLAS_ORDER     o,
            CBLAS_SIDE      s,
            CBLAS_UPLO      u,
            CBLAS_TRANSPOSE t,
            CBLAS_DIAG      d,
            int             m,
            int             n,
            T               al,
            T const*        a,
            int             lda,
            T*              b,
            int             ldb)
  {
    if constexpr(std::same_as<T, float>) cblas_strmm(o, s, u, t, d, m, n, al, a, lda, b, ldb);
    else cblas_dtrmm(o, s, u, t, d, m, n, al, a, lda, b, ldb);
  }

  template<typename T>
  void trsm(CBLAS_ORDER     o,
            CBLAS_SIDE      s,
            CBLAS_UPLO      u,
            CBLAS_TRANSPOSE t,
            CBLAS_DIAG      d,
            int             m,
            int             n,
            T               al,
            T const*        a,
            int             lda,
            T*              b,
            int             ldb)
  {
    if constexpr(std::same_as<T, float>) cblas_strsm(o, s, u, t, d, m, n, al, a, lda, b, ldb);
    else cblas_dtrsm(o, s, u, t, d, m, n, al, a, lda, b, ldb);
  }
}

namespace mbs_test
{
  inline constexpr mbs::layout layouts[] = {mbs::layout::col_major, mbs::layout::row_major};

  template<typename T>
  mbs::matrix_view<T>
  matrix(std::vector<T>& a, std::ptrdiff_t m, std::ptrdiff_t n, mbs::layout l, std::ptrdiff_t ld)
  {
    return mbs::matrix_view<T>(a.data(), m, n, l, ld);
  }

  template<typename T>
  auto band(std::vector<T>& a,
            mbs::layout     l,
            std::ptrdiff_t  m,
            std::ptrdiff_t  n,
            std::ptrdiff_t  kl,
            std::ptrdiff_t  ku,
            std::ptrdiff_t  ld)
  {
    if(l == mbs::layout::col_major)
      return mbs::band(mbs::matrix_view<T>(a.data(), kl + ku + 1, n, l, ld), m, n, kl, ku);
    auto const s = mbs::matrix_view<T>(a.data(), m, kl + ku + 1, l, ld);
    return mbs::transpose(mbs::band(mbs::transpose(s), n, m, ku, kl));
  }
}
