Tutorial {#tutorial}
========

The BLAS (Basic Linear Algebra Subprograms) are a standard set of routines in three levels: vector operations,
matrix-vector operations, and matrix-matrix operations. In **MEATBALLS**, each routine is a function of the namespace
`mbs`, named after its BLAS counterpart without the type prefix.

A routine reads and writes its arguments through views. A [view](@ref meatballs_views) refers to elements that the
program stores, in a `std::vector` for example, and copies none of them.

# Vectors {#tutorial-vectors}

A `std::span` is the view of a vector whose elements are contiguous, such as `std::span(x)` for a `std::vector` named
`x`. When they are not contiguous, an mbs::vector_view takes the address of the first element, the number of elements,
and a stride. The stride is the distance between two consecutive elements, counted in elements. In a buffer of
interleaved x and y coordinates, the x coordinates are a vector of stride 2.

mbs::dot returns the dot product of two vectors, and `mbs::axpy(alpha, x, y)` adds `alpha` times `x` to `y`:

@godbolt{doc/tutorial/vectors.cpp,snippet}

# Matrices {#tutorial-matrices}

An mbs::matrix_view takes the address of the first element, the numbers of rows and columns, and the layout. The
elements of a row are contiguous with `mbs::layout::row_major`, while those of a column are contiguous with
`mbs::layout::col_major`. A block of a larger matrix is also an mbs::matrix_view. The last constructor argument is then
the leading dimension: the distance between the first elements of two consecutive rows, or of two consecutive columns in
column-major order.

The call `mbs::gemv(alpha, A, x, beta, y)` computes \f$y \leftarrow \alpha A x + \beta y\f$, and does not read the
initial values of `y` when `beta` is zero. mbs::transpose swaps the dimensions of a view, so the same routine multiplies
by \f$A^T\f$:

@godbolt{doc/tutorial/matrices.cpp,snippet}

# Triangles {#tutorial-triangles}

A symmetric or triangular matrix is passed as one of its triangles. mbs::lower selects the elements on and below the
diagonal, and mbs::upper those on and above it, in both layouts. The routine reads no element outside this triangle, and
a call with the matrix itself does not compile. For a triangular matrix with ones on its diagonal, mbs::unit_diagonal
marks the triangle, and the routine does not read the diagonal either.

mbs::symv multiplies a symmetric matrix by a vector. mbs::trsv solves a triangular system, and replaces the right-hand
side by the solution. When a matrix has the Cholesky factorization \f$L L^T\f$, the solution of \f$L L^T x = b\f$ takes
two calls. The first takes `mbs::lower(L)`, and the second takes its transpose:

@godbolt{doc/tutorial/triangles.cpp,snippet}

@warning A zero on the diagonal can give infinite or NaN elements in the solution, since mbs::trsv does not test the
matrix for singularity.

# Matrix products {#tutorial-products}

The call `mbs::gemm(alpha, A, B, beta, C)` computes \f$C \leftarrow \alpha A B + \beta C\f$ for two general matrices,
and mbs::symm computes the same product when one of them is symmetric. mbs::trmm multiplies a general matrix by a
triangular one, and mbs::trsm solves a triangular system with several right-hand sides. Both write their result over the
general matrix. In mbs::symm, mbs::trmm, and mbs::trsm, the position of the triangle among the arguments gives its side
of the product. The triangle is on the left when it is passed before the general matrix, and on the right when it is
passed after it:

@godbolt{doc/tutorial/products.cpp,snippet}

# Precondition checks {#tutorial-checks}

Each routine requires arguments of compatible sizes. The macro @ref meatballs_assume "MEATBALLS_ASSUME" checks this
precondition. When a check fails, the program prints the condition and stops.

A project replaces this report by a static member function of mbs::config::overrides, which it defines in a file
`mbs_config.hpp` on the include path. When this function throws an exception, the program can catch it, as in a call to
mbs::axpy with two vectors of different sizes:

@snippet config/doc/mbs_config.hpp snippet

@snippet config/doc/assume.cpp snippet

@warning `NDEBUG`, which a CMake Release build defines, removes the checks. A call that breaks a precondition then has
undefined behavior.
