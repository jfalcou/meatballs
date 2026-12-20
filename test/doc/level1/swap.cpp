#include <iostream>
#include <meatballs/meatballs.hpp>
#include <span>
#include <vector>

int main()
{
  std::vector<double> x = {1, 2}, y = {3, 4};

  mbs::swap(std::span(x), std::span(y));

  std::cout << "x = " << x[ 0 ] << " " << x[ 1 ] << "\n";
  std::cout << "y = " << y[ 0 ] << " " << y[ 1 ] << "\n";
}
