#include <iostream>
#include <meatballs/meatballs.hpp>
#include <vector>

int main()
{
  using enum mbs::cblas::order;
  using enum mbs::cblas::transpose;
  using mbs::cblas::dgemv;

  std::vector<double> a = {1, 2, 3, 4, 5, 6}, x = {1, 1, 1}, y(2);

  // The cblas_dgemv arguments: y = A x, with A of 2 rows and 3 columns stored by rows
  dgemv(row_major, no_trans, 2, 3, 1., a.data(), 3, x.data(), 1, 0., y.data(), 1);

  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << "\n";
}
