//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <iostream>
#include <meatballs/meatballs.hpp>
#include <span>
#include <vector>

int main()
{
  std::vector<double>    x = {1, 2, 3}, y = {4, 5, 6}, v(2);
  std::vector<double>    a = {1, 2, 3, 4, 5, 6}, b = {1, 0, 1, 0, 1, 1}, c(4);

  mbs::matrix_view const A(a.data(), 2, 3, mbs::layout::row_major);
  mbs::matrix_view const B(b.data(), 2, 3, mbs::layout::row_major);
  mbs::matrix_view const C(c.data(), 2, 2, mbs::layout::row_major);

  // Level 1: the dot product of two vectors
  std::cout << "x . y = " << mbs::dot(std::span(x), std::span(y)) << "\n";

  // Level 2: a matrix-vector product
  mbs::gemv(1., A, std::span(x), 0., std::span(v));
  std::cout << "A x   = " << v[ 0 ] << " " << v[ 1 ] << "\n";

  // Level 3: the product of a matrix and the transpose of another
  mbs::gemm(1., A, mbs::transpose(B), 0., C);
  std::cout << "A B^T = " << C(0, 0) << " " << C(0, 1) << "\n";
  std::cout << "        " << C(1, 0) << " " << C(1, 1) << "\n";
}
//! [snippet]
