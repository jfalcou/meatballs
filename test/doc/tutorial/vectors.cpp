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
  std::vector<double>    points = {1, 10, 2, 20, 3, 30};

  // Three points as x0 y0 x1 y1 x2 y2, so the coordinates of one axis are 2 elements apart
  mbs::vector_view const x(points.data(), 3, 2);
  mbs::vector_view const y(points.data() + 1, 3, 2);

  std::cout << "x . y   = " << mbs::dot(x, y) << "\n";

  mbs::axpy(2., x, y);
  std::cout << "y + 2 x = " << y[ 0 ] << " " << y[ 1 ] << " " << y[ 2 ] << "\n";
}
//! [snippet]
