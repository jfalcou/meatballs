//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#include "test.hpp"

#include <array>
#include <cmath>
#include <limits>
#include <span>
#include <vector>

using mbs_test::eps;

TTS_CASE_TPL("Check mbs::swap, mbs::copy, mbs::scal, and mbs::axpy against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto n: mbs_test::sizes)
    for(auto ix: mbs_test::strides)
      for(auto iy: mbs_test::strides)
      {
        auto       x  = mbs_test::random<T>(mbs_test::extent<T>(n, ix), 1);
        auto       y  = mbs_test::random<T>(mbs_test::extent<T>(n, iy), 2);
        auto       rx = x;
        auto       ry = y;
        auto const in = static_cast<int>(n);

        mbs::swap(mbs_test::view(x, n, ix), mbs_test::view(y, n, iy));
        oracle::swap(in, rx.data(), ix, ry.data(), iy);
        TTS_EQUAL(x, rx);
        TTS_EQUAL(y, ry);

        mbs::copy(mbs_test::view(x, n, ix), mbs_test::view(y, n, iy));
        oracle::copy(in, rx.data(), ix, ry.data(), iy);
        TTS_EQUAL(y, ry);

        mbs::axpy(T(0.75), mbs_test::view(x, n, ix), mbs_test::view(y, n, iy));
        oracle::axpy(in, T(0.75), rx.data(), ix, ry.data(), iy);
        TTS_LESS_EQUAL(mbs_test::distance(y, ry), 4 * eps<T>);

        if(ix > 0)
        {
          mbs::scal(T(-1.5), mbs_test::view(x, n, ix));
          oracle::scal(in, T(-1.5), rx.data(), ix);
          TTS_EQUAL(x, rx);
        }
      }
};

TTS_CASE_TPL("Check mbs::dot, mbs::nrm2, mbs::asum, and mbs::iamax against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  for(auto n: mbs_test::sizes)
    for(auto ix: mbs_test::strides)
      for(auto iy: mbs_test::strides)
      {
        auto       x     = mbs_test::random<T>(mbs_test::extent<T>(n, ix), 3);
        auto       y     = mbs_test::random<T>(mbs_test::extent<T>(n, iy), 4);
        auto const in    = static_cast<int>(n);
        auto const bound = 2 * (n + 1) * eps<T>;

        TTS_LESS_EQUAL(
            mbs_test::distance(mbs::dot(mbs_test::view(x, n, ix), mbs_test::view(y, n, iy)),
                               oracle::dot(in, x.data(), ix, y.data(), iy)),
            bound);

        if(ix > 0)
        {
          auto const v = mbs_test::view(x, n, ix);
          TTS_LESS_EQUAL(mbs_test::distance(mbs::nrm2(v), oracle::nrm2(in, x.data(), ix)), bound);
          TTS_LESS_EQUAL(mbs_test::distance(mbs::asum(v), oracle::asum(in, x.data(), ix)), bound);
          TTS_EQUAL(static_cast<std::size_t>(mbs::iamax(v)), oracle::iamax(in, x.data(), ix));
        }
      }
};

TTS_CASE_TPL("Check the contiguous level 1 routines on vectors split into blocks", float, double)
<typename T>(tts::type<T>)
{
  std::ptrdiff_t const n     = 3 * mbs::detail::vector_threshold + 5;
  auto const           in    = static_cast<int>(n);
  auto const           bound = 8 * std::sqrt(double(n)) * eps<T>;
  auto                 x     = mbs_test::random<T>(static_cast<std::size_t>(n), 5);
  auto                 y     = mbs_test::random<T>(static_cast<std::size_t>(n), 6);
  auto                 rx    = x;
  auto                 ry    = y;

  TTS_LESS_EQUAL(mbs_test::distance(mbs::dot(std::span(x), std::span(y)),
                                    oracle::dot(in, x.data(), 1, y.data(), 1)),
                 bound);
  TTS_LESS_EQUAL(mbs_test::distance(mbs::nrm2(std::span(x)), oracle::nrm2(in, x.data(), 1)), bound);
  TTS_LESS_EQUAL(mbs_test::distance(mbs::asum(std::span(x)), oracle::asum(in, x.data(), 1)), bound);

  mbs::axpy(T(0.75), std::span(x), std::span(y));
  oracle::axpy(in, T(0.75), rx.data(), 1, ry.data(), 1);
  TTS_LESS_EQUAL(mbs_test::distance(y, ry), 4 * eps<T>);

  mbs::scal(T(-1.5), std::span(x));
  oracle::scal(in, T(-1.5), rx.data(), 1);
  TTS_EQUAL(x, rx);
};

TTS_CASE("Check mbs::dsdot against a sum in long double")
{
  for(auto n: mbs_test::sizes)
    for(auto ix: mbs_test::strides)
    {
      auto        x   = mbs_test::random<float>(mbs_test::extent<float>(n, ix), 5);
      auto        y   = mbs_test::random<float>(mbs_test::extent<float>(n, 1), 6);
      auto const  vx  = mbs_test::view(x, n, ix);
      long double ref = 0, mag = 0;
      for(std::ptrdiff_t i = 0; i < n; ++i)
      {
        long double const p  = static_cast<long double>(vx[ i ]) * y[ std::size_t(i) ];
        ref                 += p;
        mag                 += std::abs(p);
      }
      double const err = std::abs(mbs::dsdot(vx, mbs_test::view(y, n, 1)) - double(ref));
      TTS_LESS_EQUAL(err, double(n + 1) * eps<double> * double(mag));
    }
};

TTS_CASE("Check that mbs::iamax returns the first of several largest magnitudes")
{
  std::vector<double> x {1., -3., 2., 3., -3.};
  TTS_EQUAL(mbs::iamax(mbs::vector_view<double>(x.data(), 5)), 1);
};

TTS_CASE_TPL("Check mbs::nrm2 and mbs::iamax on NaN and infinite elements", float, double)
<typename T>(tts::type<T>)
{
  auto const inf = std::numeric_limits<T>::infinity();
  auto const nan = std::numeric_limits<T>::quiet_NaN();
  for(std::ptrdiff_t st: {1, 2})
  {
    std::vector<T> x(2 * 37, T(1));
    auto const     v = mbs::vector_view<T>(x.data(), 37, st);

    v[ 10 ]          = -inf;
    TTS_EQUAL(mbs::nrm2(v), inf);
    TTS_EQUAL(mbs::iamax(v), std::ptrdiff_t {10});

    v[ 30 ] = nan;
    TTS_EXPECT(std::isnan(mbs::nrm2(v)));
    TTS_EQUAL(mbs::iamax(v), std::ptrdiff_t {30});

    v[ 5 ] = nan;
    TTS_EQUAL(mbs::iamax(v), std::ptrdiff_t {5});
  }
};

TTS_CASE("Check mbs::nrm2 on magnitudes near the limits of double")
{
  for(std::ptrdiff_t st: {1, 3})
    for(double m: {1e-300, 1e300})
    {
      std::vector<double> x(3 * 40, m);
      auto const          v = mbs::vector_view<double>(x.data(), 40, st);
      TTS_LESS_EQUAL(mbs_test::distance(mbs::nrm2(v), std::sqrt(40.) * m), 4 * eps<double>);
    }

  std::vector<double> mixed(40, 0.);
  mixed[ 3 ]  = 3.;
  mixed[ 17 ] = 4.;
  mixed[ 25 ] = 1e-300;
  TTS_LESS_EQUAL(mbs_test::distance(mbs::nrm2(std::span(mixed)), 5.), 2 * eps<double>);
  mixed[ 30 ] = 1e300;
  TTS_LESS_EQUAL(mbs_test::distance(mbs::nrm2(std::span(mixed)), 1e300), 2 * eps<double>);
};

TTS_CASE_TPL("Check mbs::rotg on components whose sum overflows", float, double)
<typename T>(tts::type<T>)
{
  T const big = T(0.6) * std::numeric_limits<T>::max();
  T       a = big, b = big, c = 0, s = 0;
  mbs::rotg(a, b, c, s);
  TTS_LESS_EQUAL(mbs_test::distance(a, std::sqrt(T(2)) * big), 4 * eps<T>);
  TTS_LESS_EQUAL(mbs_test::distance(c, T(1) / std::sqrt(T(2))), 4 * eps<T>);
  TTS_LESS_EQUAL(mbs_test::distance(s, T(1) / std::sqrt(T(2))), 4 * eps<T>);
};

TTS_CASE_TPL("Check mbs::rotg on a zero first component", float, double)
<typename T>(tts::type<T>)
{
  T a = T(0), b = T(-1), c = T(2), s = T(2);
  mbs::rotg(a, b, c, s);
  TTS_EQUAL(c, T(0));
  TTS_EXPECT(!std::signbit(c));
  TTS_EQUAL(s, T(1));
  TTS_EQUAL(a, T(-1));
  TTS_EQUAL(b, T(1));
};

TTS_CASE_TPL("Check mbs::rotmg on a second weight rescaled twice", float, double)
<typename T>(tts::type<T>)
{
  T                d1 = T(1), d2 = T(1e-20), x1 = T(1);
  std::array<T, 5> p {};
  mbs::rotmg(d1, d2, x1, T(1), std::span<T, 5>(p));
  TTS_EQUAL(p[ 0 ], T(-1));
  TTS_EQUAL(p[ 1 ], T(1));
  TTS_EQUAL(p[ 2 ], -T(0x1p-24));
  TTS_EQUAL(p[ 3 ], T(1e-20));
  TTS_EQUAL(p[ 4 ], T(0x1p-24));
  TTS_EQUAL(d1, T(1));
  TTS_EQUAL(d2, T(1e-20) * T(0x1p48));
  TTS_EQUAL(x1, T(1));
};

TTS_CASE_TPL("Check that mbs::scal by zero keeps NaN and infinite elements as NaN", float, double)
<typename T>(tts::type<T>)
{
  T const nan = std::numeric_limits<T>::quiet_NaN();
  T const inf = std::numeric_limits<T>::infinity();
  for(std::ptrdiff_t inc: {1, 2})
  {
    std::vector<T> x(std::size_t(37 * inc), T(3));
    for(std::ptrdiff_t i: {3, 20, 36}) x[ std::size_t(i * inc) ] = i == 20 ? inf : nan;
    mbs::scal(T(0), mbs_test::view(x, 37, inc));
    for(std::ptrdiff_t i = 0; i < 37; ++i)
    {
      T const e = x[ std::size_t(i * inc) ];
      if(i == 3 || i == 20 || i == 36) TTS_EXPECT(std::isnan(e));
      else TTS_EQUAL(e, T(0));
    }
  }
};

TTS_CASE_TPL("Check mbs::rot and mbs::rotm against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  std::array<std::array<T, 5>, 4> const params {
      {{-2, 0, 0, 0, 0},
       {-1, T(0.5), T(-0.25), T(1.5), T(0.75)},
       {0, 0, T(-0.25), T(1.5), 0},
       {1, T(0.5), 0, 0, T(0.75)}}
  };

  for(auto n: mbs_test::sizes)
    for(auto ix: mbs_test::strides)
      for(auto iy: mbs_test::strides)
      {
        auto       x  = mbs_test::random<T>(mbs_test::extent<T>(n, ix), 7);
        auto       y  = mbs_test::random<T>(mbs_test::extent<T>(n, iy), 8);
        auto       rx = x;
        auto       ry = y;
        auto const in = static_cast<int>(n);

        mbs::rot(mbs_test::view(x, n, ix), mbs_test::view(y, n, iy), T(0.6), T(0.8));
        oracle::rot(in, rx.data(), ix, ry.data(), iy, T(0.6), T(0.8));
        TTS_LESS_EQUAL(mbs_test::distance(x, rx), 4 * eps<T>);
        TTS_LESS_EQUAL(mbs_test::distance(y, ry), 4 * eps<T>);

        for(auto const& p: params)
        {
          mbs::rotm(mbs_test::view(x, n, ix), mbs_test::view(y, n, iy), std::span<T const, 5>(p));
          oracle::rotm(in, rx.data(), ix, ry.data(), iy, p.data());
          TTS_LESS_EQUAL(mbs_test::distance(x, rx), 8 * eps<T>);
          TTS_LESS_EQUAL(mbs_test::distance(y, ry), 8 * eps<T>);
        }
      }
};

TTS_CASE_TPL("Check mbs::rotg and mbs::rotmg against the BLAS", float, double)
<typename T>(tts::type<T>)
{
  auto const v = mbs_test::random<T>(64, 9);
  for(std::size_t k = 0; k + 1 < v.size(); k += 2)
  {
    T a = v[ k ], b = v[ k + 1 ], c = 0, s = 0;
    T ra = a, rb = b, rc = 0, rs = 0;
    mbs::rotg(a, b, c, s);
    oracle::rotg(&ra, &rb, &rc, &rs);
    TTS_LESS_EQUAL(mbs_test::distance(a, ra), 4 * eps<T>);
    TTS_LESS_EQUAL(mbs_test::distance(b, rb), 4 * eps<T>);
    TTS_LESS_EQUAL(mbs_test::distance(c, rc), 4 * eps<T>);
    TTS_LESS_EQUAL(mbs_test::distance(s, rs), 4 * eps<T>);

    T d1 = T(1) + std::abs(v[ k ]), d2 = T(2) * std::abs(v[ k + 1 ]), x1 = v[ k + 1 ];
    T rd1 = d1, rd2 = d2, rx1 = x1;
    std::array<T, 5> p {}, rp {};
    mbs::rotmg(d1, d2, x1, v[ k ], std::span<T, 5>(p));
    oracle::rotmg(&rd1, &rd2, &rx1, v[ k ], rp.data());
    TTS_EQUAL(p[ 0 ], rp[ 0 ]);
    TTS_LESS_EQUAL(mbs_test::distance(d1, rd1), 4 * eps<T>);
    TTS_LESS_EQUAL(mbs_test::distance(d2, rd2), 4 * eps<T>);
    TTS_LESS_EQUAL(mbs_test::distance(x1, rx1), 4 * eps<T>);
  }
};
