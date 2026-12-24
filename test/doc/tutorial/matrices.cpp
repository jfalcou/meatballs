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
  std::vector<double>    a = {1, 2, 3, 4, 5, 6};
  std::vector<double>    x = {1, 1, 1}, u = {1, 1}, y(2), z(3), w(2);

  mbs::matrix_view const A(a.data(), 2, 3, mbs::layout::row_major);

  mbs::gemv(1., A, std::span(x), 0., std::span(y));
  std::cout << "A x   = " << y[ 0 ] << " " << y[ 1 ] << "\n";

  mbs::gemv(1., mbs::transpose(A), std::span(u), 0., std::span(z));
  std::cout << "A^T u = " << z[ 0 ] << " " << z[ 1 ] << " " << z[ 2 ] << "\n";

  // The last two columns of A, whose rows start 3 elements apart
  mbs::matrix_view const B(a.data() + 1, 2, 2, mbs::layout::row_major, 3);
  mbs::gemv(1., B, std::span(u), 0., std::span(w));
  std::cout << "B u   = " << w[ 0 ] << " " << w[ 1 ] << "\n";
}
//! [snippet]
