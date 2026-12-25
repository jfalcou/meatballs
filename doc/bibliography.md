Bibliography {#bibliography}
============

These references are also in a [BibTeX file](meatballs.bib).

# Definition of the BLAS {#bibliography-blas}

- @anchor bibliography-lawson C. L. Lawson, R. J. Hanson, D. R. Kincaid, F. T. Krogh, *Basic Linear Algebra Subprograms
  for Fortran Usage*, ACM Transactions on Mathematical Software **5** (3), 1979, pp. 308-323. Level 1: vector
  operations. [doi:10.1145/355841.355847](https://doi.org/10.1145/355841.355847)
- @anchor bibliography-dongarra1988 J. J. Dongarra, J. Du Croz, S. Hammarling, R. J. Hanson, *An Extended Set of FORTRAN
  Basic Linear Algebra Subprograms*, ACM Transactions on Mathematical Software **14** (1), 1988, pp. 1-17. Level 2:
  matrix-vector operations. [doi:10.1145/42288.42291](https://doi.org/10.1145/42288.42291)
- @anchor bibliography-dongarra1990 J. J. Dongarra, J. Du Croz, S. Hammarling, I. S. Duff, *A Set of Level 3 Basic
  Linear Algebra Subprograms*, ACM Transactions on Mathematical Software **16** (1), 1990, pp. 1-17. Level 3:
  matrix-matrix operations. [doi:10.1145/77626.79170](https://doi.org/10.1145/77626.79170)
- @anchor bibliography-blackford L. S. Blackford et al., *An Updated Set of Basic Linear Algebra Subprograms (BLAS)*,
  ACM Transactions on Mathematical Software **28** (2), 2002, pp. 135-151. A summary of the BLAS Technical Forum
  standard, which includes the C interface (CBLAS). [doi:10.1145/567806.567807](https://doi.org/10.1145/567806.567807)

# Use and implementation {#bibliography-implementation}

- @anchor bibliography-lapack E. Anderson et al., *LAPACK Users' Guide*, 3rd edition, SIAM, 1999. The LAPACK solvers,
  built on calls to the BLAS. [doi:10.1137/1.9780898719604](https://doi.org/10.1137/1.9780898719604)
- @anchor bibliography-anderson E. Anderson, *Algorithm 978: Safe Scaling in the Level 1 BLAS*, ACM Transactions on
  Mathematical Software **44** (1), 2017, article 12. The three sums of squares used by `nrm2` in Reference-LAPACK 3.10
  and later. [doi:10.1145/3061665](https://doi.org/10.1145/3061665)
- @anchor bibliography-goto K. Goto, R. A. van de Geijn, *Anatomy of High-Performance Matrix Multiplication*, ACM
  Transactions on Mathematical Software **34** (3), 2008, article 12. The partitioning of the level 3 product into
  blocks, slivers, and register tiles. [doi:10.1145/1356052.1356053](https://doi.org/10.1145/1356052.1356053)
- @anchor bibliography-vanzee F. G. Van Zee, R. A. van de Geijn, *BLIS: A Framework for Rapidly Instantiating BLAS
  Functionality*, ACM Transactions on Mathematical Software **41** (3), 2015, article 14. The outer level of the
  blocking: a panel of \f$B\f$ in the last-level cache. [doi:10.1145/2764454](https://doi.org/10.1145/2764454)
- @anchor bibliography-higham N. J. Higham, *Accuracy and Stability of Numerical Algorithms*, 2nd edition, SIAM, 2002.
  Chapter 3: rounding error bounds for inner and matrix products. Chapter 8: the backward error of triangular solves.
  [doi:10.1137/1.9780898718027](https://doi.org/10.1137/1.9780898718027)
