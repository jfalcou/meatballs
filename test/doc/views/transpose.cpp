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
  std::vector<double>    a = {1, 2, 3, 4, 5, 6};

  // mbs::transpose swaps a view's extents and strides, and copies no element
  mbs::matrix_view const A(a.data(), 2, 3, mbs::layout::row_major);
  auto const             At = mbs::transpose(A);

  std::cout << "At is " << At.rows() << " by " << At.cols() << ", At(2, 1) = " << At(2, 1) << "\n";
}
//! [snippet]
