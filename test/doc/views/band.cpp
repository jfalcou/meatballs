//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <iostream>
#include <meatballs/meatballs.hpp>
#include <vector>

int main()
{
  // Column j of the storage contains the elements (j - 1, j), (j, j), and (j + 1, j) of the band
  std::vector<double> s = {0, 1, 8, 5, 2, 9, 6, 3, 10, 7, 4, 0};

  auto const A = mbs::band(mbs::matrix_view(s.data(), 3, 4, mbs::layout::col_major), 4, 4, 1, 1);

  std::cout << "A(0, 1) = " << A(0, 1) << ", A(1, 1) = " << A(1, 1) << ", A(2, 1) = " << A(2, 1)
            << "\n";
}
//! [snippet]
