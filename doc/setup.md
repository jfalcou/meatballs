Installation {#setup}
============

# Prerequisites

- C++ standard: C++20.
- Compilers tested in CI:
  - GCC 15 and 16
  - Clang 22
  - Apple Clang, on macOS 15
- CMake 3.24 or later.
- Ninja, which `-G Ninja` selects as the CMake generator.
- [EVE](https://jfalcou.github.io/eve/), which provides portable SIMD wrappers.
- OpenMP, for the [threads](@ref setup-threads), unless `MEATBALLS_USE_OPENMP` is `OFF`.

When it is configured, the **MEATBALLS** CMake project fetches EVE and the
[**COPACABANA**](https://github.com/jfalcou/copacabana) CMake functions over the network. With the option
[`MEATBALLS_EXTERNAL_DEPENDENCIES`](@ref testing-options), it takes them from the environment instead.

# Installation

The CMake target to link is `meatballs::meatballs`, which sets the include path, enables C++20, and links EVE and
OpenMP. The library is header-only, so a project that uses it has no build step for it.

## CPM {#setup-cpm}

With [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake) included in the project:

```cmake
CPMAddPackage(NAME meatballs GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git" GIT_TAG main)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE meatballs::meatballs)
```

## FetchContent {#setup-fetchcontent}

FetchContent declares the library and makes its target available:

```cmake
include(FetchContent)
FetchContent_Declare(meatballs GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git" GIT_TAG main)
FetchContent_MakeAvailable(meatballs)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE meatballs::meatballs)
```

## Git clone {#setup-git-clone}

The library installs under a prefix the user chooses:

```bash
git clone https://github.com/jfalcou/meatballs.git
cmake -S meatballs -B meatballs/build -G Ninja -DMEATBALLS_BUILD_TEST=OFF
cmake --install meatballs/build --prefix <prefix>
```

The command installs EVE under the same prefix. A project configured with `-DCMAKE_PREFIX_PATH=<prefix>` finds both
libraries with:

```cmake
find_package(meatballs CONFIG REQUIRED)
add_executable(my_app main.cpp)
target_link_libraries(my_app PRIVATE meatballs::meatballs)
```

Without CMake, the compiler takes `-std=c++20` and `-I<prefix>/include`.

# First program {#setup-first}

The header `<meatballs/meatballs.hpp>` declares every routine and every view of the library. The program computes
`y + 2 x` for two vectors:

@godbolt{doc/level1/axpy.cpp,snippet}

# Instruction sets {#setup-simd}

The compiler flags select the SIMD instruction set of the routines:

- `-mavx2 -mfma`: AVX2.
- `-march=skylake-avx512`: AVX-512.
- `-march=native`: the build machine's instruction set.
- no flag: the base instruction set, which is SSE2 on x86-64 and NEON on AArch64.

# Threads {#setup-threads}

The routines run on OpenMP threads when the compiler enables OpenMP, which GCC and Clang do with `-fopenmp`. Otherwise,
they run on one thread. The environment variable `OMP_NUM_THREADS` sets the number of threads.

The CMake option `MEATBALLS_USE_OPENMP` links OpenMP to `meatballs::meatballs`. It is `ON` by default. A build with
Apple Clang takes `-DMEATBALLS_USE_OPENMP=OFF`, since this compiler has no OpenMP.

# CBLAS interface {#setup-cblas}

The source file `src/cblas.cpp` defines the functions of the [CBLAS interface](@ref meatballs_cblas), and a project
compiles it as one of its own sources, with its own flags.

With CPM, a C project adds the file to its sources and links `meatballs::meatballs`:

```cmake
project(my_c_app LANGUAGES C CXX)
CPMAddPackage(NAME meatballs GIT_REPOSITORY "https://github.com/jfalcou/meatballs.git" GIT_TAG main)
add_executable(my_c_app main.c ${meatballs_SOURCE_DIR}/src/cblas.cpp)
target_link_libraries(my_c_app PRIVATE meatballs::meatballs)
```

The installation copies the file to `share/meatballs/cblas.cpp`, and the CMake package sets `MEATBALLS_CBLAS_SOURCE` to
its path:

```cmake
project(my_c_app LANGUAGES C CXX)
find_package(meatballs CONFIG REQUIRED)
add_executable(my_c_app main.c ${MEATBALLS_CBLAS_SOURCE})
target_link_libraries(my_c_app PRIVATE meatballs::meatballs)
```

In both cases, the program also links the compiler's C++ and OpenMP runtimes, which are `libstdc++` and `libgomp` with
GCC.
