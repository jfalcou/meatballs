//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "test.hpp"

#include <meatballs/cblas.hpp>

using mbs_test::eps;

namespace
{
  constexpr int                       incs[] = {1, -2};
  constexpr int                       ns[]   = {0, 1, 9, 70};

  template<typename T> constexpr auto pick(auto fs, auto fd)
  {
    if constexpr(std::same_as<T, float>) return fs;
    else return fd;
  }

  template<typename T> T bound(int k) { return 8 * T(k + 2) * eps<T>; }

  mbs::cblas::order      order(CBLAS_ORDER o) { return static_cast<mbs::cblas::order>(o); }
  mbs::cblas::uplo       uplo(CBLAS_UPLO u) { return static_cast<mbs::cblas::uplo>(u); }
  mbs::cblas::transpose  trans(CBLAS_TRANSPOSE t) { return static_cast<mbs::cblas::transpose>(t); }
  mbs::cblas::diag       diag(CBLAS_DIAG d) { return static_cast<mbs::cblas::diag>(d); }
  mbs::cblas::side       side(CBLAS_SIDE s) { return static_cast<mbs::cblas::side>(s); }

  constexpr CBLAS_ORDER  orders[]             = {CblasColMajor, CblasRowMajor};
  constexpr CBLAS_UPLO   parts[]              = {CblasLower, CblasUpper};
  constexpr CBLAS_TRANSPOSE           ops[]   = {CblasNoTrans, CblasTrans};
  constexpr CBLAS_DIAG                diags[] = {CblasNonUnit, CblasUnit};
  constexpr CBLAS_SIDE                sides[] = {CblasLeft, CblasRight};

  template<typename T> std::vector<T> heavy(std::size_t size, int n, unsigned seed)
  {
    auto v = mbs_test::random<T>(size, seed);
    for(auto& e: v) e /= T(n + 1);
    return v;
  }
}

TTS_CASE_TPL("Check the level 1 routines of mbs::cblas against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(int n: ns)
    for(int ix: incs)
      for(int iy: incs)
      {
        auto const x  = mbs_test::random<T>(mbs_test::extent<T>(n, ix), 1);
        auto const y0 = mbs_test::random<T>(mbs_test::extent<T>(n, iy), 2);
        auto       y  = y0;
        auto       yr = y0;

        pick<T>(mbs::cblas::saxpy, mbs::cblas::daxpy)(n, T(0.5), x.data(), ix, y.data(), iy);
        oracle::axpy(n, T(0.5), x.data(), ix, yr.data(), iy);
        TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(1));

        auto xs = x, xr = x;
        y = y0, yr = y0;
        pick<T>(mbs::cblas::srot, mbs::cblas::drot)(n, xs.data(), ix, y.data(), iy, T(0.6), T(0.8));
        oracle::rot(n, xr.data(), ix, yr.data(), iy, T(0.6), T(0.8));
        TTS_LESS_EQUAL(mbs_test::distance(xs, xr), bound<T>(1));
        TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(1));

        T const d  = pick<T>(mbs::cblas::sdot, mbs::cblas::ddot)(n, x.data(), ix, y0.data(), iy);
        T const dr = oracle::dot(n, x.data(), ix, y0.data(), iy);
        TTS_LESS_EQUAL(mbs_test::distance(d, dr), bound<T>(n));
      }
};

TTS_CASE_TPL("Check mbs::cblas on increments that are not positive", float, double)
<typename T>(tts::type<T>)
{
  for(int inc: {0, -2})
  {
    auto       x  = mbs_test::random<T>(32, 3);
    auto const x0 = x;
    pick<T>(mbs::cblas::sscal, mbs::cblas::dscal)(9, T(3), x.data(), inc);
    TTS_EQUAL(x, x0);
    TTS_EQUAL(pick<T>(mbs::cblas::sasum, mbs::cblas::dasum)(9, x.data(), inc), T(0));
    TTS_EQUAL(pick<T>(mbs::cblas::isamax, mbs::cblas::idamax)(9, x.data(), inc), std::size_t(0));
  }
};

TTS_CASE_TPL("Check mbs::cblas::snrm2 and mbs::cblas::dnrm2 on increments that are not positive",
             float,
             double)
<typename T>(tts::type<T>)
{
  auto const x    = mbs_test::random<T>(32, 3);
  auto const nrm2 = pick<T>(mbs::cblas::snrm2, mbs::cblas::dnrm2);

  TTS_LESS_EQUAL(mbs_test::distance(nrm2(9, x.data(), -2), nrm2(9, x.data(), 2)), 2 * eps<T>);
  TTS_LESS_EQUAL(mbs_test::distance(nrm2(9, x.data(), 0), T(3) * eve::abs(x[ 0 ])), 4 * eps<T>);
};

TTS_CASE_TPL("Check the full storage routines of mbs::cblas against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto o: orders)
    for(auto t: ops)
      for(int n: ns)
        for(int inc: incs)
        {
          int const  m  = n + 3;
          int const  ld = (o == CblasColMajor ? m : n) + 2;
          auto const a  = mbs_test::random<T>(std::size_t(ld) * (m + n) + 1, 4);
          auto const x  = mbs_test::random<T>(mbs_test::extent<T>(m + n, inc), 5);
          auto const y0 = mbs_test::random<T>(mbs_test::extent<T>(m + n, inc), 6);
          auto       y = y0, yr = y0;

          pick<T>(mbs::cblas::sgemv, mbs::cblas::dgemv)(
              order(o), trans(t), m, n, T(1.5), a.data(), ld, x.data(), inc, T(0.5), y.data(), inc);
          oracle::gemv(o, t, m, n, T(1.5), a.data(), ld, x.data(), inc, T(0.5), yr.data(), inc);
          TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(m + n));

          auto g = a, gr = a;
          pick<T>(mbs::cblas::sger, mbs::cblas::dger)(
              order(o), m, n, T(-0.5), x.data(), inc, y0.data(), inc, g.data(), ld);
          oracle::ger(o, m, n, T(-0.5), x.data(), inc, y0.data(), inc, gr.data(), ld);
          TTS_LESS_EQUAL(mbs_test::distance(g, gr), bound<T>(1));

          int const sl = n + 1;
          for(auto u: parts)
          {
            y = y0, yr = y0;
            pick<T>(mbs::cblas::ssymv, mbs::cblas::dsymv)(
                order(o), uplo(u), n, T(1.5), a.data(), sl, x.data(), inc, T(0.5), y.data(), inc);
            oracle::symv(o, u, n, T(1.5), a.data(), sl, x.data(), inc, T(0.5), yr.data(), inc);
            TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(n));

            auto s = a, sr = a;
            pick<T>(mbs::cblas::ssyr2, mbs::cblas::dsyr2)(
                order(o), uplo(u), n, T(0.5), x.data(), inc, y0.data(), inc, s.data(), sl);
            oracle::syr2(o, u, n, T(0.5), x.data(), inc, y0.data(), inc, sr.data(), sl);
            TTS_LESS_EQUAL(mbs_test::distance(s, sr), bound<T>(2));

            auto const h = [ & ]
            {
              auto v = heavy<T>(std::size_t(sl) * n + 1, n, 7);
              for(int i = 0; i < n; ++i) v[ std::size_t(i) * (sl + 1) ] = T(2);
              return v;
            }();
            for(auto dg: diags)
            {
              auto v = y0, vr = y0;
              pick<T>(mbs::cblas::strsv, mbs::cblas::dtrsv)(
                  order(o), uplo(u), trans(t), diag(dg), n, h.data(), sl, v.data(), inc);
              oracle::trsv(o, u, t, dg, n, h.data(), sl, vr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(v, vr), bound<T>(n));
            }
          }
        }
};

TTS_CASE_TPL("Check the band routines of mbs::cblas against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto o: orders)
    for(auto t: ops)
      for(int n: ns)
        for(int inc: incs)
        {
          int const  m = n + 2, kl = 2, ku = 3;
          int const  ld = kl + ku + 3;
          auto const a  = mbs_test::random<T>(std::size_t(ld) * (m + n) + 1, 8);
          auto const x  = mbs_test::random<T>(mbs_test::extent<T>(m + n, inc), 9);
          auto const y0 = mbs_test::random<T>(mbs_test::extent<T>(m + n, inc), 10);
          auto       y = y0, yr = y0;

          pick<T>(mbs::cblas::sgbmv, mbs::cblas::dgbmv)(order(o),
                                                        trans(t),
                                                        m,
                                                        n,
                                                        kl,
                                                        ku,
                                                        T(1.5),
                                                        a.data(),
                                                        ld,
                                                        x.data(),
                                                        inc,
                                                        T(0.5),
                                                        y.data(),
                                                        inc);
          oracle::gbmv(
              o, t, m, n, kl, ku, T(1.5), a.data(), ld, x.data(), inc, T(0.5), yr.data(), inc);
          TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(kl + ku));

          for(auto u: parts)
          {
            y = y0, yr = y0;
            pick<T>(mbs::cblas::ssbmv, mbs::cblas::dsbmv)(order(o),
                                                          uplo(u),
                                                          n,
                                                          ku,
                                                          T(1.5),
                                                          a.data(),
                                                          ld,
                                                          x.data(),
                                                          inc,
                                                          T(0.5),
                                                          y.data(),
                                                          inc);
            oracle::sbmv(o, u, n, ku, T(1.5), a.data(), ld, x.data(), inc, T(0.5), yr.data(), inc);
            TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(2 * ku));

            auto      h  = heavy<T>(a.size(), 2 * ku, 11);
            int const dr = (o == CblasColMajor) == (u == CblasUpper) ? ku : 0;
            for(int j = 0; j < n; ++j) h[ std::size_t(j) * ld + dr ] = T(2);
            for(auto dg: diags)
            {
              auto v = y0, vr = y0;
              pick<T>(mbs::cblas::stbmv, mbs::cblas::dtbmv)(
                  order(o), uplo(u), trans(t), diag(dg), n, ku, h.data(), ld, v.data(), inc);
              oracle::tbmv(o, u, t, dg, n, ku, h.data(), ld, vr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(v, vr), bound<T>(ku));

              v = y0, vr = y0;
              pick<T>(mbs::cblas::stbsv, mbs::cblas::dtbsv)(
                  order(o), uplo(u), trans(t), diag(dg), n, ku, h.data(), ld, v.data(), inc);
              oracle::tbsv(o, u, t, dg, n, ku, h.data(), ld, vr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(v, vr), bound<T>(n));
            }
          }
        }
};

TTS_CASE_TPL("Check the packed routines of mbs::cblas against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto o: orders)
    for(auto t: ops)
      for(int n: ns)
        for(int inc: incs)
          for(auto u: parts)
          {
            std::size_t const size = std::size_t(n) * (n + 1) / 2 + 1;
            auto const        ap   = mbs_test::random<T>(size, 12);
            auto const        x    = mbs_test::random<T>(mbs_test::extent<T>(n, inc), 13);
            auto const        y0   = mbs_test::random<T>(mbs_test::extent<T>(n, inc), 14);
            auto              y = y0, yr = y0;

            pick<T>(mbs::cblas::sspmv, mbs::cblas::dspmv)(
                order(o), uplo(u), n, T(1.5), ap.data(), x.data(), inc, T(0.5), y.data(), inc);
            oracle::spmv(o, u, n, T(1.5), ap.data(), x.data(), inc, T(0.5), yr.data(), inc);
            TTS_LESS_EQUAL(mbs_test::distance(y, yr), bound<T>(n));

            auto p = ap, pr = ap;
            pick<T>(mbs::cblas::sspr,
                    mbs::cblas::dspr)(order(o), uplo(u), n, T(0.5), x.data(), inc, p.data());
            oracle::spr(o, u, n, T(0.5), x.data(), inc, pr.data());
            TTS_LESS_EQUAL(mbs_test::distance(p, pr), bound<T>(1));

            p = ap, pr = ap;
            pick<T>(mbs::cblas::sspr2, mbs::cblas::dspr2)(
                order(o), uplo(u), n, T(0.5), x.data(), inc, y0.data(), inc, p.data());
            oracle::spr2(o, u, n, T(0.5), x.data(), inc, y0.data(), inc, pr.data());
            TTS_LESS_EQUAL(mbs_test::distance(p, pr), bound<T>(2));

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
              pick<T>(mbs::cblas::stpmv, mbs::cblas::dtpmv)(
                  order(o), uplo(u), trans(t), diag(dg), n, h.data(), v.data(), inc);
              oracle::tpmv(o, u, t, dg, n, h.data(), vr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(v, vr), bound<T>(n));

              v = y0, vr = y0;
              pick<T>(mbs::cblas::stpsv, mbs::cblas::dtpsv)(
                  order(o), uplo(u), trans(t), diag(dg), n, h.data(), v.data(), inc);
              oracle::tpsv(o, u, t, dg, n, h.data(), vr.data(), inc);
              TTS_LESS_EQUAL(mbs_test::distance(v, vr), bound<T>(n));
            }
          }
};

TTS_CASE_TPL("Check the level 3 routines of mbs::cblas against the BLAS", float, double)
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

        pick<T>(mbs::cblas::sgemm,
                mbs::cblas::dgemm)(order(o),
                                   trans(t),
                                   trans(t == CblasNoTrans ? CblasTrans : CblasNoTrans),
                                   m,
                                   n,
                                   k,
                                   T(1.5),
                                   a.data(),
                                   ld,
                                   b.data(),
                                   ld,
                                   T(0.5),
                                   c.data(),
                                   ld);
        oracle::gemm(o,
                     t,
                     t == CblasNoTrans ? CblasTrans : CblasNoTrans,
                     m,
                     n,
                     k,
                     T(1.5),
                     a.data(),
                     ld,
                     b.data(),
                     ld,
                     T(0.5),
                     cr.data(),
                     ld);
        TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(k));

        for(auto u: parts)
        {
          c = c0, cr = c0;
          pick<T>(mbs::cblas::ssyrk, mbs::cblas::dsyrk)(
              order(o), uplo(u), trans(t), n, k, T(1.5), a.data(), ld, T(0.5), c.data(), ld);
          oracle::syrk(o, u, t, n, k, T(1.5), a.data(), ld, T(0.5), cr.data(), ld);
          TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(k));

          c = c0, cr = c0;
          pick<T>(mbs::cblas::ssyr2k, mbs::cblas::dsyr2k)(order(o),
                                                          uplo(u),
                                                          trans(t),
                                                          n,
                                                          k,
                                                          T(1.5),
                                                          a.data(),
                                                          ld,
                                                          b.data(),
                                                          ld,
                                                          T(0.5),
                                                          c.data(),
                                                          ld);
          oracle::syr2k(o, u, t, n, k, T(1.5), a.data(), ld, b.data(), ld, T(0.5), cr.data(), ld);
          TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(2 * k));

          for(auto sd: sides)
          {
            int const na = sd == CblasLeft ? m : n;
            c = c0, cr = c0;
            pick<T>(mbs::cblas::ssymm, mbs::cblas::dsymm)(order(o),
                                                          side(sd),
                                                          uplo(u),
                                                          m,
                                                          n,
                                                          T(1.5),
                                                          a.data(),
                                                          ld,
                                                          b.data(),
                                                          ld,
                                                          T(0.5),
                                                          c.data(),
                                                          ld);
            oracle::symm(o, sd, u, m, n, T(1.5), a.data(), ld, b.data(), ld, T(0.5), cr.data(), ld);
            TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(na));

            auto h = heavy<T>(a.size(), na, 19);
            for(int i = 0; i < na; ++i) h[ std::size_t(i) * (ld + 1) ] = T(2);
            for(auto dg: diags)
            {
              c = c0, cr = c0;
              pick<T>(mbs::cblas::strmm, mbs::cblas::dtrmm)(order(o),
                                                            side(sd),
                                                            uplo(u),
                                                            trans(t),
                                                            diag(dg),
                                                            m,
                                                            n,
                                                            T(1.5),
                                                            h.data(),
                                                            ld,
                                                            c.data(),
                                                            ld);
              oracle::trmm(o, sd, u, t, dg, m, n, T(1.5), h.data(), ld, cr.data(), ld);
              TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(na));

              c = c0, cr = c0;
              pick<T>(mbs::cblas::strsm, mbs::cblas::dtrsm)(order(o),
                                                            side(sd),
                                                            uplo(u),
                                                            trans(t),
                                                            diag(dg),
                                                            m,
                                                            n,
                                                            T(1.5),
                                                            h.data(),
                                                            ld,
                                                            c.data(),
                                                            ld);
              oracle::trsm(o, sd, u, t, dg, m, n, T(1.5), h.data(), ld, cr.data(), ld);
              TTS_LESS_EQUAL(mbs_test::distance(c, cr), bound<T>(na));
            }
          }
        }
      }
};
