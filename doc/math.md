Mathematical Background {#math_background}
=======================

# Basic Linear Algebra Subprograms

The BLAS (Basic Linear Algebra Subprograms) are a standard set of routines for basic vector and
matrix operations, organized in three levels:

  + level 1: vector operations, such as \f$y \leftarrow \alpha x + y\f$
    (@ref bibliography-lawson "Lawson et al., 1979").
  + level 2: matrix-vector operations, such as \f$y \leftarrow \alpha A x + \beta y\f$
    (@ref bibliography-dongarra1988 "Dongarra et al., 1988").
  + level 3: matrix-matrix operations, such as \f$C \leftarrow \alpha A B + \beta C\f$
    (@ref bibliography-dongarra1990 "Dongarra et al., 1990").

LAPACK's solvers do as much of their computation as possible through calls to the BLAS
(@ref bibliography-lapack "Anderson et al., 1999"). They solve:

  + linear systems and least squares problems.
  + eigenvalue problems and singular value decompositions.

NumPy, R, and Julia in turn call LAPACK.

A program written against the BLAS runs as fast as the
implementation it is linked with, and each processor has tuned implementations (OpenBLAS or the
vendor's library) behind the same interface. The untuned Fortran reference implementation is part of
Reference-LAPACK, and CBLAS is its C interface
(@ref bibliography-blackford "Blackford et al., 2002").

Arithmetic intensity is the ratio of operations to elements read and written. It differs between
the levels:

  + levels 1 and 2 perform \f$O(n)\f$ and \f$O(n^2)\f$ operations on as many elements, and are
    limited by memory bandwidth.
  + level 3 performs \f$O(n^3)\f$ operations on \f$O(n^2)\f$ elements, and runs at the peak
    arithmetic rate when its elements stay in cache.

For this reason, LAPACK's blocked factorizations (LU, Cholesky, and QR) work on blocks of
columns, so that most of their arithmetic is done in level 3.

**MEATBALLS** implements the three levels as a header-only C++20 library:

  + its kernels are vectorized with [EVE](https://jfalcou.github.io/eve), which provides portable
    SIMD wrappers.
  + the work of a large call is divided among OpenMP threads.
  + its `cblas_` functions and its Fortran symbols, which LAPACK links against, come from a source
    file that a project compiles.

# Notation

  + \f$A\f$ is a matrix with \f$m\f$ rows and \f$n\f$ columns, and \f$T\f$ a triangular matrix.
  + \f$x\f$ and \f$y\f$ are vectors whose sizes match the operation.
  + \f$\alpha\f$ and \f$\beta\f$ are scalars.
  + \f$\mathrm{op}(A)\f$ is \f$A\f$ or \f$A^T\f$.
  + \f$w\f$ is the number of elements of a SIMD register:
    - 4 `double` or 8 `float` with AVX2.
    - 8 `double` or 16 `float` with AVX-512.
    - 2 `double` or 4 `float` with NEON.

Each routine exists for `float` and `double`, with the CBLAS prefixes `s` and `d`.

# Level 1

The level 1 routines operate on vectors of \f$n\f$ elements:

| Routine                      | Operation                                                              |
| ---------------------------- | ---------------------------------------------------------------------- |
| @ref meatballs_axpy "axpy"   | \f$y \leftarrow \alpha x + y\f$                                        |
| @ref meatballs_scal "scal"   | \f$x \leftarrow \alpha x\f$                                            |
| @ref meatballs_dot "dot"     | \f$x^T y\f$                                                            |
| @ref meatballs_dsdot "dsdot" | \f$x^T y\f$ in `double`, from vectors of `float`                       |
| @ref meatballs_nrm2 "nrm2"   | \f$\|x\|_2 = \sqrt{\sum_i x_i^2}\f$                                    |
| @ref meatballs_asum "asum"   | \f$\sum_i \vert x_i \vert\f$                                           |
| @ref meatballs_iamax "iamax" | the index \f$i\f$ of the first largest \f$\vert x_i \vert\f$           |
| @ref meatballs_rot "rot"     | a plane rotation applied to the pairs \f$(x_i, y_i)\f$                 |
| @ref meatballs_rotm "rotm"   | a modified Givens transformation applied to the pairs \f$(x_i, y_i)\f$ |

@ref meatballs_copy "copy" and @ref meatballs_swap "swap" move the elements.

@ref meatballs_rotg "rotg" computes the rotation that zeroes the second component of a pair: it
gives \f$c\f$ and \f$s\f$ such that \f$c^2 + s^2 = 1\f$ and

\f[ \begin{pmatrix} c & s \\ -s & c \end{pmatrix} \begin{pmatrix} a \\ b \end{pmatrix}
    = \begin{pmatrix} r \\ 0 \end{pmatrix}. \f]

@ref meatballs_rotmg "rotmg" computes the modified Givens matrix \f$H\f$ that does the same for a
pair scaled by a diagonal matrix. \f$H\f$ is not orthogonal.

`nrm2` avoids overflow and underflow in the sum of squares:

  + in `double`, by three sums of squares, one per range of magnitudes. The elements of the smallest and of
    the largest range are scaled by a power of two (@ref bibliography-anderson "Anderson, 2017").
  + in `float`, by a sum in `double`.

The result overflows only when the norm itself exceeds the largest value of the type.

On a contiguous vector, a level 1 routine of **MEATBALLS**:

  + processes \f$w\f$ elements at a time, with fused multiply-adds.
  + stores the partial sums of a reduction in several registers (4 for `dot`) and adds them after
    the loop.
  + splits a vector of \f$2^{15}\f$ elements or more into 64 blocks shared among the threads. The
    partial results of the blocks are added in block order, so the result is the same with or
    without OpenMP and for any number of threads.

On a vector whose stride is not 1, a level 1 routine processes one element at a time on one thread.

# Level 2

The level 2 routines operate on a matrix and vectors:

| Routine                    | Operation                                                          |
| -------------------------- | ------------------------------------------------------------------ |
| @ref meatballs_gemv "gemv" | \f$y \leftarrow \alpha\,\mathrm{op}(A)\,x + \beta y\f$             |
| @ref meatballs_ger "ger"   | \f$A \leftarrow \alpha x y^T + A\f$                                |
| @ref meatballs_symv "symv" | \f$y \leftarrow \alpha A x + \beta y\f$, \f$A\f$ symmetric         |
| @ref meatballs_syr "syr"   | \f$A \leftarrow \alpha x x^T + A\f$, \f$A\f$ symmetric             |
| @ref meatballs_syr2 "syr2" | \f$A \leftarrow \alpha (x y^T + y x^T) + A\f$, \f$A\f$ symmetric   |
| @ref meatballs_trmv "trmv" | \f$x \leftarrow \mathrm{op}(T)\,x\f$                               |
| @ref meatballs_trsv "trsv" | the solution of \f$\mathrm{op}(T)\,z = x\f$, written to \f$x\f$    |

A band matrix has its nonzero elements on \f$k_l\f$ diagonals below the main one and \f$k_u\f$ above
it. A symmetric or triangular band matrix stores \f$k\f$ such diagonals on one side of the main one.
The band versions of `gemv`, `symv`, `trmv`, and `trsv` are @ref meatballs_gbmv "gbmv",
@ref meatballs_sbmv "sbmv", @ref meatballs_tbmv "tbmv", and @ref meatballs_tbsv "tbsv".

In packed storage, the elements of one triangle are stored one after the other, column by column in
column-major order and row by row in row-major order. The packed versions of `symv`, `syr`, `syr2`,
`trmv`, and `trsv` are @ref meatballs_spmv "spmv", @ref meatballs_spr "spr",
@ref meatballs_spr2 "spr2", @ref meatballs_tpmv "tpmv", and @ref meatballs_tpsv "tpsv".

`gemv` performs \f$2mn\f$ operations, two per element of \f$A\f$, so its speed is bounded by the
memory bandwidth. **MEATBALLS** therefore reads the matrix once, in storage order:

  + on a matrix stored by columns, `gemv` adds 8 columns to \f$y\f$ per pass, \f$w\f$ rows at a
    time, so \f$y\f$ is loaded and stored once per 8 columns. Each thread computes one range of
    rows.
  + on a matrix stored by rows, `gemv` computes the dot products of 4 rows with \f$x\f$ in one pass,
    each accumulated in its own register. These groups of rows are divided among the threads.

`symv` and `trsv` process 4 columns at a time.

From order 363 on, where \f$n^2\f$ reaches \f$2^{17}\f$, `symv` and `spmv` split the columns into
one range of equal work per thread. Each thread adds its products to a vector of its own. The
rounding of their sum, and so the last bits of the result, depends on the number of threads.

# Level 3 {#math-level3}

The level 3 routines operate on matrices:

| Routine                      | Operation                                                                                   |
| ---------------------------- | ------------------------------------------------------------------------------------------- |
| @ref meatballs_gemm "gemm"   | \f$C \leftarrow \alpha\,\mathrm{op}(A)\,\mathrm{op}(B) + \beta C\f$                         |
| @ref meatballs_symm "symm"   | \f$C \leftarrow \alpha A B + \beta C\f$ or \f$\alpha B A + \beta C\f$, \f$A\f$ symmetric    |
| @ref meatballs_syrk "syrk"   | \f$C \leftarrow \alpha\,\mathrm{op}(A)\,\mathrm{op}(A)^T + \beta C\f$, \f$C\f$ symmetric    |
| @ref meatballs_syr2k "syr2k" | \f$C \leftarrow \alpha (\mathrm{op}(A)\,\mathrm{op}(B)^T + \mathrm{op}(B)\,\mathrm{op}(A)^T) + \beta C\f$, \f$C\f$ symmetric |
| @ref meatballs_trmm "trmm"   | \f$B \leftarrow \alpha\,\mathrm{op}(T)\,B\f$ or \f$\alpha B\,\mathrm{op}(T)\f$              |
| @ref meatballs_trsm "trsm"   | the solution of \f$\mathrm{op}(T)\,X = \alpha B\f$ or \f$X\,\mathrm{op}(T) = \alpha B\f$, written to \f$B\f$ |

In a product of square matrices of order \f$n\f$, each element takes part in \f$O(n)\f$
operations, which run at the peak arithmetic rate only if the element stays in the caches and
registers between uses. @ref bibliography-goto "Goto and van de Geijn (2008)" described the
blocking that achieves this, and @ref bibliography-vanzee "Van Zee and van de Geijn (2015)" added its outer level:

  + a panel of \f$B\f$ with \f$k_c\f$ rows and \f$n_c\f$ columns, copied once into a contiguous
    buffer that stays in the last-level cache.
  + a block of \f$A\f$ with \f$m_c\f$ rows and \f$k_c\f$ columns, copied in the same way into a
    buffer that stays in the second-level cache.
  + a sliver of the panel with \f$k_c\f$ rows and \f$n_r\f$ columns, which the kernel reads to
    update one tile.
  + a tile of \f$C\f$ with \f$m_r\f$ rows and \f$n_r\f$ columns, which stays in registers while
    the kernel adds to it \f$k_c\f$ products of \f$m_r\f$ elements of a block column by \f$n_r\f$
    elements of a sliver row.

Most of the arithmetic of the six level 3 routines is in this product. The kernel stores the tile
in SIMD registers, two per column, and adds each product with a fused multiply-add. With \f$r\f$
SIMD registers (16 with AVX2, 32 with AVX-512 and NEON), **MEATBALLS** uses:

  + \f$m_r = 2w\f$ and \f$n_r = (r - 4) / 2\f$, which gives a `double` tile of 8 by 6 with AVX2,
    16 by 14 with AVX-512, and 4 by 14 with NEON.
  + \f$k_c = 256\f$ with 16 registers and \f$k_c = 512\f$ with 32.
  + \f$m_c = 12\,m_r\f$, and \f$n_c\f$ the largest multiple of \f$n_r\f$ up to 4096.

`syr2k` computes one product of depth \f$2k\f$, \f$\begin{bmatrix} A & B \end{bmatrix}\f$ by
\f$\begin{bmatrix} B & A \end{bmatrix}^T\f$. `trmm` and `trsm` split the triangle in half
recursively, and compute the off-diagonal block with `gemm`.

A product of at most \f$64^3\f$ multiply-adds runs on one thread. Up to that size, `gemm` and
`syrk` read \f$A\f$ in place when its columns are contiguous.

# Rounding

The routines add the terms of a sum in a different order from the reference BLAS:

  + across the \f$w\f$ elements of a register, and across the partial sums kept in several
    registers and added after the loop.
  + in blocks of \f$k_c\f$ terms in level 3.

They also use fused multiply-adds, which round once where the reference rounds twice. The last
bits of a result may then differ from the reference. The rounding error bounds hold for any
order and with fused multiply-adds (@ref bibliography-higham "Higham, 2002"). Let \f$u\f$ be the unit
roundoff of the type, \f$\gamma_n = nu / (1 - nu)\f$ for \f$nu < 1\f$, and assume that no
underflow or overflow occurs. For vectors of \f$n\f$ elements and a product of depth \f$k\f$,

\f[ \vert \mathrm{fl}(x^T y) - x^T y \vert \leq \gamma_n\, \vert x \vert^T \vert y \vert,
    \qquad \vert \mathrm{fl}(AB) - AB \vert \leq \gamma_k\, \vert A \vert\, \vert B \vert, \f]

where the second bound holds elementwise. The `gemm` update \f$C' = \alpha AB + \beta C\f$
adds at most two roundings to each term, so that

\f[ \vert \mathrm{fl}(C') - C' \vert \leq \gamma_{k+2}\, (\vert \alpha \vert\, \vert A \vert\,
    \vert B \vert + \vert \beta \vert\, \vert C \vert). \f]

The solution \f$\hat{x}\f$ of a triangular system \f$Tx = b\f$ of order \f$n\f$, computed by
substitution, satisfies \f$(T + \Delta T)\,\hat{x} = b\f$ for some \f$\Delta T\f$ with
\f$\vert \Delta T \vert \leq \gamma_n\, \vert T \vert\f$.

# Interfaces

The C++ routines take views, which describe a vector or a matrix by its first
element, its extents, and a stride per dimension.

  + `mbs::transpose` swaps the extents and the strides of a view, so \f$A^T\f$ needs no copy.
  + `mbs::lower` and `mbs::upper` select the triangle that a symmetric or triangular routine
    reads.
  + the `cblas_` functions of `src/cblas.cpp` take the CBLAS argument lists, build the views these
    lists describe, and call the C++ routines.
