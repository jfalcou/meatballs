//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "test.hpp"

#include <dlfcn.h>

#include <cstdio>
#include <cstdlib>

using mbs_test::eps;

namespace
{
  [[noreturn]] void fail()
  {
    std::fprintf(stderr, "%s\n", dlerror());
    std::abort();
  }

  void* library()
  {
    static void* const handle = []
    {
      void* h = dlopen(MEATBALLS_CBLAS_LIBRARY, RTLD_NOW | RTLD_LOCAL);
      if(!h) fail();
      return h;
    }();
    return handle;
  }

  template<typename F> F symbol(char const* name)
  {
    void* f = dlsym(library(), name);
    if(!f) fail();
    return reinterpret_cast<F>(f);
  }
}

#define MEATBALLS(name) symbol<decltype(&::cblas_##name)>("cblas_" #name)

namespace
{
  constexpr int incs[]        = {1, -2};
  constexpr int vector_incs[] = {1, -2, 0};
#if defined(__APPLE__)
  constexpr int oracle_incs[] = {1, -2};
#else
  constexpr int oracle_incs[] = {1, -2, 0};
#endif
  constexpr int                       ns[]        = {0, 1, 9, 70};
  constexpr int                       vector_ns[] = {0, 1, 9, 70, 40000};
  constexpr int                       matrix_ns[] = {0, 1, 9, 70, 400};

  template<typename T> constexpr auto pick(auto fs, auto fd)
  {
    if constexpr(std::same_as<T, float>) return fs;
    else return fd;
  }

  template<typename T> T              bound(int k) { return 8 * T(k + 2) * eps<T>; }

  constexpr CBLAS_ORDER               orders[] = {CblasColMajor, CblasRowMajor};
  constexpr CBLAS_UPLO                parts[]  = {CblasLower, CblasUpper};
  constexpr CBLAS_TRANSPOSE           ops[]    = {CblasNoTrans, CblasTrans, CblasConjTrans};
  constexpr CBLAS_DIAG                diags[]  = {CblasNonUnit, CblasUnit};
  constexpr CBLAS_SIDE                sides[]  = {CblasLeft, CblasRight};

  template<typename T> std::vector<T> heavy(std::size_t size, int n, unsigned seed)
  {
    auto v = mbs_test::random<T>(size, seed);
    for(auto& e: v) e /= T(n + 1);
    return v;
  }
}

TTS_CASE("dlsym returns the C interface's cblas_ddot, not the one in the BLAS")
{
  TTS_NOT_EQUAL(MEATBALLS(ddot), &::cblas_ddot);
};

TTS_CASE_TPL("The C interface's level 1 functions match the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(int n: vector_ns)
    for(int ix: oracle_incs)
      for(int iy: oracle_incs)
      {
        int const  k  = ix == 0 || iy == 0 ? n : 1;
        auto const x  = mbs_test::random<T>(mbs_test::extent<T>(n, ix), 1);
        auto const y0 = mbs_test::random<T>(mbs_test::extent<T>(n, iy), 2);
        auto       y  = y0;
        auto       yr = y0;

        pick<T>(MEATBALLS(saxpy), MEATBALLS(daxpy))(n, T(0.5), x.data(), ix, y.data(), iy);
        oracle::axpy(n, T(0.5), x.data(), ix, yr.data(), iy);
        TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(k));

        auto xs = x, xr = x;
        y = y0, yr = y0;
        pick<T>(MEATBALLS(srot), MEATBALLS(drot))(n, xs.data(), ix, y.data(), iy, T(0.6), T(0.8));
        oracle::rot(n, xr.data(), ix, yr.data(), iy, T(0.6), T(0.8));
        TTS_LESS_EQUAL(mbs_test::distance(xs, xr), bound<T>(k));
        TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(k));

        T const d  = pick<T>(MEATBALLS(sdot), MEATBALLS(ddot))(n, x.data(), ix, y0.data(), iy);
        T const dr = oracle::dot(n, x.data(), ix, y0.data(), iy);
        TTS_LESS_EQUAL(mbs_test::distance(d, dr), bound<T>(n));

        xs = x, xr = x;
        y = y0, yr = y0;
        pick<T>(MEATBALLS(sswap), MEATBALLS(dswap))(n, xs.data(), ix, y.data(), iy);
        oracle::swap(n, xr.data(), ix, yr.data(), iy);
        TTS_EQUAL(xs, xr);
        TTS_EQUAL(y, yr);

        y = y0, yr = y0;
        pick<T>(MEATBALLS(scopy), MEATBALLS(dcopy))(n, x.data(), ix, y.data(), iy);
        oracle::copy(n, x.data(), ix, yr.data(), iy);
        TTS_EQUAL(y, yr);

        for(T flag: {T(-2), T(-1), T(0), T(1)})
        {
          T const param[] = {flag, T(0.5), T(-0.25), T(0.75), T(1.5)};
          xs = x, xr = x;
          y = y0, yr = y0;
          pick<T>(MEATBALLS(srotm), MEATBALLS(drotm))(n, xs.data(), ix, y.data(), iy, param);
          oracle::rotm(n, xr.data(), ix, yr.data(), iy, param);
          TTS_LESS_EQUAL(mbs_test::distance(xs, xr), bound<T>(k));
          TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(k));
        }
      }
};

TTS_CASE_TPL("The C interface's scal, nrm2, asum, and iamax functions match the BLAS",
             float,
             double)
<typename T>(tts::type<T>)
{
  for(int n: vector_ns)
    for(int inc: {1, 2})
    {
      auto const x0 = mbs_test::random<T>(mbs_test::extent<T>(n, inc), 20);
      auto       x = x0, xr = x0;

      pick<T>(MEATBALLS(sscal), MEATBALLS(dscal))(n, T(-1.5), x.data(), inc);
      oracle::scal(n, T(-1.5), xr.data(), inc);
      TTS_LESS_EQUAL(mbs_test::distance(x, xr), bound<T>(1));

      T const nrm = pick<T>(MEATBALLS(snrm2), MEATBALLS(dnrm2))(n, x0.data(), inc);
      TTS_LESS_EQUAL(mbs_test::distance(nrm, oracle::nrm2(n, x0.data(), inc)), bound<T>(n));

      T const sum = pick<T>(MEATBALLS(sasum), MEATBALLS(dasum))(n, x0.data(), inc);
      TTS_LESS_EQUAL(mbs_test::distance(sum, oracle::asum(n, x0.data(), inc)), bound<T>(n));

      TTS_EQUAL(pick<T>(MEATBALLS(isamax), MEATBALLS(idamax))(n, x0.data(), inc),
                oracle::iamax(n, x0.data(), inc));
    }
};

TTS_CASE("cblas_dsdot matches a sum in long double")
{
  auto const at = [](std::vector<float> const& v, int n, int inc, int i)
  { return v[ std::size_t(inc > 0 ? i : n - 1 - i) * std::size_t(inc > 0 ? inc : -inc) ]; };

  for(int n: vector_ns)
    for(int ix: vector_incs)
      for(int iy: vector_incs)
      {
        auto const  x   = mbs_test::random<float>(mbs_test::extent<float>(n, ix), 21);
        auto const  y   = mbs_test::random<float>(mbs_test::extent<float>(n, iy), 22);
        long double ref = 0, mag = 0;
        for(int i = 0; i < n; ++i)
        {
          long double const p  = static_cast<long double>(at(x, n, ix, i)) * at(y, n, iy, i);
          ref                 += p;
          mag                 += std::abs(p);
        }
        double const err = std::abs(MEATBALLS(dsdot)(n, x.data(), ix, y.data(), iy) - double(ref));
        TTS_LESS_EQUAL(err, double(n + 1) * eps<double> * double(mag));
      }
};

TTS_CASE_TPL("The C interface's rotg and rotmg functions match the BLAS", float, double)
<typename T>(tts::type<T>)
{
  T const pairs[][ 2 ] = {
      {   T(3),   T(4)},
      {   T(0),   T(2)},
      {   T(5),   T(0)},
      {T(-1.5), T(2.5)},
      {T(1e-3),  T(-7)}
  };
  for(auto const& [ a0, b0 ]: pairs)
  {
    T a = a0, b = b0, c = 0, s = 0;
    T ar = a0, br = b0, cr = 0, sr = 0;
    pick<T>(MEATBALLS(srotg), MEATBALLS(drotg))(&a, &b, &c, &s);
    oracle::rotg(&ar, &br, &cr, &sr);
    TTS_LESS_EQUAL(mbs_test::distance(a, ar), bound<T>(1));
    TTS_LESS_EQUAL(mbs_test::distance(b, br), bound<T>(1));
    TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(1));
    TTS_LESS_EQUAL(mbs_test::distance(s, sr), bound<T>(1));
  }

  T const inputs[][ 4 ] = {
      {  T(2), T(3),  T(1.5), T(0.5)},
      {  T(1), T(0),    T(4),   T(2)},
      {T(0.5), T(4), T(0.25),   T(3)},
      { T(-1), T(2),    T(1),   T(1)},
      {  T(1), T(1),    T(1),   T(0)}
  };
  for(auto const& [ d10, d20, x10, y1 ]: inputs)
  {
    T d1 = d10, d2 = d20, x1 = x10, p[ 5 ] = {};
    T d1r = d10, d2r = d20, x1r = x10, pr[ 5 ] = {};
    pick<T>(MEATBALLS(srotmg), MEATBALLS(drotmg))(&d1, &d2, &x1, y1, p);
    oracle::rotmg(&d1r, &d2r, &x1r, y1, pr);
    TTS_LESS_EQUAL(mbs_test::distance(d1, d1r), bound<T>(1));
    TTS_LESS_EQUAL(mbs_test::distance(d2, d2r), bound<T>(1));
    TTS_LESS_EQUAL(mbs_test::distance(x1, x1r), bound<T>(1));
    TTS_EQUAL(p[ 0 ], pr[ 0 ]);
    for(int i = 1; i < 5; ++i) TTS_LESS_EQUAL(mbs_test::distance(p[ i ], pr[ i ]), bound<T>(1));
  }
};

TTS_CASE_TPL("For an increment of 0 or less, scal leaves x unchanged, and asum and iamax return 0",
             float,
             double)
<typename T>(tts::type<T>)
{
  for(int inc: {0, -2})
  {
    auto       x  = mbs_test::random<T>(32, 3);
    auto const x0 = x;
    pick<T>(MEATBALLS(sscal), MEATBALLS(dscal))(9, T(3), x.data(), inc);
    TTS_EQUAL(x, x0);
    TTS_EQUAL(pick<T>(MEATBALLS(sasum), MEATBALLS(dasum))(9, x.data(), inc), T(0));
    TTS_EQUAL(pick<T>(MEATBALLS(isamax), MEATBALLS(idamax))(9, x.data(), inc), std::size_t(0));
  }
};

TTS_CASE_TPL(
    "The C interface's nrm2 returns the norm for a negative increment, and n |x[0]| for a zero one",
    float,
    double)
<typename T>(tts::type<T>)
{
  auto const x    = mbs_test::random<T>(32, 3);
  auto const nrm2 = pick<T>(MEATBALLS(snrm2), MEATBALLS(dnrm2));

  TTS_LESS_EQUAL(mbs_test::distance(nrm2(9, x.data(), -2), nrm2(9, x.data(), 2)), 2 * eps<T>);
  TTS_LESS_EQUAL(mbs_test::distance(nrm2(9, x.data(), 0), T(3) * eve::abs(x[ 0 ])), 4 * eps<T>);
};

TTS_CASE_TPL("The C interface's full-storage functions match the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto o: orders)
    for(auto t: ops)
      for(int n: matrix_ns)
        for(int inc: incs)
        {
          int const  m  = n + 3;
          int const  ld = (o == CblasColMajor ? m : n) + 2;
          auto const a  = mbs_test::random<T>(std::size_t(ld) * (m + n) + 1, 4);
          auto const x  = mbs_test::random<T>(mbs_test::extent<T>(m + n, inc), 5);
          auto const y0 = mbs_test::random<T>(mbs_test::extent<T>(m + n, inc), 6);
          auto       y = y0, yr = y0;

          for(int iy: incs)
          {
            auto const z0 = mbs_test::random<T>(mbs_test::extent<T>(m + n, iy), 23);
            auto       z = z0, zr = z0;
            pick<T>(MEATBALLS(sgemv), MEATBALLS(dgemv))(
                o, t, m, n, T(1.5), a.data(), ld, x.data(), inc, T(0.5), z.data(), iy);
            if(t != CblasNoTrans || n != 0)
              oracle::gemv(o, t, m, n, T(1.5), a.data(), ld, x.data(), inc, T(0.5), zr.data(), iy);
            TTS_LESS_EQUAL(mbs_test::distance(z, zr), bound<T>(m + n));

            auto g = a, gr = a;
            pick<T>(MEATBALLS(sger),
                    MEATBALLS(dger))(o, m, n, T(-0.5), x.data(), inc, z0.data(), iy, g.data(), ld);
            oracle::ger(o, m, n, T(-0.5), x.data(), inc, z0.data(), iy, gr.data(), ld);
            TTS_LESS_EQUAL(mbs_test::distance(g, gr), bound<T>(1));
          }

          int const sl = n + 1;
          for(auto u: parts)
          {
            if(t == CblasNoTrans)
            {
              y = y0, yr = y0;
              pick<T>(MEATBALLS(ssymv), MEATBALLS(dsymv))(
                  o, u, n, T(1.5), a.data(), sl, x.data(), inc, T(0.5), y.data(), inc);
              oracle::symv(o, u, n, T(1.5), a.data(), sl, x.data(), inc, T(0.5), yr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(n));

              auto s = a, sr = a;
              pick<T>(MEATBALLS(ssyr2), MEATBALLS(dsyr2))(
                  o, u, n, T(0.5), x.data(), inc, y0.data(), inc, s.data(), sl);
              oracle::syr2(o, u, n, T(0.5), x.data(), inc, y0.data(), inc, sr.data(), sl);
              TTS_LESS_EQUAL(mbs_test::distance(s, sr), bound<T>(2));

              s = a, sr = a;
              pick<T>(MEATBALLS(ssyr),
                      MEATBALLS(dsyr))(o, u, n, T(0.5), x.data(), inc, s.data(), sl);
              oracle::syr(o, u, n, T(0.5), x.data(), inc, sr.data(), sl);
              TTS_LESS_EQUAL(mbs_test::distance(s, sr), bound<T>(1));
            }

            auto const h = [ & ]
            {
              auto v = heavy<T>(std::size_t(sl) * n + 1, n, 7);
              for(int i = 0; i < n; ++i) v[ std::size_t(i) * (sl + 1) ] = T(2);
              return v;
            }();
            for(auto dg: diags)
            {
              auto v = y0, vr = y0;
              pick<T>(MEATBALLS(strmv),
                      MEATBALLS(dtrmv))(o, u, t, dg, n, h.data(), sl, v.data(), inc);
              oracle::trmv(o, u, t, dg, n, h.data(), sl, vr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(v, vr), bound<T>(n));

              v = y0, vr = y0;
              pick<T>(MEATBALLS(strsv),
                      MEATBALLS(dtrsv))(o, u, t, dg, n, h.data(), sl, v.data(), inc);
              oracle::trsv(o, u, t, dg, n, h.data(), sl, vr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(v, vr), bound<T>(n));
            }
          }
        }
};

TTS_CASE_TPL("The C interface's band functions match the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto o: orders)
    for(auto t: ops)
      for(int n: matrix_ns)
        for(int inc: incs)
        {
          int const  m = n + 2, kl = 2, ku = 3;
          int const  ld = kl + ku + 3;
          auto const a  = mbs_test::random<T>(std::size_t(ld) * (m + n) + 1, 8);
          auto const x  = mbs_test::random<T>(mbs_test::extent<T>(m + n, inc), 9);
          auto const y0 = mbs_test::random<T>(mbs_test::extent<T>(m + n, inc), 10);
          auto       y = y0, yr = y0;

          pick<T>(MEATBALLS(sgbmv), MEATBALLS(dgbmv))(
              o, t, m, n, kl, ku, T(1.5), a.data(), ld, x.data(), inc, T(0.5), y.data(), inc);
          oracle::gbmv(
              o, t, m, n, kl, ku, T(1.5), a.data(), ld, x.data(), inc, T(0.5), yr.data(), inc);
          TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(kl + ku));

          for(auto u: parts)
          {
            if(t == CblasNoTrans)
            {
              y = y0, yr = y0;
              pick<T>(MEATBALLS(ssbmv), MEATBALLS(dsbmv))(
                  o, u, n, ku, T(1.5), a.data(), ld, x.data(), inc, T(0.5), y.data(), inc);
              oracle::sbmv(
                  o, u, n, ku, T(1.5), a.data(), ld, x.data(), inc, T(0.5), yr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(2 * ku));
            }

            auto      h  = heavy<T>(a.size(), 2 * ku, 11);
            int const dr = (o == CblasColMajor) == (u == CblasUpper) ? ku : 0;
            for(int j = 0; j < n; ++j) h[ std::size_t(j) * ld + dr ] = T(2);
            for(auto dg: diags)
            {
              auto v = y0, vr = y0;
              pick<T>(MEATBALLS(stbmv),
                      MEATBALLS(dtbmv))(o, u, t, dg, n, ku, h.data(), ld, v.data(), inc);
              oracle::tbmv(o, u, t, dg, n, ku, h.data(), ld, vr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(v, vr), bound<T>(ku));

              v = y0, vr = y0;
              pick<T>(MEATBALLS(stbsv),
                      MEATBALLS(dtbsv))(o, u, t, dg, n, ku, h.data(), ld, v.data(), inc);
              oracle::tbsv(o, u, t, dg, n, ku, h.data(), ld, vr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(v, vr), bound<T>(n));
            }
          }
        }
};

TTS_CASE_TPL("The C interface's packed functions match the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto o: orders)
    for(auto t: ops)
      for(int n: matrix_ns)
        for(int inc: incs)
          for(auto u: parts)
          {
            std::size_t const size = std::size_t(n) * (n + 1) / 2 + 1;
            auto const        ap   = mbs_test::random<T>(size, 12);
            auto const        x    = mbs_test::random<T>(mbs_test::extent<T>(n, inc), 13);
            auto const        y0   = mbs_test::random<T>(mbs_test::extent<T>(n, inc), 14);
            auto              y = y0, yr = y0;

            if(t == CblasNoTrans)
            {
              pick<T>(MEATBALLS(sspmv), MEATBALLS(dspmv))(
                  o, u, n, T(1.5), ap.data(), x.data(), inc, T(0.5), y.data(), inc);
              oracle::spmv(o, u, n, T(1.5), ap.data(), x.data(), inc, T(0.5), yr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(n));

              auto p = ap, pr = ap;
              pick<T>(MEATBALLS(sspr), MEATBALLS(dspr))(o, u, n, T(0.5), x.data(), inc, p.data());
              oracle::spr(o, u, n, T(0.5), x.data(), inc, pr.data());
              TTS_LESS_EQUAL(mbs_test::distance(p, pr), bound<T>(1));

              p = ap, pr = ap;
              pick<T>(MEATBALLS(sspr2),
                      MEATBALLS(dspr2))(o, u, n, T(0.5), x.data(), inc, y0.data(), inc, p.data());
              oracle::spr2(o, u, n, T(0.5), x.data(), inc, y0.data(), inc, pr.data());
              TTS_LESS_EQUAL(mbs_test::distance(p, pr), bound<T>(2));
            }

            auto h = heavy<T>(size, n, 15);
            for(int i = 0; i < n; ++i)
            {
              bool const        up = (o == CblasColMajor) == (u == CblasUpper);
              std::size_t const k =
                  up ? std::size_t(i) * (i + 3) / 2 : std::size_t(i) * (2 * n - i + 1) / 2;
              h[ k ] = T(2);
            }
            for(auto dg: diags)
            {
              auto v = y0, vr = y0;
              pick<T>(MEATBALLS(stpmv), MEATBALLS(dtpmv))(o, u, t, dg, n, h.data(), v.data(), inc);
              oracle::tpmv(o, u, t, dg, n, h.data(), vr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(v, vr), bound<T>(n));

              v = y0, vr = y0;
              pick<T>(MEATBALLS(stpsv), MEATBALLS(dtpsv))(o, u, t, dg, n, h.data(), v.data(), inc);
              oracle::tpsv(o, u, t, dg, n, h.data(), vr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(v, vr), bound<T>(n));
            }
          }
};

TTS_CASE_TPL("The C interface's level 3 functions match the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto o: orders)
    for(auto t: ops)
      for(int n: ns)
      {
        int const  m = n + 3, k = n + 5;
        int const  ld = m + n + k + 2;
        auto const a  = mbs_test::random<T>(std::size_t(ld) * (m + n + k) + 1, 16);
        auto const b  = mbs_test::random<T>(std::size_t(ld) * (m + n + k) + 1, 17);
        auto const c0 = mbs_test::random<T>(std::size_t(ld) * (m + n + k) + 1, 18);
        auto       c = c0, cr = c0;

        for(auto tb: ops)
        {
          c = c0, cr = c0;
          pick<T>(MEATBALLS(sgemm), MEATBALLS(dgemm))(
              o, t, tb, m, n, k, T(1.5), a.data(), ld, b.data(), ld, T(0.5), c.data(), ld);
          oracle::gemm(
              o, t, tb, m, n, k, T(1.5), a.data(), ld, b.data(), ld, T(0.5), cr.data(), ld);
          TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(k));
        }

        for(auto u: parts)
        {
          c = c0, cr = c0;
          pick<T>(MEATBALLS(ssyrk),
                  MEATBALLS(dsyrk))(o, u, t, n, k, T(1.5), a.data(), ld, T(0.5), c.data(), ld);
          oracle::syrk(o, u, t, n, k, T(1.5), a.data(), ld, T(0.5), cr.data(), ld);
          TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(k));

          c = c0, cr = c0;
          pick<T>(MEATBALLS(ssyr2k), MEATBALLS(dsyr2k))(
              o, u, t, n, k, T(1.5), a.data(), ld, b.data(), ld, T(0.5), c.data(), ld);
          oracle::syr2k(o, u, t, n, k, T(1.5), a.data(), ld, b.data(), ld, T(0.5), cr.data(), ld);
          TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(2 * k));

          for(auto sd: sides)
          {
            int const na = sd == CblasLeft ? m : n;
            if(t == CblasNoTrans)
            {
              c = c0, cr = c0;
              pick<T>(MEATBALLS(ssymm), MEATBALLS(dsymm))(
                  o, sd, u, m, n, T(1.5), a.data(), ld, b.data(), ld, T(0.5), c.data(), ld);
              oracle::symm(
                  o, sd, u, m, n, T(1.5), a.data(), ld, b.data(), ld, T(0.5), cr.data(), ld);
              TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(na));
            }

            auto h = heavy<T>(a.size(), na, 19);
            for(int i = 0; i < na; ++i) h[ std::size_t(i) * (ld + 1) ] = T(2);
            for(auto dg: diags)
            {
              c = c0, cr = c0;
              pick<T>(MEATBALLS(strmm),
                      MEATBALLS(dtrmm))(o, sd, u, t, dg, m, n, T(1.5), h.data(), ld, c.data(), ld);
              oracle::trmm(o, sd, u, t, dg, m, n, T(1.5), h.data(), ld, cr.data(), ld);
              TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(na));

              c = c0, cr = c0;
              pick<T>(MEATBALLS(strsm),
                      MEATBALLS(dtrsm))(o, sd, u, t, dg, m, n, T(1.5), h.data(), ld, c.data(), ld);
              oracle::trsm(o, sd, u, t, dg, m, n, T(1.5), h.data(), ld, cr.data(), ld);
              TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(na));
            }
          }
        }
      }
};
