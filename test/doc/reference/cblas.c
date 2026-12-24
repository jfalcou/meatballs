//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <meatballs/cblas.h>
#include <stdio.h>

int main(void)
{
  double a[] = {1, 2, 3, 4, 5, 6}, x[] = {1, 1, 1}, y[2];

  /* y = A x, with A of 2 rows and 3 columns stored by rows */
  cblas_dgemv(CblasRowMajor, CblasNoTrans, 2, 3, 1., a, 3, x, 1, 0., y, 1);

  printf("y = %g %g\n", y[0], y[1]);
  return 0;
}
//! [snippet]
