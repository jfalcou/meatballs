//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#undef NDEBUG
#include "test.hpp"

#include <array>
#include <span>
#include <vector>

TTS_CASE("A level 1 routine reports vectors of different sizes")
{
  std::vector<double>         x(3, 1.), y(4, 1.);
  std::vector<float>          xf(3, 1.f), yf(4, 1.f);
  std::array<double, 5> const p {-1., 1., 0., 0., 1.};
  auto const                  sx = std::span(x);
  auto const                  sy = std::span(y);

  TTS_THROW(mbs::axpy(2., sx, sy), report);
  TTS_THROW(mbs::copy(sx, sy), report);
  TTS_THROW(mbs::swap(sx, sy), report);
  TTS_THROW(mbs::dot(sx, sy), report);
  TTS_THROW(mbs::rot(sx, sy, 1., 0.), report);
  TTS_THROW(mbs::rotm(sx, sy, p), report);
  TTS_THROW(mbs::dsdot(std::span(xf), std::span(yf)), report);
  TTS_NO_THROW(mbs::axpy(2., sx, sy.first(3)));
};

TTS_CASE("A level 2 routine reports a size, a stride of zero, or a matrix that is not square")
{
  std::vector<double>    a(6, 1.), x(3, 1.), y(3, 1.);
  mbs::matrix_view const g(a.data(), 3, 2, mbs::layout::col_major);
  mbs::matrix_view const s(a.data(), 2, 2, mbs::layout::col_major);
  auto const             x2 = std::span(x).first(2);

  TTS_THROW(mbs::gemv(1., g, std::span(x), 0., std::span(y)), report);
  TTS_THROW(mbs::gemv(1., g, mbs::vector_view(x.data(), 2, 0), 0., std::span(y)), report);
  TTS_THROW(mbs::ger(1., std::span(x), std::span(y), g), report);
  TTS_THROW(mbs::symv(1., mbs::lower(g), x2, 0., std::span(y).first(3)), report);
  TTS_THROW(mbs::trsv(mbs::upper(s), std::span(x)), report);
  TTS_THROW(mbs::syr(1., std::span(x), mbs::lower(s)), report);
  TTS_NO_THROW(mbs::gemv(1., g, x2, 0., std::span(y)));
};

TTS_CASE("A view reports a negative extent, a short leading dimension, or a narrow band storage")
{
  std::vector<double>    a(9, 1.);
  mbs::matrix_view const storage(a.data(), 2, 3, mbs::layout::col_major);

  TTS_THROW(mbs::vector_view(a.data(), -1), report);
  TTS_THROW(mbs::matrix_view(a.data(), 3, 3, mbs::layout::col_major, 2), report);
  TTS_THROW(mbs::matrix_view(a.data(), -1, 3, 1, 3), report);
  TTS_THROW(mbs::band(storage, 3, 3, 1, 1), report);
  TTS_THROW(mbs::band(storage, 3, 3, -1, 2), report);
  TTS_THROW(mbs::packed(a.data(), -1), report);
  TTS_NO_THROW(mbs::band(storage, 3, 3, 1, 0));
};

TTS_CASE("A CBLAS function reports the arguments that the reference passes to xerbla")
{
  using mbs::cblas::order;
  using mbs::cblas::transpose;
  std::vector<double> a(16, 1.), x(4, 1.), y(4, 1.);

  TTS_THROW(mbs::cblas::dgemv(order::col_major,
                              transpose::no_trans,
                              4,
                              4,
                              1.,
                              a.data(),
                              3,
                              x.data(),
                              1,
                              0.,
                              y.data(),
                              1),
            report);
  TTS_THROW(mbs::cblas::dgemv(order::col_major,
                              transpose::no_trans,
                              4,
                              4,
                              1.,
                              a.data(),
                              4,
                              x.data(),
                              0,
                              0.,
                              y.data(),
                              1),
            report);
  TTS_THROW(mbs::cblas::dtrsv(order::row_major,
                              mbs::cblas::uplo::lower,
                              transpose::no_trans,
                              mbs::cblas::diag::non_unit,
                              -1,
                              a.data(),
                              4,
                              x.data(),
                              1),
            report);
  TTS_NO_THROW(mbs::cblas::dgemv(
      order::col_major, transpose::no_trans, 4, 4, 1., a.data(), 4, x.data(), 1, 0., y.data(), 1));
};
