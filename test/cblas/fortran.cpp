//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#define TTS_MAIN
#include <tts/tts.hpp>

#include <array>
#include <concepts>
#include <random>
#include <utility>
#include <vector>

#include "fortran.hpp"

namespace
{
  template<typename T> using buffers = std::array<std::vector<T>, 3>;

  template<typename T> buffers<T> random_buffers(unsigned seed)
  {
    std::mt19937                      gen(seed);
    std::uniform_real_distribution<T> dist(T(-1), T(1));
    buffers<T> b = {std::vector<T>(256), std::vector<T>(256), std::vector<T>(256)};
    for(auto& v: b)
      for(auto& e: v) e = dist(gen);
    return b;
  }

  template<typename T> constexpr auto pick(auto fs, auto fd)
  {
    if constexpr(std::same_as<T, float>) return fs;
    else return fd;
  }

  template<typename T, typename F, typename C>
  std::pair<buffers<T>, buffers<T>> run(buffers<T> const& s0, F fortran, C c)
  {
    auto s = s0, r = s0;
    fortran(s);
    c(r);
    return {s, r};
  }

  constexpr CBLAS_INT                   incs[]  = {1, -2};

  // clang-format off
  constexpr std::pair<char, CBLAS_TRANSPOSE> ops[] =
  { {'N', CblasNoTrans}, {'n', CblasNoTrans}, {'T', CblasTrans}, {'t', CblasTrans}, {'C', CblasConjTrans}
  , {'c', CblasConjTrans}
  };
  // clang-format on
  constexpr std::pair<char, CBLAS_UPLO> parts[] = {
      {'U', CblasUpper},
      {'u', CblasUpper},
      {'L', CblasLower},
      {'l', CblasLower}
  };
  constexpr std::pair<char, CBLAS_DIAG> diags[] = {
      {'U',    CblasUnit},
      {'u',    CblasUnit},
      {'N', CblasNonUnit},
      {'n', CblasNonUnit}
  };
  constexpr std::pair<char, CBLAS_SIDE> sides[] = {
      {'L',  CblasLeft},
      {'l',  CblasLeft},
      {'R', CblasRight},
      {'r', CblasRight}
  };
}

#define TTS_SAME_BUFFERS(PAIR)                                                                     \
  do                                                                                               \
  {                                                                                                \
    auto const [ fortran_state, cblas_state ] = PAIR;                                              \
    TTS_EQUAL(fortran_state[ 0 ], cblas_state[ 0 ]);                                               \
    TTS_EQUAL(fortran_state[ 1 ], cblas_state[ 1 ]);                                               \
    TTS_EQUAL(fortran_state[ 2 ], cblas_state[ 2 ]);                                               \
  } while(0)

TTS_CASE_TPL("Each Fortran level 1 symbol matches its CBLAS function", float, double)
<typename T>(tts::type<T>)
{
  auto s0                      = random_buffers<T>(1);
  s0[ 0 ][ 4 ]                 = T(2);
  s0[ 0 ][ 5 ]                 = T(0.5);

  T                      alpha = T(0.75), c = T(0.6), sn = T(0.8);
  std::array<T, 5> const param = {T(-1), T(0.5), T(-0.25), T(0.75), T(1.5)};

  TTS_SAME_BUFFERS(run(
      s0,
      [](auto& s)
      { pick<T>(srotg_, drotg_)(&s[ 0 ][ 0 ], &s[ 0 ][ 1 ], &s[ 0 ][ 2 ], &s[ 0 ][ 3 ]); },
      [](auto& s)
      {
        pick<T>(cblas_srotg, cblas_drotg)(&s[ 0 ][ 0 ], &s[ 0 ][ 1 ], &s[ 0 ][ 2 ], &s[ 0 ][ 3 ]);
      }));
  TTS_SAME_BUFFERS(run(
      s0,
      [](auto& s)
      {
        pick<T>(srotmg_,
                drotmg_)(&s[ 0 ][ 4 ], &s[ 0 ][ 5 ], &s[ 0 ][ 6 ], &s[ 0 ][ 7 ], s[ 1 ].data());
      },
      [](auto& s)
      {
        pick<T>(cblas_srotmg,
                cblas_drotmg)(&s[ 0 ][ 4 ], &s[ 0 ][ 5 ], &s[ 0 ][ 6 ], s[ 0 ][ 7 ], s[ 1 ].data());
      }));

  for(CBLAS_INT inc: incs)
  {
    CBLAS_INT n = 9;
    auto      x = s0[ 1 ].data(), y = s0[ 2 ].data();

    TTS_SAME_BUFFERS(run(
        s0,
        [ & ](auto& s)
        { pick<T>(srot_, drot_)(&n, s[ 1 ].data(), &inc, s[ 2 ].data(), &inc, &c, &sn); },
        [ & ](auto& s)
        { pick<T>(cblas_srot, cblas_drot)(n, s[ 1 ].data(), inc, s[ 2 ].data(), inc, c, sn); }));
    TTS_SAME_BUFFERS(run(
        s0,
        [ & ](auto& s)
        { pick<T>(srotm_, drotm_)(&n, s[ 1 ].data(), &inc, s[ 2 ].data(), &inc, param.data()); },
        [ & ](auto& s)
        {
          pick<T>(cblas_srotm,
                  cblas_drotm)(n, s[ 1 ].data(), inc, s[ 2 ].data(), inc, param.data());
        }));
    TTS_SAME_BUFFERS(run(
        s0,
        [ & ](auto& s) { pick<T>(sswap_, dswap_)(&n, s[ 1 ].data(), &inc, s[ 2 ].data(), &inc); },
        [ & ](auto& s)
        { pick<T>(cblas_sswap, cblas_dswap)(n, s[ 1 ].data(), inc, s[ 2 ].data(), inc); }));
    TTS_SAME_BUFFERS(run(
        s0,
        [ & ](auto& s) { pick<T>(sscal_, dscal_)(&n, &alpha, s[ 1 ].data(), &inc); },
        [ & ](auto& s) { pick<T>(cblas_sscal, cblas_dscal)(n, alpha, s[ 1 ].data(), inc); }));
    TTS_SAME_BUFFERS(run(
        s0,
        [ & ](auto& s) { pick<T>(scopy_, dcopy_)(&n, s[ 1 ].data(), &inc, s[ 2 ].data(), &inc); },
        [ & ](auto& s)
        { pick<T>(cblas_scopy, cblas_dcopy)(n, s[ 1 ].data(), inc, s[ 2 ].data(), inc); }));
    TTS_SAME_BUFFERS(run(
        s0,
        [ & ](auto& s)
        { pick<T>(saxpy_, daxpy_)(&n, &alpha, s[ 1 ].data(), &inc, s[ 2 ].data(), &inc); },
        [ & ](auto& s)
        { pick<T>(cblas_saxpy, cblas_daxpy)(n, alpha, s[ 1 ].data(), inc, s[ 2 ].data(), inc); }));

    TTS_EQUAL(pick<T>(sdot_, ddot_)(&n, x, &inc, y, &inc),
              pick<T>(cblas_sdot, cblas_ddot)(n, x, inc, y, inc));
    TTS_EQUAL(pick<T>(snrm2_, dnrm2_)(&n, x, &inc), pick<T>(cblas_snrm2, cblas_dnrm2)(n, x, inc));
    TTS_EQUAL(pick<T>(sasum_, dasum_)(&n, x, &inc), pick<T>(cblas_sasum, cblas_dasum)(n, x, inc));
  }
};

TTS_CASE_TPL("isamax_ and idamax_ return a 1-based index, and 0 when n < 1 or incx <= 0",
             float,
             double)
<typename T>(tts::type<T>)
{
  auto const s0    = random_buffers<T>(2);
  auto const x     = s0[ 0 ].data();
  auto const iamax = pick<T>(isamax_, idamax_);

  for(CBLAS_INT n: {1, 9})
    for(CBLAS_INT inc: {1, 3})
      TTS_EQUAL(iamax(&n, x, &inc),
                static_cast<CBLAS_INT>(pick<T>(cblas_isamax, cblas_idamax)(n, x, inc) + 1));

  CBLAS_INT n = 9, empty = 0, zero = 0, negative = -1, one = 1;
  TTS_EQUAL(iamax(&empty, x, &one), CBLAS_INT(0));
  TTS_EQUAL(iamax(&n, x, &zero), CBLAS_INT(0));
  TTS_EQUAL(iamax(&n, x, &negative), CBLAS_INT(0));
};

TTS_CASE("dsdot_ matches cblas_dsdot")
{
  auto const s0 = random_buffers<float>(3);
  auto const x = s0[ 0 ].data(), y = s0[ 1 ].data();

  for(CBLAS_INT inc: incs)
  {
    CBLAS_INT n = 9;
    TTS_EQUAL(dsdot_(&n, x, &inc, y, &inc), cblas_dsdot(n, x, inc, y, inc));
  }
};

TTS_CASE_TPL("Each Fortran level 2 symbol matches its CBLAS function in column-major order",
             float,
             double)
<typename T>(tts::type<T>)
{
  auto const s0 = random_buffers<T>(4);
  CBLAS_INT  m = 7, n = 5, kl = 2, ku = 1, k = 2, lda = 9;
  T          alpha = T(0.75), beta = T(-0.5);

  for(CBLAS_INT inc: incs)
  {
    for(auto const& o_entry: ops)
    {
      char            t  = o_entry.first;
      CBLAS_TRANSPOSE op = o_entry.second;

      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          {
            pick<T>(sgemv_, dgemv_)(&t,
                                    &m,
                                    &n,
                                    &alpha,
                                    s[ 0 ].data(),
                                    &lda,
                                    s[ 1 ].data(),
                                    &inc,
                                    &beta,
                                    s[ 2 ].data(),
                                    &inc,
                                    1);
          },
          [ & ](auto& s)
          {
            pick<T>(cblas_sgemv, cblas_dgemv)(CblasColMajor,
                                              op,
                                              m,
                                              n,
                                              alpha,
                                              s[ 0 ].data(),
                                              lda,
                                              s[ 1 ].data(),
                                              inc,
                                              beta,
                                              s[ 2 ].data(),
                                              inc);
          }));
      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          {
            pick<T>(sgbmv_, dgbmv_)(&t,
                                    &m,
                                    &n,
                                    &kl,
                                    &ku,
                                    &alpha,
                                    s[ 0 ].data(),
                                    &lda,
                                    s[ 1 ].data(),
                                    &inc,
                                    &beta,
                                    s[ 2 ].data(),
                                    &inc,
                                    1);
          },
          [ & ](auto& s)
          {
            pick<T>(cblas_sgbmv, cblas_dgbmv)(CblasColMajor,
                                              op,
                                              m,
                                              n,
                                              kl,
                                              ku,
                                              alpha,
                                              s[ 0 ].data(),
                                              lda,
                                              s[ 1 ].data(),
                                              inc,
                                              beta,
                                              s[ 2 ].data(),
                                              inc);
          }));
    }

    for(auto const& p_entry: parts)
    {
      char       u    = p_entry.first;
      CBLAS_UPLO part = p_entry.second;

      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          {
            pick<T>(ssymv_, dsymv_)(&u,
                                    &n,
                                    &alpha,
                                    s[ 0 ].data(),
                                    &lda,
                                    s[ 1 ].data(),
                                    &inc,
                                    &beta,
                                    s[ 2 ].data(),
                                    &inc,
                                    1);
          },
          [ & ](auto& s)
          {
            pick<T>(cblas_ssymv, cblas_dsymv)(CblasColMajor,
                                              part,
                                              n,
                                              alpha,
                                              s[ 0 ].data(),
                                              lda,
                                              s[ 1 ].data(),
                                              inc,
                                              beta,
                                              s[ 2 ].data(),
                                              inc);
          }));
      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          {
            pick<T>(ssbmv_, dsbmv_)(&u,
                                    &n,
                                    &k,
                                    &alpha,
                                    s[ 0 ].data(),
                                    &lda,
                                    s[ 1 ].data(),
                                    &inc,
                                    &beta,
                                    s[ 2 ].data(),
                                    &inc,
                                    1);
          },
          [ & ](auto& s)
          {
            pick<T>(cblas_ssbmv, cblas_dsbmv)(CblasColMajor,
                                              part,
                                              n,
                                              k,
                                              alpha,
                                              s[ 0 ].data(),
                                              lda,
                                              s[ 1 ].data(),
                                              inc,
                                              beta,
                                              s[ 2 ].data(),
                                              inc);
          }));
      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          {
            pick<T>(sspmv_, dspmv_)(
                &u, &n, &alpha, s[ 0 ].data(), s[ 1 ].data(), &inc, &beta, s[ 2 ].data(), &inc, 1);
          },
          [ & ](auto& s)
          {
            pick<T>(cblas_sspmv, cblas_dspmv)(CblasColMajor,
                                              part,
                                              n,
                                              alpha,
                                              s[ 0 ].data(),
                                              s[ 1 ].data(),
                                              inc,
                                              beta,
                                              s[ 2 ].data(),
                                              inc);
          }));
      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          { pick<T>(ssyr_, dsyr_)(&u, &n, &alpha, s[ 1 ].data(), &inc, s[ 0 ].data(), &lda, 1); },
          [ & ](auto& s)
          {
            pick<T>(cblas_ssyr, cblas_dsyr)(
                CblasColMajor, part, n, alpha, s[ 1 ].data(), inc, s[ 0 ].data(), lda);
          }));
      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          { pick<T>(sspr_, dspr_)(&u, &n, &alpha, s[ 1 ].data(), &inc, s[ 0 ].data(), 1); },
          [ & ](auto& s)
          {
            pick<T>(cblas_sspr,
                    cblas_dspr)(CblasColMajor, part, n, alpha, s[ 1 ].data(), inc, s[ 0 ].data());
          }));
      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          {
            pick<T>(ssyr2_, dsyr2_)(
                &u, &n, &alpha, s[ 1 ].data(), &inc, s[ 2 ].data(), &inc, s[ 0 ].data(), &lda, 1);
          },
          [ & ](auto& s)
          {
            pick<T>(cblas_ssyr2, cblas_dsyr2)(CblasColMajor,
                                              part,
                                              n,
                                              alpha,
                                              s[ 1 ].data(),
                                              inc,
                                              s[ 2 ].data(),
                                              inc,
                                              s[ 0 ].data(),
                                              lda);
          }));
      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          {
            pick<T>(sspr2_, dspr2_)(
                &u, &n, &alpha, s[ 1 ].data(), &inc, s[ 2 ].data(), &inc, s[ 0 ].data(), 1);
          },
          [ & ](auto& s)
          {
            pick<T>(cblas_sspr2, cblas_dspr2)(CblasColMajor,
                                              part,
                                              n,
                                              alpha,
                                              s[ 1 ].data(),
                                              inc,
                                              s[ 2 ].data(),
                                              inc,
                                              s[ 0 ].data());
          }));

      for(auto const& o_entry: ops)
      {
        char            t  = o_entry.first;
        CBLAS_TRANSPOSE op = o_entry.second;
        for(auto const& dg_entry: diags)
        {
          char       d    = dg_entry.first;
          CBLAS_DIAG diag = dg_entry.second;

          TTS_SAME_BUFFERS(run(
              s0,
              [ & ](auto& s)
              {
                pick<T>(strmv_,
                        dtrmv_)(&u, &t, &d, &n, s[ 0 ].data(), &lda, s[ 1 ].data(), &inc, 1, 1, 1);
              },
              [ & ](auto& s)
              {
                pick<T>(cblas_strmv, cblas_dtrmv)(
                    CblasColMajor, part, op, diag, n, s[ 0 ].data(), lda, s[ 1 ].data(), inc);
              }));
          TTS_SAME_BUFFERS(run(
              s0,
              [ & ](auto& s)
              {
                pick<T>(stbmv_, dtbmv_)(
                    &u, &t, &d, &n, &k, s[ 0 ].data(), &lda, s[ 1 ].data(), &inc, 1, 1, 1);
              },
              [ & ](auto& s)
              {
                pick<T>(cblas_stbmv, cblas_dtbmv)(
                    CblasColMajor, part, op, diag, n, k, s[ 0 ].data(), lda, s[ 1 ].data(), inc);
              }));
          TTS_SAME_BUFFERS(run(
              s0,
              [ & ](auto& s)
              {
                pick<T>(stpmv_,
                        dtpmv_)(&u, &t, &d, &n, s[ 0 ].data(), s[ 1 ].data(), &inc, 1, 1, 1);
              },
              [ & ](auto& s)
              {
                pick<T>(cblas_stpmv, cblas_dtpmv)(
                    CblasColMajor, part, op, diag, n, s[ 0 ].data(), s[ 1 ].data(), inc);
              }));
          TTS_SAME_BUFFERS(run(
              s0,
              [ & ](auto& s)
              {
                pick<T>(strsv_,
                        dtrsv_)(&u, &t, &d, &n, s[ 0 ].data(), &lda, s[ 1 ].data(), &inc, 1, 1, 1);
              },
              [ & ](auto& s)
              {
                pick<T>(cblas_strsv, cblas_dtrsv)(
                    CblasColMajor, part, op, diag, n, s[ 0 ].data(), lda, s[ 1 ].data(), inc);
              }));
          TTS_SAME_BUFFERS(run(
              s0,
              [ & ](auto& s)
              {
                pick<T>(stbsv_, dtbsv_)(
                    &u, &t, &d, &n, &k, s[ 0 ].data(), &lda, s[ 1 ].data(), &inc, 1, 1, 1);
              },
              [ & ](auto& s)
              {
                pick<T>(cblas_stbsv, cblas_dtbsv)(
                    CblasColMajor, part, op, diag, n, k, s[ 0 ].data(), lda, s[ 1 ].data(), inc);
              }));
          TTS_SAME_BUFFERS(run(
              s0,
              [ & ](auto& s)
              {
                pick<T>(stpsv_,
                        dtpsv_)(&u, &t, &d, &n, s[ 0 ].data(), s[ 1 ].data(), &inc, 1, 1, 1);
              },
              [ & ](auto& s)
              {
                pick<T>(cblas_stpsv, cblas_dtpsv)(
                    CblasColMajor, part, op, diag, n, s[ 0 ].data(), s[ 1 ].data(), inc);
              }));
        }
      }
    }

    TTS_SAME_BUFFERS(run(
        s0,
        [ & ](auto& s)
        {
          pick<T>(sger_, dger_)(
              &m, &n, &alpha, s[ 1 ].data(), &inc, s[ 2 ].data(), &inc, s[ 0 ].data(), &lda);
        },
        [ & ](auto& s)
        {
          pick<T>(cblas_sger, cblas_dger)(CblasColMajor,
                                          m,
                                          n,
                                          alpha,
                                          s[ 1 ].data(),
                                          inc,
                                          s[ 2 ].data(),
                                          inc,
                                          s[ 0 ].data(),
                                          lda);
        }));
  }
};

TTS_CASE_TPL("Each Fortran level 3 symbol matches its CBLAS function in column-major order",
             float,
             double)
<typename T>(tts::type<T>)
{
  auto const s0 = random_buffers<T>(5);
  CBLAS_INT  m = 7, n = 5, k = 4, ld = 9;
  T          alpha = T(0.75), beta = T(-0.5);

  for(auto const& oa_entry: ops)
  {
    char            ta  = oa_entry.first;
    CBLAS_TRANSPOSE opa = oa_entry.second;
    for(auto const& ob_entry: ops)
    {
      char            tb  = ob_entry.first;
      CBLAS_TRANSPOSE opb = ob_entry.second;
      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          {
            pick<T>(sgemm_, dgemm_)(&ta,
                                    &tb,
                                    &m,
                                    &n,
                                    &k,
                                    &alpha,
                                    s[ 0 ].data(),
                                    &ld,
                                    s[ 1 ].data(),
                                    &ld,
                                    &beta,
                                    s[ 2 ].data(),
                                    &ld,
                                    1,
                                    1);
          },
          [ & ](auto& s)
          {
            pick<T>(cblas_sgemm, cblas_dgemm)(CblasColMajor,
                                              opa,
                                              opb,
                                              m,
                                              n,
                                              k,
                                              alpha,
                                              s[ 0 ].data(),
                                              ld,
                                              s[ 1 ].data(),
                                              ld,
                                              beta,
                                              s[ 2 ].data(),
                                              ld);
          }));
    }
  }

  for(auto const& p_entry: parts)
  {
    char       u    = p_entry.first;
    CBLAS_UPLO part = p_entry.second;

    for(auto const& sg_entry: sides)
    {
      char       sd   = sg_entry.first;
      CBLAS_SIDE side = sg_entry.second;
      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          {
            pick<T>(ssymm_, dsymm_)(&sd,
                                    &u,
                                    &m,
                                    &n,
                                    &alpha,
                                    s[ 0 ].data(),
                                    &ld,
                                    s[ 1 ].data(),
                                    &ld,
                                    &beta,
                                    s[ 2 ].data(),
                                    &ld,
                                    1,
                                    1);
          },
          [ & ](auto& s)
          {
            pick<T>(cblas_ssymm, cblas_dsymm)(CblasColMajor,
                                              side,
                                              part,
                                              m,
                                              n,
                                              alpha,
                                              s[ 0 ].data(),
                                              ld,
                                              s[ 1 ].data(),
                                              ld,
                                              beta,
                                              s[ 2 ].data(),
                                              ld);
          }));
    }

    for(auto const& o_entry: ops)
    {
      char            t  = o_entry.first;
      CBLAS_TRANSPOSE op = o_entry.second;

      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          {
            pick<T>(ssyrk_, dsyrk_)(
                &u, &t, &n, &k, &alpha, s[ 0 ].data(), &ld, &beta, s[ 2 ].data(), &ld, 1, 1);
          },
          [ & ](auto& s)
          {
            pick<T>(cblas_ssyrk, cblas_dsyrk)(
                CblasColMajor, part, op, n, k, alpha, s[ 0 ].data(), ld, beta, s[ 2 ].data(), ld);
          }));
      TTS_SAME_BUFFERS(run(
          s0,
          [ & ](auto& s)
          {
            pick<T>(ssyr2k_, dsyr2k_)(&u,
                                      &t,
                                      &n,
                                      &k,
                                      &alpha,
                                      s[ 0 ].data(),
                                      &ld,
                                      s[ 1 ].data(),
                                      &ld,
                                      &beta,
                                      s[ 2 ].data(),
                                      &ld,
                                      1,
                                      1);
          },
          [ & ](auto& s)
          {
            pick<T>(cblas_ssyr2k, cblas_dsyr2k)(CblasColMajor,
                                                part,
                                                op,
                                                n,
                                                k,
                                                alpha,
                                                s[ 0 ].data(),
                                                ld,
                                                s[ 1 ].data(),
                                                ld,
                                                beta,
                                                s[ 2 ].data(),
                                                ld);
          }));

      for(auto const& sg_entry: sides)
      {
        char       sd   = sg_entry.first;
        CBLAS_SIDE side = sg_entry.second;
        for(auto const& dg_entry: diags)
        {
          char       d    = dg_entry.first;
          CBLAS_DIAG diag = dg_entry.second;

          TTS_SAME_BUFFERS(run(
              s0,
              [ & ](auto& s)
              {
                pick<T>(strmm_, dtrmm_)(&sd,
                                        &u,
                                        &t,
                                        &d,
                                        &m,
                                        &n,
                                        &alpha,
                                        s[ 0 ].data(),
                                        &ld,
                                        s[ 1 ].data(),
                                        &ld,
                                        1,
                                        1,
                                        1,
                                        1);
              },
              [ & ](auto& s)
              {
                pick<T>(cblas_strmm, cblas_dtrmm)(CblasColMajor,
                                                  side,
                                                  part,
                                                  op,
                                                  diag,
                                                  m,
                                                  n,
                                                  alpha,
                                                  s[ 0 ].data(),
                                                  ld,
                                                  s[ 1 ].data(),
                                                  ld);
              }));
          TTS_SAME_BUFFERS(run(
              s0,
              [ & ](auto& s)
              {
                pick<T>(strsm_, dtrsm_)(&sd,
                                        &u,
                                        &t,
                                        &d,
                                        &m,
                                        &n,
                                        &alpha,
                                        s[ 0 ].data(),
                                        &ld,
                                        s[ 1 ].data(),
                                        &ld,
                                        1,
                                        1,
                                        1,
                                        1);
              },
              [ & ](auto& s)
              {
                pick<T>(cblas_strsm, cblas_dtrsm)(CblasColMajor,
                                                  side,
                                                  part,
                                                  op,
                                                  diag,
                                                  m,
                                                  n,
                                                  alpha,
                                                  s[ 0 ].data(),
                                                  ld,
                                                  s[ 1 ].data(),
                                                  ld);
              }));
        }
      }
    }
  }
};
