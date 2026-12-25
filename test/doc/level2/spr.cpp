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
  std::vector<double> ap(3), x = {1, 2};

  mbs::spr(1., std::span(x), mbs::lower(mbs::packed(ap.data(), 2)));

  std::cout << "ap = " << ap[ 0 ] << " " << ap[ 1 ] << " " << ap[ 2 ] << "\n";
}
//! [snippet]
