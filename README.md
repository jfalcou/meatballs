<img src="https://raw.githubusercontent.com/jfalcou/meatballs/refs/heads/main/doc/logo.svg" alt="MEATBALLS logo: a lower triangular matrix of discs in shades of tomato red, one, two, and three to a row" data-canonical-src="https://jfalcou.github.io/meatballs/logo.svg" align="left" width="8%" height="8%" />

# MEATBALLS - Algebra simple as 1, 2, 3

[![Release](https://img.shields.io/github/v/release/jfalcou/meatballs?style=plastic&label=release)](https://github.com/jfalcou/meatballs/releases/latest)
[![License](https://img.shields.io/badge/license-BSL-green?style=plastic)](./LICENSE.md)
[![Discord](https://img.shields.io/discord/692734675726237696?style=plastic)](https://discord.com/channels/692734675726237696/692735300522344468)
[![Integration](https://github.com/jfalcou/meatballs/actions/workflows/integration.yml/badge.svg)](https://github.com/jfalcou/meatballs/actions/workflows/integration.yml)
[![Coverage](https://img.shields.io/endpoint?url=https://jfalcou.github.io/meatballs/coverage/badge.json&style=plastic&cacheSeconds=1800)](https://jfalcou.github.io/meatballs/coverage/)
[![CI](https://github.com/jfalcou/meatballs/actions/workflows/ci.yml/badge.svg?event=schedule)](https://github.com/jfalcou/meatballs/actions/workflows/ci.yml?query=event%3Aschedule)

**MEATBALLS** is a header-only C++20 implementation of the three BLAS levels, for vectors and
matrices of `float` and `double`. The BLAS (Basic Linear Algebra Subprograms) are a standard set
of routines for vector and matrix operations.

<br clear="left"/>

## Features

- **BLAS levels 1, 2, and 3**: each routine is named after its BLAS counterpart without the type
  prefix, so `mbs::axpy` is both `saxpy` and `daxpy`.
- **Views**: the arguments are views of storage owned by the caller, with any stride and storage
  order.
- **SIMD and threads**: the kernels are vectorized with [EVE](https://jfalcou.github.io/eve) and run
  on OpenMP threads, without assembly. EVE provides portable SIMD wrappers.
- **CBLAS interface**: a source file defines the CBLAS functions and the Fortran BLAS symbols for
  `float` and `double` under their reference names, and a project compiles it with its own flags.

## Example

The header `meatballs/meatballs.hpp` includes the whole library.

One routine of each level, on vectors and matrices stored in `std::vector`:

```cpp
#include <iostream>
#include <meatballs/meatballs.hpp>
#include <span>
#include <vector>

int main()
{
  std::vector<double>    x = {1, 2, 3}, y = {4, 5, 6}, v(2);
  std::vector<double>    a = {1, 2, 3, 4, 5, 6}, b = {1, 0, 1, 0, 1, 1}, c(4);

  mbs::matrix_view const A(a.data(), 2, 3, mbs::layout::row_major);
  mbs::matrix_view const B(b.data(), 2, 3, mbs::layout::row_major);
  mbs::matrix_view const C(c.data(), 2, 2, mbs::layout::row_major);

  // Level 1: the dot product of two vectors
  std::cout << "x . y = " << mbs::dot(std::span(x), std::span(y)) << "\n";

  // Level 2: a matrix-vector product
  mbs::gemv(1., A, std::span(x), 0., std::span(v));
  std::cout << "A x   = " << v[ 0 ] << " " << v[ 1 ] << "\n";

  // Level 3: the product of a matrix and the transpose of another
  mbs::gemm(1., A, mbs::transpose(B), 0., C);
  std::cout << "A B^T = " << C(0, 0) << " " << C(0, 1) << "\n";
  std::cout << "        " << C(1, 0) << " " << C(1, 1) << "\n";
}
```

```text
x . y = 32
A x   = 14 32
A B^T = 4 5
        10 11
```

## Installation

The target to link is `meatballs::meatballs`, which also links EVE and OpenMP.

### CPM

With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake) included in the project:

```cmake
CPMAddPackage ( NAME meatballs
                GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git"
                GIT_TAG main
              )

target_link_libraries(my_app PUBLIC meatballs::meatballs)
```

### FetchContent

```cmake
include(FetchContent)

FetchContent_Declare(meatballs GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git" GIT_TAG main)
FetchContent_MakeAvailable(meatballs)

target_link_libraries(my_app PUBLIC meatballs::meatballs)
```

### Git clone

```bash
git clone https://github.com/jfalcou/meatballs.git
cmake -S meatballs -B build -DCMAKE_INSTALL_PREFIX=<prefix> -DMEATBALLS_BUILD_TEST=OFF
cmake --install build
```

The installation copies EVE under the same prefix as **MEATBALLS**. With that prefix in
`CMAKE_PREFIX_PATH`, a project finds the library with:

```cmake
find_package(meatballs CONFIG REQUIRED)
target_link_libraries(my_app PUBLIC meatballs::meatballs)
```

## Supported Compilers

- C++20.
- g++ 15 and 16, clang++ 22, and Apple clang on macOS, as tested in CI.
- [EVE](https://jfalcou.github.io/eve), and OpenMP as an option.

## Documentation

The documentation is at [jfalcou.github.io/meatballs](https://jfalcou.github.io/meatballs):

- the [installation](https://jfalcou.github.io/meatballs/setup.html) and the
  [mathematical background](https://jfalcou.github.io/meatballs/math_background.html).
- the reference for the
  [level 1](https://jfalcou.github.io/meatballs/group__meatballs__level1.html),
  [level 2](https://jfalcou.github.io/meatballs/group__meatballs__level2.html), and
  [level 3](https://jfalcou.github.io/meatballs/group__meatballs__level3.html) routines.
- the reference for the
  [CBLAS interface](https://jfalcou.github.io/meatballs/group__meatballs__cblas.html), the
  [views](https://jfalcou.github.io/meatballs/group__meatballs__views.html), and the
  [configuration](https://jfalcou.github.io/meatballs/group__meatballs__configuration.html).

## Building and Testing

Each routine is tested against OpenBLAS, or Accelerate on macOS, through CBLAS:

```bash
cmake -S . -B build -G Ninja
cmake --build build --target meatballs-test
ctest --test-dir build
```

Three options configure the development build:

- `MEATBALLS_BUILD_DOCUMENTATION=ON` adds the `meatballs-doxygen` target.
- `MEATBALLS_ENABLE_SANITIZERS=ON` builds the tests under ASan and UBSan.
- `MEATBALLS_ENABLE_COVERAGE=ON` adds the `meatballs-coverage-report` target.

## Contributing

Issues and pull requests go to [jfalcou/meatballs](https://github.com/jfalcou/meatballs/issues).
The contributors are listed in [CONTRIBUTORS](./CONTRIBUTORS).

## License

**MEATBALLS** is distributed under the [Boost Software License 1.0](./LICENSE.md).
