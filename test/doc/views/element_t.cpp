#include <iostream>
#include <meatballs/meatballs.hpp>
#include <span>
#include <type_traits>

int main()
{
  // A span of const elements is a read-only view, so its element type is const
  using T = mbs::element_t<std::span<double const>>;

  std::cout << std::boolalpha << "const: " << std::is_const_v<T> << "\n";
}
