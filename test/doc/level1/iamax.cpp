//======================================================================================================================
/*
  SPDX-FileCopyrightText: MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
//! [snippet]
#include <cstddef>
#include <iostream>
#include <meatballs/meatballs.hpp>
#include <span>
#include <vector>

int main()
{
  std::vector<double>  x = {1, -7, 7, 3};

  // -7 and 7 have the same magnitude, and the index of the first is returned
  std::ptrdiff_t const i = mbs::iamax(std::span(x));

  std::cout << "i = " << i << "\n";
}
//! [snippet]
