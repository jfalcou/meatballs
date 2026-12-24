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
  // With mbs::unit_diagonal, the diagonal is taken as ones and the 99s are not read
  std::vector<double> ap = {99, 1, 99};
  std::vector<double> x  = {1, 2};

  mbs::tpsv(mbs::unit_diagonal(mbs::lower(mbs::packed(ap.data(), 2))), std::span(x));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << "\n";
}
//! [snippet]
