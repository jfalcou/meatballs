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
  std::vector<double>    x = {1, 2, 3, 4};

  // A view with a stride of -1 starts at its element 0, here the last element of x
  mbs::vector_view const v(x.data() + 3, 4, -1);

  std::cout << "*mbs::data(v) = " << *mbs::data(v) << ", v[3] = " << v[ 3 ] << "\n";
}
//! [snippet]
