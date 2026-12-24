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
  // The factor L of [[4, 2], [2, 10]] by columns, with 99 above its diagonal
  std::vector<double>    l = {2, 1, 99, 3}, x = {8, 22};

  mbs::matrix_view const L(l.data(), 2, 2, mbs::layout::col_major);

  mbs::trsv(mbs::lower(L), std::span(x));
  mbs::trsv(mbs::transpose(mbs::lower(L)), std::span(x));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << "\n";
}
//! [snippet]
