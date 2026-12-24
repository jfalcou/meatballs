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
  std::vector<double>    a(4), x = {1, 0}, y = {0, 1};

  // x y^T + y x^T has ones off the diagonal, and its lower triangle is written
  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::syr2(1., std::span(x), std::span(y), mbs::lower(A));

  std::cout << "A = " << A(0, 0) << " " << A(0, 1) << "\n";
  std::cout << "    " << A(1, 0) << " " << A(1, 1) << "\n";
}
//! [snippet]
