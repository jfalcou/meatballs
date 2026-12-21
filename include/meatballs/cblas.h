/*====================================================================================================================*/
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
/*====================================================================================================================*/

#ifndef MEATBALLS_CBLAS_H
#define MEATBALLS_CBLAS_H

#include <stddef.h>
#include <stdint.h>

#if defined(__cplusplus)
extern "C"
{
#endif

/*!
  @addtogroup meatballs_cblas
  @{
*/

/*! @brief Unsigned type of the index that `cblas_isamax` and `cblas_idamax` return */
#define CBLAS_INDEX size_t

/*!
  @brief Signed integer type of the size and increment arguments

  As in the reference CBLAS, it is `int32_t`, or `int64_t` under `WeirdNEC`, unless a project
  defines `CBLAS_INT` before including the header.
*/
#ifndef CBLAS_INT
#if defined(WeirdNEC)
#define CBLAS_INT int64_t
#else
#define CBLAS_INT int32_t
#endif
#endif

  /*! @brief Matrix storage order */
  typedef enum CBLAS_ORDER
  {
    /*! the elements of a row are contiguous */
    CblasRowMajor = 101,
    /*! the elements of a column are contiguous */
    CblasColMajor = 102
  } CBLAS_ORDER;

  /*! @brief Name of CBLAS_ORDER in the reference CBLAS */
  typedef CBLAS_ORDER CBLAS_LAYOUT;

  /*! @brief Operation on a matrix */
  typedef enum CBLAS_TRANSPOSE
  {
    /*! the matrix itself */
    CblasNoTrans   = 111,
    /*! the transposed matrix */
    CblasTrans     = 112,
    /*! the transposed matrix for a real element type */
    CblasConjTrans = 113
  } CBLAS_TRANSPOSE;

  /*! @brief Triangle of a matrix */
  typedef enum CBLAS_UPLO
  {
    /*! the diagonal and the elements above it */
    CblasUpper = 121,
    /*! the diagonal and the elements below it */
    CblasLower = 122
  } CBLAS_UPLO;

  /*! @brief Diagonal of a triangular matrix */
  typedef enum CBLAS_DIAG
  {
    /*! the diagonal is read from memory */
    CblasNonUnit = 131,
    /*! the diagonal is taken as ones and not read */
    CblasUnit    = 132
  } CBLAS_DIAG;

  /*! @brief Side of a symmetric or triangular matrix in a product */
  typedef enum CBLAS_SIDE
  {
    /*! the matrix multiplies from the left */
    CblasLeft  = 141,
    /*! the matrix multiplies from the right */
    CblasRight = 142
  } CBLAS_SIDE;

  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_rotg cblas_srotg, cblas_drotg
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::rotg.

    `cblas_srotg` and `cblas_drotg` call mbs::rotg.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_rotg
    @{
  */

  /*! Version for `float`. */
  void cblas_srotg(float* a, float* b, float* c, float* s);

  /*! Version for `double`. */
  void cblas_drotg(double* a, double* b, double* c, double* s);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_rotmg cblas_srotmg, cblas_drotmg
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::rotmg.

    `cblas_srotmg` and `cblas_drotmg` call mbs::rotmg.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_rotmg
    @{
  */

  /*! Version for `float`. */
  void cblas_srotmg(float* d1, float* d2, float* x1, float y1, float* param);

  /*! Version for `double`. */
  void cblas_drotmg(double* d1, double* d2, double* x1, double y1, double* param);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_rot cblas_srot, cblas_drot
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::rot.

    `cblas_srot` and `cblas_drot` call mbs::rot on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_rot
    @{
  */

  /*! Version for `float`. */
  void
  cblas_srot(CBLAS_INT n, float* x, CBLAS_INT incx, float* y, CBLAS_INT incy, float c, float s);

  /*! Version for `double`. */
  void
  cblas_drot(CBLAS_INT n, double* x, CBLAS_INT incx, double* y, CBLAS_INT incy, double c, double s);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_rotm cblas_srotm, cblas_drotm
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::rotm.

    `cblas_srotm` and `cblas_drotm` call mbs::rotm on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_rotm
    @{
  */

  /*! Version for `float`. */
  void
  cblas_srotm(CBLAS_INT n, float* x, CBLAS_INT incx, float* y, CBLAS_INT incy, float const* param);

  /*! Version for `double`. */
  void cblas_drotm(CBLAS_INT     n,
                   double*       x,
                   CBLAS_INT     incx,
                   double*       y,
                   CBLAS_INT     incy,
                   double const* param);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_swap cblas_sswap, cblas_dswap
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::swap.

    `cblas_sswap` and `cblas_dswap` call mbs::swap on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_swap
    @{
  */

  /*! Version for `float`. */
  void cblas_sswap(CBLAS_INT n, float* x, CBLAS_INT incx, float* y, CBLAS_INT incy);

  /*! Version for `double`. */
  void cblas_dswap(CBLAS_INT n, double* x, CBLAS_INT incx, double* y, CBLAS_INT incy);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_scal cblas_sscal, cblas_dscal
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::scal.

    `cblas_sscal` and `cblas_dscal` call mbs::scal on the views their arguments describe.

    If `incx` is zero or negative, the vector is left unchanged.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_scal
    @{
  */

  /*! Version for `float`. */
  void cblas_sscal(CBLAS_INT n, float alpha, float* x, CBLAS_INT incx);

  /*! Version for `double`. */
  void cblas_dscal(CBLAS_INT n, double alpha, double* x, CBLAS_INT incx);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_copy cblas_scopy, cblas_dcopy
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::copy.

    `cblas_scopy` and `cblas_dcopy` call mbs::copy on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_copy
    @{
  */

  /*! Version for `float`. */
  void cblas_scopy(CBLAS_INT n, float const* x, CBLAS_INT incx, float* y, CBLAS_INT incy);

  /*! Version for `double`. */
  void cblas_dcopy(CBLAS_INT n, double const* x, CBLAS_INT incx, double* y, CBLAS_INT incy);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_axpy cblas_saxpy, cblas_daxpy
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::axpy.

    `cblas_saxpy` and `cblas_daxpy` call mbs::axpy on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_axpy
    @{
  */

  /*! Version for `float`. */
  void
  cblas_saxpy(CBLAS_INT n, float alpha, float const* x, CBLAS_INT incx, float* y, CBLAS_INT incy);

  /*! Version for `double`. */
  void   cblas_daxpy(CBLAS_INT     n,
                     double        alpha,
                     double const* x,
                     CBLAS_INT     incx,
                     double*       y,
                     CBLAS_INT     incy);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_dot cblas_sdot, cblas_ddot
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::dot.

    `cblas_sdot` and `cblas_ddot` call mbs::dot on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_dot
    @{
  */

  /*! Version for `float`. */
  float  cblas_sdot(CBLAS_INT n, float const* x, CBLAS_INT incx, float const* y, CBLAS_INT incy);

  /*! Version for `double`. */
  double cblas_ddot(CBLAS_INT n, double const* x, CBLAS_INT incx, double const* y, CBLAS_INT incy);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_nrm2 cblas_snrm2, cblas_dnrm2
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::nrm2.

    `cblas_snrm2` and `cblas_dnrm2` call mbs::nrm2 on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_nrm2
    @{
  */

  /*! Version for `float`. */
  float  cblas_snrm2(CBLAS_INT n, float const* x, CBLAS_INT incx);

  /*! Version for `double`. */
  double cblas_dnrm2(CBLAS_INT n, double const* x, CBLAS_INT incx);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_asum cblas_sasum, cblas_dasum
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::asum.

    `cblas_sasum` and `cblas_dasum` call mbs::asum on the views their arguments describe.

    If `incx` is zero or negative, the result is zero.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_asum
    @{
  */

  /*! Version for `float`. */
  float  cblas_sasum(CBLAS_INT n, float const* x, CBLAS_INT incx);

  /*! Version for `double`. */
  double cblas_dasum(CBLAS_INT n, double const* x, CBLAS_INT incx);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_gemv cblas_sgemv, cblas_dgemv
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::gemv.

    `cblas_sgemv` and `cblas_dgemv` call mbs::gemv on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_gemv
    @{
  */

  /*! Version for `float`. */
  void   cblas_sgemv(CBLAS_ORDER     layout,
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
                     CBLAS_INT       incy);

  /*! Version for `double`. */
  void   cblas_dgemv(CBLAS_ORDER     layout,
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
                     CBLAS_INT       incy);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_gbmv cblas_sgbmv, cblas_dgbmv
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::gbmv.

    `cblas_sgbmv` and `cblas_dgbmv` call mbs::gbmv on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_gbmv
    @{
  */

  /*! Version for `float`. */
  void   cblas_sgbmv(CBLAS_ORDER     layout,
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
                     CBLAS_INT       incy);

  /*! Version for `double`. */
  void   cblas_dgbmv(CBLAS_ORDER     layout,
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
                     CBLAS_INT       incy);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_symv cblas_ssymv, cblas_dsymv
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::symv.

    `cblas_ssymv` and `cblas_dsymv` call mbs::symv on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_symv
    @{
  */

  /*! Version for `float`. */
  void   cblas_ssymv(CBLAS_ORDER  layout,
                     CBLAS_UPLO   uplo,
                     CBLAS_INT    n,
                     float        alpha,
                     float const* a,
                     CBLAS_INT    lda,
                     float const* x,
                     CBLAS_INT    incx,
                     float        beta,
                     float*       y,
                     CBLAS_INT    incy);

  /*! Version for `double`. */
  void   cblas_dsymv(CBLAS_ORDER   layout,
                     CBLAS_UPLO    uplo,
                     CBLAS_INT     n,
                     double        alpha,
                     double const* a,
                     CBLAS_INT     lda,
                     double const* x,
                     CBLAS_INT     incx,
                     double        beta,
                     double*       y,
                     CBLAS_INT     incy);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_sbmv cblas_ssbmv, cblas_dsbmv
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::sbmv.

    `cblas_ssbmv` and `cblas_dsbmv` call mbs::sbmv on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_sbmv
    @{
  */

  /*! Version for `float`. */
  void   cblas_ssbmv(CBLAS_ORDER  layout,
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
                     CBLAS_INT    incy);

  /*! Version for `double`. */
  void   cblas_dsbmv(CBLAS_ORDER   layout,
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
                     CBLAS_INT     incy);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_spmv cblas_sspmv, cblas_dspmv
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::spmv.

    `cblas_sspmv` and `cblas_dspmv` call mbs::spmv on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_spmv
    @{
  */

  /*! Version for `float`. */
  void   cblas_sspmv(CBLAS_ORDER  layout,
                     CBLAS_UPLO   uplo,
                     CBLAS_INT    n,
                     float        alpha,
                     float const* ap,
                     float const* x,
                     CBLAS_INT    incx,
                     float        beta,
                     float*       y,
                     CBLAS_INT    incy);

  /*! Version for `double`. */
  void   cblas_dspmv(CBLAS_ORDER   layout,
                     CBLAS_UPLO    uplo,
                     CBLAS_INT     n,
                     double        alpha,
                     double const* ap,
                     double const* x,
                     CBLAS_INT     incx,
                     double        beta,
                     double*       y,
                     CBLAS_INT     incy);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_trmv cblas_strmv, cblas_dtrmv
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::trmv.

    `cblas_strmv` and `cblas_dtrmv` call mbs::trmv on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_trmv
    @{
  */

  /*! Version for `float`. */
  void   cblas_strmv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     float const*    a,
                     CBLAS_INT       lda,
                     float*          x,
                     CBLAS_INT       incx);

  /*! Version for `double`. */
  void   cblas_dtrmv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     double const*   a,
                     CBLAS_INT       lda,
                     double*         x,
                     CBLAS_INT       incx);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_tbmv cblas_stbmv, cblas_dtbmv
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::tbmv.

    `cblas_stbmv` and `cblas_dtbmv` call mbs::tbmv on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_tbmv
    @{
  */

  /*! Version for `float`. */
  void   cblas_stbmv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     CBLAS_INT       k,
                     float const*    a,
                     CBLAS_INT       lda,
                     float*          x,
                     CBLAS_INT       incx);

  /*! Version for `double`. */
  void   cblas_dtbmv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     CBLAS_INT       k,
                     double const*   a,
                     CBLAS_INT       lda,
                     double*         x,
                     CBLAS_INT       incx);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_tpmv cblas_stpmv, cblas_dtpmv
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::tpmv.

    `cblas_stpmv` and `cblas_dtpmv` call mbs::tpmv on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_tpmv
    @{
  */

  /*! Version for `float`. */
  void   cblas_stpmv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     float const*    ap,
                     float*          x,
                     CBLAS_INT       incx);

  /*! Version for `double`. */
  void   cblas_dtpmv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     double const*   ap,
                     double*         x,
                     CBLAS_INT       incx);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_trsv cblas_strsv, cblas_dtrsv
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::trsv.

    `cblas_strsv` and `cblas_dtrsv` call mbs::trsv on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_trsv
    @{
  */

  /*! Version for `float`. */
  void   cblas_strsv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     float const*    a,
                     CBLAS_INT       lda,
                     float*          x,
                     CBLAS_INT       incx);

  /*! Version for `double`. */
  void   cblas_dtrsv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     double const*   a,
                     CBLAS_INT       lda,
                     double*         x,
                     CBLAS_INT       incx);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_tbsv cblas_stbsv, cblas_dtbsv
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::tbsv.

    `cblas_stbsv` and `cblas_dtbsv` call mbs::tbsv on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_tbsv
    @{
  */

  /*! Version for `float`. */
  void   cblas_stbsv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     CBLAS_INT       k,
                     float const*    a,
                     CBLAS_INT       lda,
                     float*          x,
                     CBLAS_INT       incx);

  /*! Version for `double`. */
  void   cblas_dtbsv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     CBLAS_INT       k,
                     double const*   a,
                     CBLAS_INT       lda,
                     double*         x,
                     CBLAS_INT       incx);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_tpsv cblas_stpsv, cblas_dtpsv
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::tpsv.

    `cblas_stpsv` and `cblas_dtpsv` call mbs::tpsv on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_tpsv
    @{
  */

  /*! Version for `float`. */
  void   cblas_stpsv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     float const*    ap,
                     float*          x,
                     CBLAS_INT       incx);

  /*! Version for `double`. */
  void   cblas_dtpsv(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_DIAG      diag,
                     CBLAS_INT       n,
                     double const*   ap,
                     double*         x,
                     CBLAS_INT       incx);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_ger cblas_sger, cblas_dger
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::ger.

    `cblas_sger` and `cblas_dger` call mbs::ger on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_ger
    @{
  */

  /*! Version for `float`. */
  void   cblas_sger(CBLAS_ORDER  layout,
                    CBLAS_INT    m,
                    CBLAS_INT    n,
                    float        alpha,
                    float const* x,
                    CBLAS_INT    incx,
                    float const* y,
                    CBLAS_INT    incy,
                    float*       a,
                    CBLAS_INT    lda);

  /*! Version for `double`. */
  void   cblas_dger(CBLAS_ORDER   layout,
                    CBLAS_INT     m,
                    CBLAS_INT     n,
                    double        alpha,
                    double const* x,
                    CBLAS_INT     incx,
                    double const* y,
                    CBLAS_INT     incy,
                    double*       a,
                    CBLAS_INT     lda);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_syr cblas_ssyr, cblas_dsyr
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::syr.

    `cblas_ssyr` and `cblas_dsyr` call mbs::syr on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_syr
    @{
  */

  /*! Version for `float`. */
  void   cblas_ssyr(CBLAS_ORDER  layout,
                    CBLAS_UPLO   uplo,
                    CBLAS_INT    n,
                    float        alpha,
                    float const* x,
                    CBLAS_INT    incx,
                    float*       a,
                    CBLAS_INT    lda);

  /*! Version for `double`. */
  void   cblas_dsyr(CBLAS_ORDER   layout,
                    CBLAS_UPLO    uplo,
                    CBLAS_INT     n,
                    double        alpha,
                    double const* x,
                    CBLAS_INT     incx,
                    double*       a,
                    CBLAS_INT     lda);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_spr cblas_sspr, cblas_dspr
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::spr.

    `cblas_sspr` and `cblas_dspr` call mbs::spr on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_spr
    @{
  */

  /*! Version for `float`. */
  void   cblas_sspr(CBLAS_ORDER  layout,
                    CBLAS_UPLO   uplo,
                    CBLAS_INT    n,
                    float        alpha,
                    float const* x,
                    CBLAS_INT    incx,
                    float*       ap);

  /*! Version for `double`. */
  void   cblas_dspr(CBLAS_ORDER   layout,
                    CBLAS_UPLO    uplo,
                    CBLAS_INT     n,
                    double        alpha,
                    double const* x,
                    CBLAS_INT     incx,
                    double*       ap);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_syr2 cblas_ssyr2, cblas_dsyr2
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::syr2.

    `cblas_ssyr2` and `cblas_dsyr2` call mbs::syr2 on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_syr2
    @{
  */

  /*! Version for `float`. */
  void   cblas_ssyr2(CBLAS_ORDER  layout,
                     CBLAS_UPLO   uplo,
                     CBLAS_INT    n,
                     float        alpha,
                     float const* x,
                     CBLAS_INT    incx,
                     float const* y,
                     CBLAS_INT    incy,
                     float*       a,
                     CBLAS_INT    lda);

  /*! Version for `double`. */
  void   cblas_dsyr2(CBLAS_ORDER   layout,
                     CBLAS_UPLO    uplo,
                     CBLAS_INT     n,
                     double        alpha,
                     double const* x,
                     CBLAS_INT     incx,
                     double const* y,
                     CBLAS_INT     incy,
                     double*       a,
                     CBLAS_INT     lda);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_spr2 cblas_sspr2, cblas_dspr2
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::spr2.

    `cblas_sspr2` and `cblas_dspr2` call mbs::spr2 on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_spr2
    @{
  */

  /*! Version for `float`. */
  void   cblas_sspr2(CBLAS_ORDER  layout,
                     CBLAS_UPLO   uplo,
                     CBLAS_INT    n,
                     float        alpha,
                     float const* x,
                     CBLAS_INT    incx,
                     float const* y,
                     CBLAS_INT    incy,
                     float*       ap);

  /*! Version for `double`. */
  void   cblas_dspr2(CBLAS_ORDER   layout,
                     CBLAS_UPLO    uplo,
                     CBLAS_INT     n,
                     double        alpha,
                     double const* x,
                     CBLAS_INT     incx,
                     double const* y,
                     CBLAS_INT     incy,
                     double*       ap);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_iamax cblas_isamax, cblas_idamax
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::iamax.

    `cblas_isamax` and `cblas_idamax` call mbs::iamax on the views their arguments describe.

    If `incx` is zero or negative, the result is zero.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_iamax
    @{
  */

  /*! Version for `float`. */
  CBLAS_INDEX cblas_isamax(CBLAS_INT n, float const* x, CBLAS_INT incx);

  /*! Version for `double`. */
  CBLAS_INDEX cblas_idamax(CBLAS_INT n, double const* x, CBLAS_INT incx);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_dsdot cblas_dsdot
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::dsdot.

    `cblas_dsdot` calls mbs::dsdot on the views its arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_dsdot
    @{
  */

  /*! Version for `float` vectors, with the sum accumulated in `double`. */
  double cblas_dsdot(CBLAS_INT n, float const* x, CBLAS_INT incx, float const* y, CBLAS_INT incy);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_gemm cblas_sgemm, cblas_dgemm
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::gemm.

    `cblas_sgemm` and `cblas_dgemm` call mbs::gemm on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_gemm
    @{
  */

  /*! Version for `float`. */
  void   cblas_sgemm(CBLAS_ORDER     layout,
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
                     CBLAS_INT       ldc);

  /*! Version for `double`. */
  void   cblas_dgemm(CBLAS_ORDER     layout,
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
                     CBLAS_INT       ldc);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_symm cblas_ssymm, cblas_dsymm
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::symm.

    `cblas_ssymm` and `cblas_dsymm` call mbs::symm on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_symm
    @{
  */

  /*! Version for `float`. */
  void   cblas_ssymm(CBLAS_ORDER  layout,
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
                     CBLAS_INT    ldc);

  /*! Version for `double`. */
  void   cblas_dsymm(CBLAS_ORDER   layout,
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
                     CBLAS_INT     ldc);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_syrk cblas_ssyrk, cblas_dsyrk
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::syrk.

    `cblas_ssyrk` and `cblas_dsyrk` call mbs::syrk on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_syrk
    @{
  */

  /*! Version for `float`. */
  void   cblas_ssyrk(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_INT       n,
                     CBLAS_INT       k,
                     float           alpha,
                     float const*    a,
                     CBLAS_INT       lda,
                     float           beta,
                     float*          c,
                     CBLAS_INT       ldc);

  /*! Version for `double`. */
  void   cblas_dsyrk(CBLAS_ORDER     layout,
                     CBLAS_UPLO      uplo,
                     CBLAS_TRANSPOSE trans,
                     CBLAS_INT       n,
                     CBLAS_INT       k,
                     double          alpha,
                     double const*   a,
                     CBLAS_INT       lda,
                     double          beta,
                     double*         c,
                     CBLAS_INT       ldc);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_syr2k cblas_ssyr2k, cblas_dsyr2k
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::syr2k.

    `cblas_ssyr2k` and `cblas_dsyr2k` call mbs::syr2k on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_syr2k
    @{
  */

  /*! Version for `float`. */
  void   cblas_ssyr2k(CBLAS_ORDER     layout,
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
                      CBLAS_INT       ldc);

  /*! Version for `double`. */
  void   cblas_dsyr2k(CBLAS_ORDER     layout,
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
                      CBLAS_INT       ldc);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_trmm cblas_strmm, cblas_dtrmm
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::trmm.

    `cblas_strmm` and `cblas_dtrmm` call mbs::trmm on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_trmm
    @{
  */

  /*! Version for `float`. */
  void   cblas_strmm(CBLAS_ORDER     layout,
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
                     CBLAS_INT       ldb);

  /*! Version for `double`. */
  void   cblas_dtrmm(CBLAS_ORDER     layout,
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
                     CBLAS_INT       ldb);
  /*! @} */

  /*================================================================================================*/
  /*!
    @defgroup meatballs_cblas_trsm cblas_strsm, cblas_dtrsm
    @ingroup meatballs_cblas
    @brief CBLAS form of mbs::trsm.

    `cblas_strsm` and `cblas_dtrsm` call mbs::trsm on the views their arguments describe.
  */
  /*================================================================================================*/
  /*!
    @ingroup meatballs_cblas_trsm
    @{
  */

  /*! Version for `float`. */
  void   cblas_strsm(CBLAS_ORDER     layout,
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
                     CBLAS_INT       ldb);

  /*! Version for `double`. */
  void   cblas_dtrsm(CBLAS_ORDER     layout,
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
                     CBLAS_INT       ldb);
  /*! @} */

#if defined(__cplusplus)
}
#endif

#endif
