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
  std::vector<double> x = {1, 2, 3, 4};

  // A std::span becomes a view with a stride of one
  auto const          v = mbs::as_vector(std::span(x));

  std::cout << "size " << v.size() << ", stride " << v.stride() << ", v[2] = " << v[ 2 ] << "\n";
}
//! [snippet]
