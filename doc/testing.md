Testing MEATBALLS {#testing}
=================

# Reference BLAS {#testing-reference}

The tests compare each routine with its counterpart in another BLAS, called through its CBLAS interface:

- on Linux, the BLAS is [OpenBLAS](https://www.openblas.net), which Ubuntu provides in the package `libopenblas-dev`.
- on macOS, it is Accelerate, which is part of the system.

The configure step finds this library with `find_package(BLAS)`, and stops when it is missing. A project that uses
**MEATBALLS** needs no other BLAS.

# Running the tests {#testing-run}

The tests build and run from the root of a [repository clone](@ref setup-git-clone):

```bash
cmake -S . -B build -G Ninja
cmake --build build --target meatballs-test
ctest --test-dir build
```

The tests are outside the default target, so `cmake --build build` alone builds none of them. Each source file has its
own target, named after its path, and each directory has a target that builds every test below it:

| Target | Tested part |
|---|---|
| `meatballs-test` | the whole library |
| `unit.exe` | the C++ routines and the version |
| `unit.level1.exe` | the level 1 routines |
| `unit.cblas.exe` | the CBLAS functions |
| `unit.cblas.fortran.exe` | the Fortran symbols |
| `unit.cblas.preconditions.exe` | the argument checks in the CBLAS functions |
| `config.unit.exe` | the precondition checks |
| `doc.exe` | the documentation examples |

`ctest -R` runs the tests whose name matches a regular expression, as in `ctest --test-dir build -R unit.level1.exe`.

`CMakePresets.json` has one preset per compiler and configuration, and `cmake --list-presets` lists them.
`cmake --preset gcc-sanitize` configures the build tree `build/gcc-sanitize`, and each preset has its tree under
`build/`.

# CMake options {#testing-options}

The build takes these CMake options:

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

Options are passed on the configure line, as in
`cmake -S . -B build-sanitize -G Ninja -DMEATBALLS_ENABLE_SANITIZERS=ON`.

# Benchmarks {#testing-benchmarks}

`benchmarks/runtime` has the runtime benchmarks, one source file per BLAS level. They measure each routine and its
OpenBLAS counterpart with the [TTS benchmark runner](https://jfalcou.github.io/tts/benchmarking.html), and build with
`MEATBALLS_BUILD_BENCHMARKS` in a Release configuration:

```bash
cmake -S . -B build-bench -G Ninja -DCMAKE_BUILD_TYPE=Release -DMEATBALLS_BUILD_BENCHMARKS=ON \
      -DCMAKE_CXX_FLAGS="-mavx2 -mfma"
cmake --build build-bench --target meatballs-bench
./build-bench/benchmarks/runtime.level1.exe
```

Each program first prints the thread count of both libraries. The tables give the time per floating-point operation. The
first row gives the OpenBLAS time, to which the speedups are relative.

The runtime benchmarks include `nanobench.h`, and the target `tts::benchmarks` adds this header's folder to the
include path. An installed **TTS** has no such target, so with `MEATBALLS_EXTERNAL_DEPENDENCIES`, CMake searches for
that folder and stores it in `MEATBALLS_NANOBENCH_INCLUDE_DIR`. Without that folder, the build leaves the runtime
benchmarks out.

# Test layout {#testing-layout}

The `test` directory has five kinds of sources:

- `test/unit`: each source file is a [TTS](https://jfalcou.github.io/tts/) program, compiled to the test
  `unit.<file>.exe`.
- `test/doc`: each source file is an example that a page shows, compiled to the test `doc.<directory>.<file>.exe`.
- `test/config`: the unit tests and the examples on precondition checks, compiled with an `mbs_config.hpp`.
- `test/cblas`: the tests of `src/cblas.cpp`, each declared in `test/CMakeLists.txt`.
- `test/integration`: the projects that the integration workflow builds. Each gets **MEATBALLS** in one of three ways:
  by CPM, by FetchContent, or as an installed package.

A source file added to `test/unit`, `test/doc`, or `test/config` becomes a test at the next build, which collects the
`.cpp` files of these directories again. A unit test source file begins with the license banner, as
`test/unit/version.cpp` does:

@include unit/version.cpp
