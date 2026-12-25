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
  std::vector<double>    a(6);

  // In this row-major matrix, the elements of a row are adjacent and those of a column are 3 apart
  mbs::matrix_view const A(a.data(), 2, 3, mbs::layout::row_major);

  std::cout << "stride(A, 0) = " << mbs::stride(A, 0) << ", stride(A, 1) = " << mbs::stride(A, 1)
            << "\n";
}
//! [snippet]
