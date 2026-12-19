<img src="https://raw.githubusercontent.com/jfalcou/meatballs/refs/heads/main/doc/logo.svg" alt="MEATBALLS Logo: a lower triangular matrix of discs in shades of tomato red, one, two, and three to a row" data-canonical-src="https://jfalcou.github.io/meatballs/logo.svg" width="8%" align="left"/>

# MEATBALLS

**MEATBALLS** implements the BLAS routines of levels 1, 2, and 3 in C++20, with
[EVE](https://github.com/jfalcou/eve) for the SIMD instructions and OpenMP for the threads, and without
assembly. Its name is a typo of metaBLAS.

## Getting it

```cmake
CPMAddPackage(NAME MEATBALLS GIT_REPOSITORY https://github.com/jfalcou/meatballs GIT_TAG main)
target_link_libraries(mine PRIVATE meatballs::meatballs)
```

Or point CMake at an installed copy:

```cmake
find_package(meatballs REQUIRED)
target_link_libraries(mine PRIVATE meatballs::meatballs)
```

`MEATBALLS_USE_OPENMP=OFF` runs every routine on one thread, and drops the dependency on OpenMP.

## Building it

The tests compare each routine with the CBLAS of OpenBLAS, or of Accelerate on macOS, which the build
finds with `find_package(BLAS)`:

```bash
cmake -S . -B build -G Ninja
cmake --build build --target meatballs-test
ctest --test-dir build
```

`MEATBALLS_BUILD_DOCUMENTATION=ON` adds the `meatballs-doxygen` target, `MEATBALLS_ENABLE_SANITIZERS=ON`
builds the tests under ASan and UBSan, and `MEATBALLS_ENABLE_COVERAGE=ON` adds `meatballs-coverage-report`.

## Contributors

Cyril Dubos ([@cyrildubos](https://github.com/cyrildubos)) wrote the first levels 1 and 2, and Trévis Morvany
([@tretre91](https://github.com/tretre91)) the first GEMM. `CONTRIBUTORS` lists every contributor.
