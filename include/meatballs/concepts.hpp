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
  //! - `value_type`, the element type, `const` for a read-only view.
  //! - `rank`, 1 for a vector and 2 for a matrix.
  //! - `size(v, d)`, the number of elements along the dimension `d`.
  //! - `stride(v, d)`, the distance in elements between two neighbors along the dimension `d`.
  //! - `data(v)`, the address of the element of index 0.
  //!
  //! The primary template is not defined, so a type without a specialization models neither
  //! mbs::strided_vector nor mbs::strided_matrix.
  //====================================================================================================================
  template<typename V> struct view_traits;

  //! Element type of a view, read from its mbs::view_traits
  template<typename V> using element_t = typename view_traits<std::remove_cvref_t<V>>::value_type;

  //! Element type of a view, without its `const`
  template<typename V> using value_t   = std::remove_const_t<element_t<V>>;

  //! Number of elements of a view along the dimension `d`
  template<typename V> constexpr std::ptrdiff_t size(V const& v, int d = 0)
  {
    return view_traits<V>::size(v, d);
  }

  //! Distance in elements between two neighbors of a view along the dimension `d`
  template<typename V> constexpr std::ptrdiff_t stride(V const& v, int d = 0)
  {
    return view_traits<V>::stride(v, d);
  }

  //! Address of the element of index 0 of a view
  template<typename V> constexpr auto data(V const& v) { return view_traits<V>::data(v); }

  //! @brief An element type of the routines, `float` or `double`, possibly `const`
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
