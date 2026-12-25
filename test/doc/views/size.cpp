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
  std::vector<double>    a(6);

  // The size along dimension 0 is the number of rows, and along dimension 1 the number of columns
  mbs::matrix_view const A(a.data(), 2, 3, mbs::layout::row_major);

  std::cout << "rows " << mbs::size(A, 0) << ", columns " << mbs::size(A, 1) << ", elements of a "
            << mbs::size(std::span(a)) << "\n";
}
//! [snippet]
