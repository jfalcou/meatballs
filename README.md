# MEATBALLS

BLAS levels 1, 2, and 3 in C++20, with EVE and OpenMP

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

## Building it

```bash
cmake -S . -B build -G Ninja
cmake --build build --target meatballs-test
ctest --test-dir build
```

`MEATBALLS_BUILD_DOCUMENTATION=ON` adds the `meatballs-doxygen` target, `MEATBALLS_ENABLE_SANITIZERS=ON`
builds the tests under ASan and UBSan, and `MEATBALLS_ENABLE_COVERAGE=ON` adds `meatballs-coverage-report`.
