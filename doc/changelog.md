Changelog {#changelog}
=========

# Upcoming version

## Features

- Add the level 1, 2, and 3 BLAS routines. Each routine works on `float` or `double`, runs on OpenMP threads for large
  sizes, and takes its arguments as [views](@ref meatballs_views).
- Add views for strided vectors, and for general, band, and packed matrices, with mbs::lower and mbs::upper to select a
  triangle.
- Add the CBLAS functions and the Fortran BLAS symbols in `src/cblas.cpp`, which a project compiles with its own flags.
- Add @ref meatballs_assume "MEATBALLS_ASSUME" and @ref meatballs_assert "MEATBALLS_ASSERT". A project can replace the
  failed-check report in its `mbs_config.hpp`.
- Add mbs::version and mbs::codename ([#14](https://github.com/jfalcou/meatballs/pull/14)).

## Documentation

- Add a tutorial on views, triangles, and matrix products ([#14](https://github.com/jfalcou/meatballs/pull/14)).
