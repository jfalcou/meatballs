Installation {#setup}
============

# Prerequisites

**MEATBALLS** is a header-only C++20 library, tested in CI with the following compilers:

| Compiler | Tested in CI                 |
| -------- | ---------------------------- |
| g++      | 15 and 16                    |
| clang++  | 22, and Apple clang on macOS |

It depends on:

  + [EVE](https://jfalcou.github.io/eve), which provides portable SIMD wrappers.
  + OpenMP, optionally, for multithreading.
  + CMake 3.24 or above, for the CMake package and the tests.

As the library and EVE are header-only, their include directories are all a project needs.

The compiler flags select the SIMD instruction set:

  + `-mavx2 -mfma` for AVX2.
  + `-march=skylake-avx512` for AVX-512.
  + `-march=native` for the build machine's instruction set.
  + no flag for the base instruction set, which is SSE2 on x86-64 and NEON on AArch64.

# Installation

The target to link is `meatballs::meatballs`, which also links EVE and OpenMP.

## CPM {#setup-cpm}

With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake) included in the project:

```cmake
CPMAddPackage ( NAME meatballs
                GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git"
                GIT_TAG main
              )

target_link_libraries(my_app PUBLIC meatballs::meatballs)
```

## FetchContent {#setup-fetchcontent}

```cmake
include(FetchContent)

FetchContent_Declare(meatballs GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git" GIT_TAG main)
FetchContent_MakeAvailable(meatballs)

target_link_libraries(my_app PUBLIC meatballs::meatballs)
```

## Git clone {#setup-git-clone}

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

# CBLAS interface {#setup-cblas}

The [CBLAS interface](@ref meatballs_cblas) is implemented in `src/cblas.cpp`, which a project
compiles like one of its own sources, with its own flags.

Linking `meatballs::meatballs` adds the compiler's C++ and OpenMP runtimes (`libstdc++` and
`libgomp` with g++) to the program.

With CPM, a C project adds the file to its sources and links `meatballs::meatballs`:

```cmake
project(my_c_app LANGUAGES C CXX)

CPMAddPackage ( NAME meatballs
                GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git"
                GIT_TAG main
              )

add_executable(my_c_app main.c ${meatballs_SOURCE_DIR}/src/cblas.cpp)
target_link_libraries(my_c_app PRIVATE meatballs::meatballs)
```

The installation copies the file to `share/meatballs/cblas.cpp`, and the package sets
`MEATBALLS_CBLAS_SOURCE` to its path:

```cmake
project(my_c_app LANGUAGES C CXX)

find_package(meatballs CONFIG REQUIRED)

add_executable(my_c_app main.c ${MEATBALLS_CBLAS_SOURCE})
target_link_libraries(my_c_app PRIVATE meatballs::meatballs)
```

# Threads

The routines run on OpenMP threads when OpenMP is enabled (`-fopenmp` with g++ and clang), and on
one thread otherwise:

  + the environment variable `OMP_NUM_THREADS` sets the number of threads.
  + the CMake option `MEATBALLS_USE_OPENMP=OFF` disables OpenMP, which Apple clang does not
    provide.

# Tests

Each routine is tested against OpenBLAS, or Accelerate on macOS, through CBLAS. The test build
finds it with `find_package(BLAS)`, while a project that uses the library needs no BLAS.

```bash
cmake -S . -B build -G Ninja
cmake --build build --target meatballs-test
ctest --test-dir build
```

Three options configure the development build:

  + `MEATBALLS_BUILD_DOCUMENTATION=ON` adds the `meatballs-doxygen` target.
  + `MEATBALLS_ENABLE_SANITIZERS=ON` builds the tests under ASan and UBSan.
  + `MEATBALLS_ENABLE_COVERAGE=ON` adds the `meatballs-coverage-report` target.
