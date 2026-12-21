//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <meatballs/cblas.h>
#include <tts/tts.hpp>

#include <vector>

#include "fortran.hpp"
#include "mbs_config.hpp"

TTS_CASE("A CBLAS function reports the arguments for which the reference calls xerbla")
{
  std::vector<double> a(16, 1.), b(16, 1.), c(16, 1.), x(4, 1.), y(4, 1.);

  TTS_THROW(
      cblas_dgemv(CblasColMajor, CblasNoTrans, 4, 4, 1., a.data(), 3, x.data(), 1, 0., y.data(), 1),
      report);
  TTS_THROW(
      cblas_dgemv(CblasColMajor, CblasNoTrans, 4, 4, 1., a.data(), 4, x.data(), 0, 0., y.data(), 1),
      report);
  TTS_THROW(
      cblas_dtrsv(
          CblasRowMajor, CblasLower, CblasNoTrans, CblasNonUnit, -1, a.data(), 4, x.data(), 1),
      report);
  TTS_THROW(
      cblas_dgbmv(
          CblasColMajor, CblasNoTrans, 4, 4, 1, 1, 1., a.data(), 2, x.data(), 1, 0., y.data(), 1),
      report);
  TTS_THROW(
      cblas_dgbmv(
          CblasRowMajor, CblasNoTrans, 4, 4, 1, 1, 1., a.data(), 2, x.data(), 1, 0., y.data(), 1),
      report);
  TTS_THROW(
      cblas_dgbmv(
          CblasColMajor, CblasNoTrans, 4, 4, -1, 1, 1., a.data(), 3, x.data(), 1, 0., y.data(), 1),
      report);
  TTS_THROW(cblas_dgemm(CblasColMajor,
                        CblasTrans,
                        CblasNoTrans,
                        4,
                        4,
                        2,
                        1.,
                        a.data(),
                        1,
                        b.data(),
                        2,
                        0.,
                        c.data(),
                        4),
            report);
  TTS_THROW(cblas_dtrsm(CblasColMajor,
                        CblasRight,
                        CblasLower,
                        CblasNoTrans,
                        CblasNonUnit,
                        4,
                        2,
                        1.,
                        a.data(),
                        1,
                        b.data(),
                        4),
            report);
  TTS_NO_THROW(cblas_dgemv(
      CblasColMajor, CblasNoTrans, 4, 4, 1., a.data(), 4, x.data(), 1, 0., y.data(), 1));
};

TTS_CASE("A CBLAS function reports an enumeration argument outside its enumerators")
{
  std::vector<double> a(16, 1.), b(16, 1.), x(4, 1.), y(4, 1.);
  auto const          layout = static_cast<CBLAS_ORDER>(0);
  auto const          trans  = static_cast<CBLAS_TRANSPOSE>(114);
  auto const          uplo   = static_cast<CBLAS_UPLO>(0);
  auto const          diag   = static_cast<CBLAS_DIAG>(0);
  auto const          side   = static_cast<CBLAS_SIDE>(0);

  TTS_THROW(cblas_dgemv(layout, CblasNoTrans, 4, 4, 1., a.data(), 4, x.data(), 1, 0., y.data(), 1),
            report);
  TTS_THROW(
      cblas_dgbmv(layout, CblasNoTrans, 4, 4, 1, 1, 1., a.data(), 3, x.data(), 1, 0., y.data(), 1),
      report);
  TTS_THROW(cblas_dspmv(layout, CblasUpper, 4, 1., a.data(), x.data(), 1, 0., y.data(), 1), report);
  TTS_THROW(cblas_dgemv(CblasColMajor, trans, 4, 4, 1., a.data(), 4, x.data(), 1, 0., y.data(), 1),
            report);
  TTS_THROW(
      cblas_dtrsv(CblasColMajor, uplo, CblasNoTrans, CblasNonUnit, 4, a.data(), 4, x.data(), 1),
      report);
  TTS_THROW(cblas_dtrsv(CblasColMajor, CblasLower, CblasNoTrans, diag, 4, a.data(), 4, x.data(), 1),
            report);
  TTS_THROW(cblas_dtrsm(CblasColMajor,
                        side,
                        CblasLower,
                        CblasNoTrans,
                        CblasNonUnit,
                        4,
                        4,
                        1.,
                        a.data(),
                        4,
                        b.data(),
                        4),
            report);
};

TTS_CASE("A Fortran symbol fails MEATBALLS_ASSUME on an invalid letter of a character argument")
{
  std::vector<double> a(16, 1.), b(16, 1.), x(4, 1.), y(4, 1.);
  char                n = 'N', l = 'L', invalid = 'X';
  CBLAS_INT           four = 4, one = 1;
  double              alpha = 1., beta = 0.;

  TTS_THROW(dgemv_(&invalid,
                   &four,
                   &four,
                   &alpha,
                   a.data(),
                   &four,
                   x.data(),
                   &one,
                   &beta,
                   y.data(),
                   &one,
                   1),
            report);
  TTS_THROW(dtrsv_(&invalid, &n, &n, &four, a.data(), &four, x.data(), &one, 1, 1, 1), report);
  TTS_THROW(dtrsv_(&l, &n, &invalid, &four, a.data(), &four, x.data(), &one, 1, 1, 1), report);
  TTS_THROW(
      dtrsm_(
          &invalid, &l, &n, &n, &four, &four, &alpha, a.data(), &four, b.data(), &four, 1, 1, 1, 1),
      report);
  TTS_NO_THROW(
      dgemv_(&n, &four, &four, &alpha, a.data(), &four, x.data(), &one, &beta, y.data(), &one, 1));
};
