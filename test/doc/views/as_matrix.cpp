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
#include <vector>

struct square
{
  double*        elements;
  std::ptrdiff_t n;
};

// A square matrix stored by rows models mbs::strided_matrix through its mbs::view_traits
template<> struct mbs::view_traits<square>
{
  using value_type                     = double;
  static constexpr int            rank = 2;
  static constexpr std::ptrdiff_t size(square const& s, int) { return s.n; }
  static constexpr std::ptrdiff_t stride(square const& s, int d) { return d == 0 ? s.n : 1; }
  static constexpr double*        data(square const& s) { return s.elements; }
};

int main()
{
  std::vector<double> a = {1, 2, 3, 4};

  auto const          A = mbs::as_matrix(square {a.data(), 2});

  std::cout << "A(1, 0) = " << A(1, 0) << ", strides " << A.stride(0) << " " << A.stride(1) << "\n";
}
//! [snippet]
