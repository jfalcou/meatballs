//======================================================================================================================
/*
  MEATBALLS - Algebra simple as 1, 2, 3
  Copyright : MEATBALLS Project Contributors
  SPDX-License-Identifier: BSL-1.0
*/
//======================================================================================================================
#pragma once

#include <concepts>
#include <cstddef>
#include <type_traits>

namespace mbs
{
  //! @addtogroup meatballs_views
  //! @{

  //====================================================================================================================
  //! @brief Access to the extents, the strides, and the data of a view type
  //!
  //! A specialization of `view_traits` for a type `V` defines:
  //!
  //! - `value_type`: the element type, `const` for a read-only view.
  //! - `rank`: 1 for a vector and 2 for a matrix.
  //! - `size(v, d)`: the number of elements along the dimension `d`.
  //! - `stride(v, d)`: the distance between two consecutive elements along the dimension `d`,
  //!   counted in elements.
  //! - `data(v)`: the address of the element at index 0.
  //!
  //! The primary template is not defined, so a type without a specialization models neither
  //! mbs::strided_vector nor mbs::strided_matrix.
  //====================================================================================================================
  template<typename V> struct view_traits;

  //! @}

  //================================================================================================
  //! @defgroup meatballs_element_t mbs::element_t
  //! @ingroup meatballs_views
  //! @brief Element type of a view, given by its mbs::view_traits.
  //================================================================================================
  //! @ingroup meatballs_element_t
  //!
  //! The type is `const` for a read-only view. References and cv-qualifiers on `V` are removed
  //! before mbs::view_traits is read.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Declaration}
  //! @code
  //! namespace mbs
  //! {
  //!   template<typename V>
  //!   using element_t = typename view_traits<std::remove_cvref_t<V>>::value_type;
  //! }
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/element_t.cpp}
  //================================================================================================
  template<typename V> using element_t = typename view_traits<std::remove_cvref_t<V>>::value_type;

  //================================================================================================
  //! @defgroup meatballs_value_t mbs::value_t
  //! @ingroup meatballs_views
  //! @brief Element type of a view, without its `const`.
  //================================================================================================
  //! @ingroup meatballs_value_t
  //!
  //! The routines' scalar arguments `alpha` and `beta` have this type, and so do the results of
  //! mbs::dot, mbs::nrm2, and mbs::asum.
  //!
  //! @groupheader{Header file}
  //! @code
  //! #include <meatballs/meatballs.hpp>
  //! @endcode
  //!
  //! @groupheader{Declaration}
  //! @code
  //! namespace mbs
  //! {
  //!   template<typename V> using value_t = std::remove_const_t<element_t<V>>;
  //! }
  //! @endcode
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/value_t.cpp}
  //================================================================================================
  template<typename V> using value_t   = std::remove_const_t<element_t<V>>;

  //================================================================================================
  //! @defgroup meatballs_size mbs::size
  //! @ingroup meatballs_views
  //! @brief Returns the number of elements of a view along a dimension.
  //================================================================================================
  //! @ingroup meatballs_size
  //!
  //! Dimension 0 of a matrix indexes its rows, and dimension 1 its columns. A vector has only
  //! dimension 0.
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
  //!   template<typename V> constexpr std::ptrdiff_t size(V const& v, int d = 0);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `v`: view of a type for which mbs::view_traits is specialized.
  //! - `d`: dimension, 0 by default.
  //!
  //! @subgroupheader{Return value} The number of elements of `v` along the dimension `d`.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/size.cpp}
  //================================================================================================
  template<typename V> constexpr std::ptrdiff_t size(V const& v, int d = 0)
  {
    return view_traits<V>::size(v, d);
  }

  //================================================================================================
  //! @defgroup meatballs_stride mbs::stride
  //! @ingroup meatballs_views
  //! @brief Returns the distance between consecutive elements of a view along a dimension.
  //================================================================================================
  //! @ingroup meatballs_stride
  //!
  //! The distance is counted in elements, and may be negative or zero for a vector.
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
  //!   template<typename V> constexpr std::ptrdiff_t stride(V const& v, int d = 0);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `v`: view of a type for which mbs::view_traits is specialized.
  //! - `d`: dimension, 0 by default, as in mbs::size.
  //!
  //! @subgroupheader{Return value} The distance between two consecutive elements of `v` along the
  //! dimension `d`.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/stride.cpp}
  //================================================================================================
  template<typename V> constexpr std::ptrdiff_t stride(V const& v, int d = 0)
  {
    return view_traits<V>::stride(v, d);
  }

  //================================================================================================
  //! @defgroup meatballs_data mbs::data
  //! @ingroup meatballs_views
  //! @brief Returns the address of element 0 of a view.
  //================================================================================================
  //! @ingroup meatballs_data
  //!
  //! With a negative stride, the other elements of a vector are at lower addresses.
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
  //!   template<typename V> constexpr auto data(V const& v);
  //! }
  //! @endcode
  //!
  //! @subgroupheader{Parameters}
  //! - `v`: view of a type for which mbs::view_traits is specialized.
  //!
  //! @subgroupheader{Return value} A pointer to the element at index 0 of a vector, or at
  //! \f$(0, 0)\f$ of a matrix.
  //!
  //! @groupheader{Example}
  //! @godbolt{doc/views/data.cpp}
  //================================================================================================
  template<typename V> constexpr auto data(V const& v) { return view_traits<V>::data(v); }

  //! @addtogroup meatballs_views
  //! @{

  //! @brief An element type accepted by the routines: `float` or `double`, possibly `const`
  template<typename T>
  concept real =
      std::same_as<std::remove_const_t<T>, float> || std::same_as<std::remove_const_t<T>, double>;

  //! @brief A view of a vector of `float` or `double` with a stride
  template<typename V>
  concept strided_vector = requires(V const& v) {
    requires view_traits<std::remove_cvref_t<V>>::rank == 1;
    requires real<element_t<V>>;
    { mbs::size(v) } -> std::convertible_to<std::ptrdiff_t>;
    { mbs::stride(v) } -> std::convertible_to<std::ptrdiff_t>;
    { mbs::data(v) } -> std::same_as<element_t<V>*>;
  };

  //! @brief A view of a matrix of `float` or `double` with a stride per dimension
  template<typename M>
  concept strided_matrix = requires(M const& m) {
    requires view_traits<std::remove_cvref_t<M>>::rank == 2;
    requires real<element_t<M>>;
    { mbs::size(m, 0) } -> std::convertible_to<std::ptrdiff_t>;
    { mbs::stride(m, 1) } -> std::convertible_to<std::ptrdiff_t>;
    { mbs::data(m) } -> std::same_as<element_t<M>*>;
  };

  //! @brief An mbs::strided_vector whose elements can be written
  template<typename V>
  concept writable_vector = strided_vector<V> && !std::is_const_v<element_t<V>>;

  //! @brief An mbs::strided_matrix whose elements can be written
  template<typename M>
  concept writable_matrix = strided_matrix<M> && !std::is_const_v<element_t<M>>;

  //! @}
}
