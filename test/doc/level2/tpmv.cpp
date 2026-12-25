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
  // The upper triangle of [[1, 2], [0, 3]], packed column by column
  std::vector<double> ap = {1, 2, 3};
  std::vector<double> x  = {1, 1};

  mbs::tpmv(mbs::transpose(mbs::upper(mbs::packed(ap.data(), 2))), std::span(x));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << "\n";
}
//! [snippet]
