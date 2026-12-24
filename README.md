<img src="doc/logo.svg" alt="MEATBALLS logo" width="8%" align="left"/>

# MEATBALLS - Algebra simple as 1, 2, 3

[![Integration](https://github.com/jfalcou/meatballs/actions/workflows/integration.yml/badge.svg)](https://github.com/jfalcou/meatballs/actions/workflows/integration.yml)
[![Coverage](https://img.shields.io/endpoint?url=https://jfalcou.github.io/meatballs/coverage/badge.json&style=plastic&cacheSeconds=1800)](https://jfalcou.github.io/meatballs/coverage/)
[![CI](https://github.com/jfalcou/meatballs/actions/workflows/ci.yml/badge.svg?event=schedule)](https://github.com/jfalcou/meatballs/actions/workflows/ci.yml?query=event%3Aschedule)

[![Release](https://img.shields.io/github/v/release/jfalcou/meatballs?style=plastic&label=release)](https://github.com/jfalcou/meatballs/releases/latest)
[![License](https://img.shields.io/badge/license-BSL-green?style=plastic)](./LICENSE.md)
[![Discord](https://img.shields.io/discord/692734675726237696?style=plastic)](https://discord.gg/8A4Q4HkhcW)

<br clear="left"/>

**MEATBALLS** is a header-only C++20 implementation of the three BLAS levels, for vectors and matrices of `float` and
`double`. The BLAS (Basic Linear Algebra Subprograms) are a standard set of routines for vector and matrix operations.

## Features

- **BLAS levels 1, 2, and 3**: each routine is named after its BLAS counterpart without the type prefix, so `mbs::axpy`
  is both `saxpy` and `daxpy`.
- **Views**: the arguments are views of storage owned by the caller, with any stride and storage order.
- **SIMD and threads**: the kernels are vectorized with [EVE](https://jfalcou.github.io/eve/) and run on OpenMP threads,
  without assembly. EVE provides portable SIMD wrappers.
- **CBLAS interface**: a source file defines the CBLAS functions and the Fortran BLAS symbols for `float` and `double`
  under their reference names, and a project compiles it with its own flags.
- **Header-only**: the header `<meatballs/meatballs.hpp>` contains the whole library, and the CMake target
  `meatballs::meatballs` sets its include path and its C++ standard, and links EVE and OpenMP.
- **Version**: `mbs::version` gives the major and minor version numbers, and `mbs::codename` the release name.

## Example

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

With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake):

```cmake
CPMAddPackage(NAME meatballs GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git" GIT_TAG main)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE meatballs::meatballs)
```

**MEATBALLS** can also be fetched by [FetchContent](https://jfalcou.github.io/meatballs/setup.html#setup-fetchcontent)
or [cloned with Git](https://jfalcou.github.io/meatballs/setup.html#setup-git-clone).

## Supported Compilers

**MEATBALLS** compiles as C++20 with one of these compilers:

| Compiler | Minimum version |
|---|---|
| GCC | 15 |
| Clang | 22 |
| Apple Clang | macOS 15 default |

## Documentation

The **MEATBALLS** documentation is online at [https://jfalcou.github.io/meatballs](https://jfalcou.github.io/meatballs).

## Building and Testing

The tests compare each routine with OpenBLAS on Linux and with Accelerate on macOS:

```bash
cmake -S . -B build -G Ninja
cmake --build build --target meatballs-test
ctest --test-dir build
```

`cmake --list-presets` lists the presets in `CMakePresets.json`, one per compiler and configuration.

| Option | Default | Effect |
|---|---|---|
| `MEATBALLS_BUILD_TEST` | `ON` in the top-level project, `OFF` in a subproject | builds the tests |
| `MEATBALLS_BUILD_DOCUMENTATION` | `OFF` | adds the target `meatballs-doxygen` |
| `MEATBALLS_ENABLE_SANITIZERS` | `OFF` | builds the tests with ASan and UBSan |
| `MEATBALLS_ENABLE_COVERAGE` | `OFF` | adds the target `meatballs-coverage-report` |
| `MEATBALLS_COMPILE_COST` | `OFF` | measures the peak memory and the CPU time that each test takes to compile |
| `MEATBALLS_BUILD_BENCHMARKS` | `OFF` | adds the target `meatballs-bench` |
| `MEATBALLS_USE_OPENMP` | `ON` | links OpenMP, so that the routines run on threads |
| `MEATBALLS_EXTERNAL_DEPENDENCIES` | `OFF` | takes the installed dependencies, and **COPACABANA** from `COPACABANA_SOURCE_DIR`, without fetching them |

## Contributing

Bug reports and feature requests are filed as [issues](https://github.com/jfalcou/meatballs/issues), and changes are
submitted as pull requests. A pull request follows the [contribution guide](CONTRIBUTING.md).

The project's [pre-commit](https://pre-commit.com/) hooks format the code before each commit, once
`cmake --build build --target meatballs-setup-hooks` installs them.

Every participant follows the [code of conduct](CODE_OF_CONDUCT.md).

The contributors are listed in [CONTRIBUTORS](CONTRIBUTORS).

## License

**MEATBALLS** is distributed under the [Boost Software License, Version 1.0](https://opensource.org/licenses/BSL-1.0):

```text
Boost Software License - Version 1.0 - August 17th, 2003

Copyright : MEATBALLS Project Contributors

Permission is hereby granted, free of charge, to any person or organization obtaining a copy of the
software and accompanying documentation covered by this license (the "Software") to use, reproduce,
display, distribute, execute, and transmit the Software, and to prepare derivative works of the
Software, and to permit third-parties to whom the Software is furnished to do so, all subject to the
following:

The copyright notices in the Software and this entire statement, including the above license grant,
this restriction and the following disclaimer, must be included in all copies of the Software, in
whole or in part, and all derivative works of the Software, unless such copies or derivative works
are solely in the form of machine-executable object code generated by a source language processor.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT
NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE, TITLE AND
NON-INFRINGEMENT. IN NO EVENT SHALL THE COPYRIGHT HOLDERS OR ANYONE DISTRIBUTING THE SOFTWARE
BE LIABLE FOR ANY DAMAGES OR OTHER LIABILITY, WHETHER IN CONTRACT, TORT OR OTHERWISE, ARISING
FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
```
