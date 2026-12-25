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

  // Column 1 of the 2 by 3 row-major matrix a, as a view whose elements are 3 apart
  mbs::vector_view const c(a.data() + 1, 2, 3);

  std::cout << "c = " << c[ 0 ] << " " << c[ 1 ] << "\n";
}
//! [snippet]
