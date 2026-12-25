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
  std::vector<double> x = {1, 2, 3, 4, 5};

  // A stride of 2 selects the elements 0, 2, and 4
  mbs::scal(10., mbs::vector_view(x.data(), 3, 2));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << " " << x[ 2 ] << " " << x[ 3 ] << " " << x[ 4 ]
            << "\n";
}
//! [snippet]
