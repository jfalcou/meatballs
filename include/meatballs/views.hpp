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
    unit      //!< The diagonal is made of ones, and is never read
  };

  //====================================================================================================================
  //! @brief View of `size` elements of type `T`, `stride` elements apart
  //!
  //! The element of index `i` is at `data() + i * stride()`, and a negative stride runs backward
  //! from `data()`. The view does not own its elements.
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

    //! Address of the element of index 0
    constexpr T*             data() const noexcept { return data_; }
    //! Number of elements
    constexpr std::ptrdiff_t size() const noexcept { return size_; }
    //! Distance between two consecutive elements, in elements
    constexpr std::ptrdiff_t stride() const noexcept { return stride_; }
    //! Element of index `i`
    constexpr T& operator[](std::ptrdiff_t i) const noexcept { return data_[ i * stride_ ]; }

  private:
    T*             data_;
    std::ptrdiff_t size_;
    std::ptrdiff_t stride_;
  };

  //====================================================================================================================
  //! @brief View of a `rows` by `cols` matrix of elements of type `T`, with a stride per dimension
  //!
  //! The element `(i, j)` is at `data() + i * stride(0) + j * stride(1)`. A column-major matrix
  //! with a leading dimension `ld` has the strides `(1, ld)`, and a row-major one `(ld, 1)`.
  //====================================================================================================================
  template<real T> class matrix_view
  {
  public:
    using value_type = T;

    //! A view of a matrix stored in the `order` of a layout, with the leading dimension `ld`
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

    //! A view of a matrix stored in the `order` of a layout, without padding between its columns or
    //! rows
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
    //! Distance between two consecutive elements along the dimension `d`, 0 for a column and 1 for
    //! a row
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
  //! @brief View of a band matrix stored in the band format of the BLAS
  //!
  //! The matrix has `kl` diagonals below the main one and `ku` above it. The element `(i, j)` of
  //! the band is at `origin() + i * step(0) + j * step(1)`, where `origin()` is the address of
  //! `(0, 0)`. mbs::band builds the view from the storage of the BLAS.
  //====================================================================================================================
  template<real T> class band_view
  {
  public:
    using value_type = T;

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

    constexpr T*             origin() const noexcept { return origin_; }
    constexpr std::ptrdiff_t rows() const noexcept { return rows_; }
    constexpr std::ptrdiff_t cols() const noexcept { return cols_; }
    constexpr std::ptrdiff_t lower_bandwidth() const noexcept { return kl_; }
    constexpr std::ptrdiff_t upper_bandwidth() const noexcept { return ku_; }
    constexpr std::ptrdiff_t step(int d) const noexcept { return d == 0 ? step0_ : step1_; }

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
  //! @brief View of a triangle of an `n` by `n` matrix stored in the packed format of the BLAS
  //!
  //! The triangle is the one of the mbs::lower or mbs::upper wrapper around the view. In
  //! column-major order the columns of the triangle follow each other, and in row-major order its
  //! rows.
  //====================================================================================================================
  template<real T> class packed_view
  {
  public:
    using value_type = T;

    constexpr packed_view(T* data, std::ptrdiff_t n, layout order = layout::col_major) noexcept
        : data_(data)
        , n_(n)
        , order_(order)
    {
    }

    constexpr T*             data() const noexcept { return data_; }
    constexpr std::ptrdiff_t size() const noexcept { return n_; }
    constexpr layout         order() const noexcept { return order_; }

  private:
    T*             data_;
    std::ptrdiff_t n_;
    layout         order_;
  };

  //====================================================================================================================
  //! @brief Triangle of a matrix, band, or packed view, read by a symmetric or triangular routine
  //!
  //! mbs::lower and mbs::upper build it, and mbs::unit_diagonal marks its diagonal as made of ones.
  //====================================================================================================================
  template<typename Storage, uplo Part, diagonal Diag = diagonal::non_unit> struct triangle
  {
    using storage_type             = Storage;
    using value_type               = typename Storage::value_type;
    static constexpr uplo     part = Part;
    static constexpr diagonal diag = Diag;
    Storage                   storage;
  };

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

  //! @brief The mbs::vector_view of an mbs::strided_vector
  template<strided_vector V> constexpr auto as_vector(V const& v) noexcept
  {
    return vector_view<element_t<V>>(mbs::data(v), mbs::size(v), mbs::stride(v));
  }

  //! @brief The mbs::matrix_view of an mbs::strided_matrix
  template<strided_matrix M> constexpr auto as_matrix(M const& m) noexcept
  {
    return matrix_view<element_t<M>>(
        mbs::data(m), mbs::size(m, 0), mbs::size(m, 1), mbs::stride(m, 0), mbs::stride(m, 1));
  }

  //! @brief The band view of a `rows` by `cols` matrix with `kl` lower and `ku` upper diagonals
  //!
  //! `storage` has at least `kl + ku + 1` rows and `cols` columns, and its element
  //! `(ku + i - j, j)` is the element `(i, j)` of the band, as in the band format of the BLAS.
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

  //! @brief The packed view of the triangle of an `n` by `n` matrix stored at `data`
  template<real T>
  constexpr auto packed(T* data, std::ptrdiff_t n, layout order = layout::col_major)
  {
    MEATBALLS_ASSUME(n >= 0);
    return packed_view<T>(data, n, order);
  }

  //! @brief The transpose of an mbs::strided_matrix, which swaps its extents and its strides
  template<strided_matrix M> constexpr auto transpose(M const& m) noexcept
  {
    return matrix_view<element_t<M>>(
        mbs::data(m), mbs::size(m, 1), mbs::size(m, 0), mbs::stride(m, 1), mbs::stride(m, 0));
  }

  //! @brief The transpose of a band view, which swaps its extents, its bandwidths, and its steps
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

  //! @brief The transpose of a packed view, which reads the same memory in the other order
  template<real T> constexpr auto transpose(packed_view<T> const& p) noexcept
  {
    auto const other = p.order() == layout::col_major ? layout::row_major : layout::col_major;
    return packed_view<T>(p.data(), p.size(), other);
  }

  //! @brief The transpose of a triangle, which is the other triangle of the transposed storage
  //!
  //! `mbs::transpose(mbs::lower(a))` and `mbs::upper(mbs::transpose(a))` designate the same matrix.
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

  //! @brief The lower triangle of a matrix, band, or packed view
  template<typename S> constexpr auto lower(S const& s) noexcept
  {
    using storage_t = decltype(detail::as_storage(s));
    return triangle<storage_t, uplo::lower> {detail::as_storage(s)};
  }

  //! @brief The upper triangle of a matrix, band, or packed view
  template<typename S> constexpr auto upper(S const& s) noexcept
  {
    using storage_t = decltype(detail::as_storage(s));
    return triangle<storage_t, uplo::upper> {detail::as_storage(s)};
  }

  //! @brief A triangle whose diagonal is made of ones, and is never read
  template<typename S, uplo P> constexpr auto unit_diagonal(triangle<S, P> const& t) noexcept
  {
    return triangle<S, P, diagonal::unit> {t.storage};
  }

  //! @}
}
