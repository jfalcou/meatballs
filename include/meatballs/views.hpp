//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <meatballs/concepts.hpp>
#include <meatballs/configuration.hpp>

#include <cstddef>
#include <span>

namespace mbs
{
  //! @addtogroup meatballs_views
  //! @{

  //! @brief Order of the elements of a matrix in memory
  enum class layout
  {
    col_major, //!< The elements of a column are contiguous
    row_major  //!< The elements of a row are contiguous
  };

  //! @brief Triangle of a matrix that a symmetric or triangular routine reads
  enum class uplo
  {
    lower, //!< The diagonal and the elements below it
    upper  //!< The diagonal and the elements above it
  };

  //! @brief Diagonal of a triangular matrix
  enum class diagonal
  {
    non_unit, //!< The diagonal is read from memory
    unit      //!< The diagonal is taken as ones and is never read
  };

  //====================================================================================================================
  //! @brief View of `size` elements of type `T`, `stride` elements apart
  //!
  //! Element `i` is at `data() + i * stride()`, so with a negative stride the elements are at
  //! decreasing addresses from `data()`. A BLAS vector of `n` elements with a negative increment
  //! `incx` is passed by its lowest address `x`, and its element 0 is at `x - (n - 1) * incx`,
  //! which its view takes as `data()`.
  //!
  //! The view does not own its elements.
  //====================================================================================================================
  template<real T> class vector_view
  {
  public:
    using value_type = T;

    //! A view of `size` elements from `data`, `stride` elements apart
    constexpr vector_view(T* data, std::ptrdiff_t size, std::ptrdiff_t stride = 1)
        : data_(data)
        , size_(size)
        , stride_(stride)
    {
      MEATBALLS_ASSUME(size >= 0);
    }

    //! A read-only view of the elements of `v`
    template<real U>
      requires std::same_as<T, U const>
    constexpr vector_view(vector_view<U> v) noexcept
        : vector_view(v.data(), v.size(), v.stride())
    {
    }

    //! Address of the element at index 0
    constexpr T*             data() const noexcept { return data_; }
    //! Number of elements
    constexpr std::ptrdiff_t size() const noexcept { return size_; }
    //! Distance between two consecutive elements, in elements
    constexpr std::ptrdiff_t stride() const noexcept { return stride_; }
    //! Element at index `i`
    constexpr T& operator[](std::ptrdiff_t i) const noexcept { return data_[ i * stride_ ]; }

  private:
    T*             data_;
    std::ptrdiff_t size_;
    std::ptrdiff_t stride_;
  };

  //====================================================================================================================
  //! @brief View of a `rows` by `cols` matrix of elements of type `T`, with a stride per dimension
  //!
  //! Element `(i, j)` is at `data() + i * stride(0) + j * stride(1)`. A column-major matrix with a
  //! leading dimension `ld` has the strides `(1, ld)`, and a row-major one `(ld, 1)`.
  //====================================================================================================================
  template<real T> class matrix_view
  {
  public:
    using value_type = T;

    //! A view of a matrix stored in the layout `order`, with the leading dimension `ld`
    constexpr matrix_view(T*             data,
                          std::ptrdiff_t rows,
                          std::ptrdiff_t cols,
                          layout         order,
                          std::ptrdiff_t ld)
        : data_(data)
        , rows_(rows)
        , cols_(cols)
        , stride0_(order == layout::col_major ? 1 : ld)
        , stride1_(order == layout::col_major ? ld : 1)
    {
      MEATBALLS_ASSUME(rows >= 0 && cols >= 0);
      MEATBALLS_ASSUME(ld >= (order == layout::col_major ? rows : cols));
    }

    //! A view of a matrix stored in the layout `order`, without padding between its columns or rows
    constexpr matrix_view(T* data, std::ptrdiff_t rows, std::ptrdiff_t cols, layout order)
        : matrix_view(data, rows, cols, order, order == layout::col_major ? rows : cols)
    {
    }

    //! A view of a matrix whose element `(i, j)` is at `data + i * stride0 + j * stride1`
    constexpr matrix_view(T*             data,
                          std::ptrdiff_t rows,
                          std::ptrdiff_t cols,
                          std::ptrdiff_t stride0,
                          std::ptrdiff_t stride1)
        : data_(data)
        , rows_(rows)
        , cols_(cols)
        , stride0_(stride0)
        , stride1_(stride1)
    {
      MEATBALLS_ASSUME(rows >= 0 && cols >= 0);
    }

    //! Address of the element `(0, 0)`
    constexpr T*             data() const noexcept { return data_; }
    //! Number of rows
    constexpr std::ptrdiff_t rows() const noexcept { return rows_; }
    //! Number of columns
    constexpr std::ptrdiff_t cols() const noexcept { return cols_; }
    //! Distance between two consecutive elements along the dimension `d`, with `d` = 0 down a
    //! column and `d` = 1 along a row
    constexpr std::ptrdiff_t stride(int d) const noexcept { return d == 0 ? stride0_ : stride1_; }

    //! Element `(i, j)`
    constexpr T&             operator()(std::ptrdiff_t i, std::ptrdiff_t j) const noexcept
    {
      return data_[ i * stride0_ + j * stride1_ ];
    }

  private:
    T*             data_;
    std::ptrdiff_t rows_;
    std::ptrdiff_t cols_;
    std::ptrdiff_t stride0_;
    std::ptrdiff_t stride1_;
  };

  //====================================================================================================================
  //! @brief View of a band matrix addressed by an origin and two steps
  //!
  //! The matrix has `kl` diagonals below the main one and `ku` above it. Element `(i, j)` of the
  //! band is at `origin() + i * step(0) + j * step(1)`, where `origin()` is the address of
  //! `(0, 0)`. mbs::band builds the view from BLAS band storage, and mbs::transpose builds the
  //! transpose of a view on the same storage.
  //====================================================================================================================
  template<real T> class band_view
  {
  public:
    using value_type = T;

    //! A view of a band whose element `(i, j)` is at `origin + i * step0 + j * step1`
    constexpr band_view(T*             origin,
                        std::ptrdiff_t rows,
                        std::ptrdiff_t cols,
                        std::ptrdiff_t kl,
                        std::ptrdiff_t ku,
                        std::ptrdiff_t step0,
                        std::ptrdiff_t step1) noexcept
        : origin_(origin)
        , rows_(rows)
        , cols_(cols)
        , kl_(kl)
        , ku_(ku)
        , step0_(step0)
        , step1_(step1)
    {
    }

    //! Address of the band's element `(0, 0)`
    constexpr T*             origin() const noexcept { return origin_; }
    //! Number of rows
    constexpr std::ptrdiff_t rows() const noexcept { return rows_; }
    //! Number of columns
    constexpr std::ptrdiff_t cols() const noexcept { return cols_; }
    //! Number of diagonals below the main one, `kl`
    constexpr std::ptrdiff_t lower_bandwidth() const noexcept { return kl_; }
    //! Number of diagonals above the main one, `ku`
    constexpr std::ptrdiff_t upper_bandwidth() const noexcept { return ku_; }
    //! Distance in elements from `(i, j)` to `(i + 1, j)` with `d` = 0, and to `(i, j + 1)` with
    //! `d` = 1
    constexpr std::ptrdiff_t step(int d) const noexcept { return d == 0 ? step0_ : step1_; }

    //! Element `(i, j)` of the band, for `i - kl <= j <= i + ku`
    constexpr T&             operator()(std::ptrdiff_t i, std::ptrdiff_t j) const noexcept
    {
      return origin_[ i * step0_ + j * step1_ ];
    }

  private:
    T*             origin_;
    std::ptrdiff_t rows_;
    std::ptrdiff_t cols_;
    std::ptrdiff_t kl_;
    std::ptrdiff_t ku_;
    std::ptrdiff_t step0_;
    std::ptrdiff_t step1_;
  };

  //====================================================================================================================
  //! @brief View of a triangle of an `n` by `n` matrix stored in the BLAS packed format
  //!
  //! The mbs::lower or mbs::upper wrapper around the view selects the triangle. In column-major
  //! order the columns of the triangle follow each other, and in row-major order its rows.
  //====================================================================================================================
  template<real T> class packed_view
  {
  public:
    using value_type = T;

    //! A view of the packed triangle of an `n` by `n` matrix, stored in the layout `order`
    constexpr packed_view(T* data, std::ptrdiff_t n, layout order = layout::col_major) noexcept
        : data_(data)
        , n_(n)
        , order_(order)
    {
    }

    //! Address of the first element of the packed storage
    constexpr T*             data() const noexcept { return data_; }
    //! Order `n` of the matrix
    constexpr std::ptrdiff_t size() const noexcept { return n_; }
    //! Layout of the packed storage
    constexpr layout         order() const noexcept { return order_; }

  private:
    T*             data_;
    std::ptrdiff_t n_;
    layout         order_;
  };

  //====================================================================================================================
  //! @brief Triangle of a matrix, band, or packed view, read by a symmetric or triangular routine
  //!
  //! mbs::lower and mbs::upper build it, and mbs::unit_diagonal marks a diagonal of ones that is
  //! not read.
  //====================================================================================================================
  template<typename Storage, uplo Part, diagonal Diag = diagonal::non_unit> struct triangle
  {
    using storage_type             = Storage;
    using value_type               = typename Storage::value_type;
    static constexpr uplo     part = Part;
    static constexpr diagonal diag = Diag;
    Storage                   storage;
  };

  //! @}

  template<real T> struct view_traits<vector_view<T>>
  {
    using value_type                     = T;
    static constexpr int            rank = 1;
    static constexpr std::ptrdiff_t size(vector_view<T> const& v, int) { return v.size(); }
    static constexpr std::ptrdiff_t stride(vector_view<T> const& v, int) { return v.stride(); }
    static constexpr T*             data(vector_view<T> const& v) { return v.data(); }
  };

  template<real T, std::size_t E> struct view_traits<std::span<T, E>>
  {
    using value_type                     = T;
    static constexpr int            rank = 1;
    static constexpr std::ptrdiff_t size(std::span<T, E> const& v, int)
    {
      return static_cast<std::ptrdiff_t>(v.size());
    }
    static constexpr std::ptrdiff_t stride(std::span<T, E> const&, int) { return 1; }
    static constexpr T*             data(std::span<T, E> const& v) { return v.data(); }
  };

  template<real T> struct view_traits<matrix_view<T>>
  {
    using value_type                     = T;
    static constexpr int            rank = 2;
    static constexpr std::ptrdiff_t size(matrix_view<T> const& m, int d)
    {
      return d == 0 ? m.rows() : m.cols();
    }
    static constexpr std::ptrdiff_t stride(matrix_view<T> const& m, int d) { return m.stride(d); }
    static constexpr T*             data(matrix_view<T> const& m) { return m.data(); }
  };

  //================================================================================================
  //! @defgroup meatballs_as_vector mbs::as_vector
  //! @ingroup meatballs_views
  //! @brief Converts a strided vector to an mbs::vector_view.
  //================================================================================================
  //! @ingroup meatballs_as_vector
  //!
  //! The view refers to the elements of `v`, with the size and the stride that its
  //! mbs::view_traits gives. Its elements are `const` when the elements of `v` are.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signature}
  //! @code
  //! namespace mbs
  //! {
  //!   template<strided_vector V> constexpr auto as_vector(V const& v) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `v`: vector to view.
  //!
  //! @subgroupheader{Return value} An `mbs::vector_view<mbs::element_t<V>>` of the elements of `v`.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/as_vector.cpp}
  //================================================================================================
  template<strided_vector V> constexpr auto as_vector(V const& v) noexcept
  {
    return vector_view<element_t<V>>(mbs::data(v), mbs::size(v), mbs::stride(v));
  }

  //================================================================================================
  //! @defgroup meatballs_as_matrix mbs::as_matrix
  //! @ingroup meatballs_views
  //! @brief Converts a strided matrix to an mbs::matrix_view.
  //================================================================================================
  //! @ingroup meatballs_as_matrix
  //!
  //! The view refers to the elements of `m`, with the extents and the strides that its
  //! mbs::view_traits gives. Its elements are `const` when the elements of `m` are.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signature}
  //! @code
  //! namespace mbs
  //! {
  //!   template<strided_matrix M> constexpr auto as_matrix(M const& m) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `m`: matrix to view.
  //!
  //! @subgroupheader{Return value} An `mbs::matrix_view<mbs::element_t<M>>` of the elements of `m`.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/as_matrix.cpp}
  //================================================================================================
  template<strided_matrix M> constexpr auto as_matrix(M const& m) noexcept
  {
    return matrix_view<element_t<M>>(
        mbs::data(m), mbs::size(m, 0), mbs::size(m, 1), mbs::stride(m, 0), mbs::stride(m, 1));
  }

  //================================================================================================
  //! @defgroup meatballs_band mbs::band
  //! @ingroup meatballs_views
  //! @brief Builds the view of a band matrix from its BLAS band storage.
  //================================================================================================
  //! @ingroup meatballs_band
  //!
  //! The returned view describes a band matrix of `rows` rows and `cols` columns, which has `kl`
  //! subdiagonals and `ku` superdiagonals.
  //!
  //! Each column of `storage` contains the corresponding column of the band, and element
  //! \f$(i, j)\f$ is stored in row \f$k_u + i - j\f$, whether `storage` is row-major or
  //! column-major. The routines never read the elements of `storage` that lie outside the band.
  //!
  //! The CBLAS row-major band storage is the transpose of this format, since each row of the array
  //! contains a row of the band. An `m` by `n` band stored in it is passed as
  //! `mbs::transpose(mbs::band(s, n, m, ku, kl))`, where `s` is a view of the array as a
  //! column-major matrix with `kl + ku + 1` rows and `m` columns.
  //!
  //! The view is passed to mbs::gbmv, and a triangle of it to mbs::sbmv, mbs::tbmv, and mbs::tbsv.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signature}
  //! @code
  //! namespace mbs
  //! {
  //!   template<strided_matrix M>
  //!   constexpr auto band(M const& storage, std::ptrdiff_t rows, std::ptrdiff_t cols,
  //!                       std::ptrdiff_t kl, std::ptrdiff_t ku);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `storage`: band storage, with at least `kl + ku + 1` rows and `cols` columns.
  //! - `rows`, `cols`: extents of the band matrix.
  //! - `kl`: number of subdiagonals.
  //! - `ku`: number of superdiagonals.
  //!
  //! @subgroupheader{Return value} An `mbs::band_view<mbs::element_t<M>>` of the band matrix.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/band.cpp}
  //================================================================================================
  template<strided_matrix M>
  constexpr auto band(M const&       storage,
                      std::ptrdiff_t rows,
                      std::ptrdiff_t cols,
                      std::ptrdiff_t kl,
                      std::ptrdiff_t ku)
  {
    MEATBALLS_ASSUME(rows >= 0 && cols >= 0 && kl >= 0 && ku >= 0);
    MEATBALLS_ASSUME(mbs::size(storage, 0) >= kl + ku + 1 && mbs::size(storage, 1) >= cols);
    auto const s0 = mbs::stride(storage, 0);
    auto const s1 = mbs::stride(storage, 1);
    return band_view<element_t<M>>(mbs::data(storage) + ku * s0, rows, cols, kl, ku, s0, s1 - s0);
  }

  //================================================================================================
  //! @defgroup meatballs_packed mbs::packed
  //! @ingroup meatballs_views
  //! @brief Builds the view of a triangle stored in the BLAS packed format.
  //================================================================================================
  //! @ingroup meatballs_packed
  //!
  //! The view refers to a triangle of an `n` by `n` matrix. The \f$n(n+1)/2\f$ elements of the
  //! triangle are stored from `data` without a gap. A call to mbs::lower or mbs::upper on the view
  //! selects the triangle.
  //!
  //! A triangle of the view is passed to mbs::spmv, mbs::spr, mbs::spr2, mbs::tpmv, and mbs::tpsv.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signature}
  //! @code
  //! namespace mbs
  //! {
  //!   template<real T>
  //!   constexpr auto packed(T* data, std::ptrdiff_t n, layout order = layout::col_major);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `data`: address of the first element of the packed triangle.
  //! - `n`: order of the matrix.
  //! - `order`: mbs::layout::col_major when the columns of the triangle follow each other, and
  //!   mbs::layout::row_major when its rows do.
  //!
  //! @subgroupheader{Return value} An `mbs::packed_view<T>` of the triangle.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/packed.cpp}
  //================================================================================================
  template<real T>
  constexpr auto packed(T* data, std::ptrdiff_t n, layout order = layout::col_major)
  {
    MEATBALLS_ASSUME(n >= 0);
    return packed_view<T>(data, n, order);
  }

  //================================================================================================
  //! @defgroup meatballs_transpose mbs::transpose
  //! @ingroup meatballs_views
  //! @brief Transposes a view without copying its elements.
  //================================================================================================
  //! @ingroup meatballs_transpose
  //!
  //! The result refers to the memory of its argument and describes the transposed matrix. No
  //! element is copied.
  //!
  //! - For an mbs::strided_matrix, the result is an mbs::matrix_view whose extents and strides are
  //!   swapped.
  //! - For an mbs::band_view, the extents, the bandwidths, and the two values of
  //!   mbs::band_view::step are swapped in the result.
  //! - For an mbs::packed_view, the result reads the packed storage in the opposite layout.
  //! - For an mbs::triangle, the result is the opposite triangle of the transposed storage, with
  //!   the same diagonal, so that
  //!   `mbs::transpose(mbs::lower(a))` and `mbs::upper(mbs::transpose(a))` designate the same
  //!   matrix.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signatures}
  //! @code
  //! namespace mbs
  //! {
  //!   template<strided_matrix M> constexpr auto transpose(M const& m) noexcept;
  //!   template<real T> constexpr auto transpose(band_view<T> const& b) noexcept;
  //!   template<real T> constexpr auto transpose(packed_view<T> const& p) noexcept;
  //!   template<typename S, uplo P, diagonal D>
  //!   constexpr auto transpose(triangle<S, P, D> const& t) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `m`, `b`, `p`, `t`: view to transpose.
  //!
  //! @subgroupheader{Return value} The transposed view: an mbs::matrix_view for an
  //! mbs::strided_matrix, and a view of the argument's type otherwise.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/transpose.cpp}
  //================================================================================================
  template<strided_matrix M> constexpr auto transpose(M const& m) noexcept
  {
    return matrix_view<element_t<M>>(
        mbs::data(m), mbs::size(m, 1), mbs::size(m, 0), mbs::stride(m, 1), mbs::stride(m, 0));
  }

  template<real T> constexpr auto transpose(band_view<T> const& b) noexcept
  {
    return band_view<T>(b.origin(),
                        b.cols(),
                        b.rows(),
                        b.upper_bandwidth(),
                        b.lower_bandwidth(),
                        b.step(1),
                        b.step(0));
  }

  template<real T> constexpr auto transpose(packed_view<T> const& p) noexcept
  {
    auto const other = p.order() == layout::col_major ? layout::row_major : layout::col_major;
    return packed_view<T>(p.data(), p.size(), other);
  }

  template<typename S, uplo P, diagonal D>
  constexpr auto transpose(triangle<S, P, D> const& t) noexcept
  {
    constexpr auto other = P == uplo::lower ? uplo::upper : uplo::lower;
    using storage_t      = decltype(mbs::transpose(t.storage));
    return triangle<storage_t, other, D> {mbs::transpose(t.storage)};
  }

  namespace detail
  {
    template<typename S> constexpr auto as_storage(S const& s) noexcept
    {
      if constexpr(strided_matrix<S>) return as_matrix(s);
      else return s;
    }
  }

  //================================================================================================
  //! @defgroup meatballs_lower mbs::lower
  //! @ingroup meatballs_views
  //! @brief Selects the lower triangle of a matrix, band, or packed view.
  //================================================================================================
  //! @ingroup meatballs_lower
  //!
  //! The lower triangle is the diagonal and the elements below it. A symmetric or triangular
  //! routine reads only these elements.
  //!
  //! An mbs::strided_matrix is first converted to an mbs::matrix_view.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signature}
  //! @code
  //! namespace mbs
  //! {
  //!   template<typename S> constexpr auto lower(S const& s) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `s`: matrix, mbs::band_view, or mbs::packed_view.
  //!
  //! @subgroupheader{Return value} An mbs::triangle of `s` with the part mbs::uplo::lower.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/lower.cpp}
  //================================================================================================
  template<typename S> constexpr auto lower(S const& s) noexcept
  {
    using storage_t = decltype(detail::as_storage(s));
    return triangle<storage_t, uplo::lower> {detail::as_storage(s)};
  }

  //================================================================================================
  //! @defgroup meatballs_upper mbs::upper
  //! @ingroup meatballs_views
  //! @brief Selects the upper triangle of a matrix, band, or packed view.
  //================================================================================================
  //! @ingroup meatballs_upper
  //!
  //! The upper triangle is the diagonal and the elements above it. A symmetric or triangular
  //! routine reads only these elements.
  //!
  //! An mbs::strided_matrix is first converted to an mbs::matrix_view.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signature}
  //! @code
  //! namespace mbs
  //! {
  //!   template<typename S> constexpr auto upper(S const& s) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `s`: matrix, mbs::band_view, or mbs::packed_view.
  //!
  //! @subgroupheader{Return value} An mbs::triangle of `s` with the part mbs::uplo::upper.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/upper.cpp}
  //================================================================================================
  template<typename S> constexpr auto upper(S const& s) noexcept
  {
    using storage_t = decltype(detail::as_storage(s));
    return triangle<storage_t, uplo::upper> {detail::as_storage(s)};
  }

  //================================================================================================
  //! @defgroup meatballs_unit_diagonal mbs::unit_diagonal
  //! @ingroup meatballs_views
  //! @brief Marks the diagonal of a triangle as a diagonal of ones.
  //================================================================================================
  //! @ingroup meatballs_unit_diagonal
  //!
  //! A triangular routine takes the diagonal of the returned triangle as ones and never reads it. A
  //! symmetric routine does not accept this triangle.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Call Signature}
  //! @code
  //! namespace mbs
  //! {
  //!   template<typename S, uplo P>
  //!   constexpr auto unit_diagonal(triangle<S, P> const& t) noexcept;
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `t`: triangle whose diagonal is read.
  //!
  //! @subgroupheader{Return value} The triangle `t` with the diagonal mbs::diagonal::unit.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/unit_diagonal.cpp}
  //================================================================================================
  template<typename S, uplo P> constexpr auto unit_diagonal(triangle<S, P> const& t) noexcept
  {
    return triangle<S, P, diagonal::unit> {t.storage};
  }
}
