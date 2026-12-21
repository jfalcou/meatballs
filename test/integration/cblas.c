/*====================================================================================================================*/
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
/*====================================================================================================================*/
#include <meatballs/cblas.h>
#include <stdio.h>

double ddot_(CBLAS_INT const*, double const*, CBLAS_INT const*, double const*, CBLAS_INT const*);

int main(void)
{
  double    a[] = {1, 2, 3, 4, 5, 6}, x[] = {1, 1, 1}, y[2];
  CBLAS_INT n = 2, inc = 1;
  double    dot;

  cblas_dgemv(CblasRowMajor, CblasNoTrans, 2, 3, 1., a, 3, x, 1, 0., y, 1);
  dot = ddot_(&n, y, &inc, y, &inc);

  printf("y = %g %g, y.y = %g\n", y[0], y[1], dot);
  return (y[0] == 6. && y[1] == 15. && dot == 261.) ? 0 : 1;
}
