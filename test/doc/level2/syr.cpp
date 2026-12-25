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
  std::vector<double>    a(4), x = {1, 2};

  // Only the lower triangle is written, and a[2] stays 0
  mbs::matrix_view const A(a.data(), 2, 2, mbs::layout::col_major);
  mbs::syr(1., std::span(x), mbs::lower(A));

  std::cout << "A = " << A(0, 0) << " " << A(0, 1) << "\n";
  std::cout << "    " << A(1, 0) << " " << A(1, 1) << "\n";
}
//! [snippet]
