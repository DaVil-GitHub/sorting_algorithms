/**
 * @file    search.hpp
 * @version 1.0.0
 * 
 * @author  David Maiorescu
 * @date    07/04/2026
 * 
 * @brief   Search algorithms for a given array
 */

#pragma once

#include <cstdint>

#include "bit_manip.hpp"

// DECLARATIONS

namespace Search
{
  // If you need to read this, you need to find better help
  template<class _Ty>
  inline size_t linear_search(const _Ty* c_vector, const size_t size, const _Ty& el);

  /**
   * @brief Returns index of the earliest case
   * 
   * @details O(log_2(n)) time complexity, 0(1) space complexity,
   * returns an unattainable index if no such element is found
   * 
   * @return Returns index of the first case
   * @return Returns fail code ~size_t(0u) if none is found
   */
  template<class _Ty>
  size_t binary_search(const _Ty* c_vector, const size_t size, const _Ty& el);
  
  /**
   * @brief Returns the index at which you can insert a given element
   * 
   * @details Uses iterative binary search to find a correct position
   * to insert a given element. Changed to be stable.
   * 
   * @param c_vector: pointer to continuous storage
   * @param size: size of continuous storage
   * @param el: element for which the position should be found
   * 
   * @return Returns index in the range [0..size]
   */
  template<class _Ty>
  size_t binary_pos(const _Ty* c_vector, const size_t size, const _Ty& el);
}

// IMPLEMENTATIONS

template<class _Ty>
inline size_t Search::linear_search(const _Ty* c_vector, const size_t size, const _Ty& el)
{
  constexpr size_t fail_code{ bit_manip::full_mask<size_t>() };

  for (size_t i{ 0uLL }; i < size; ++i)
    if (el == c_vector[i])
      return i;

  return fail_code;
}

template<class _Ty>
size_t Search::binary_search(const _Ty* c_vector, const size_t size, const _Ty& el)
{
  constexpr size_t fail_code{ bit_manip::full_mask<size_t>() };

  if (size < 1uLL)
    return fail_code;

  size_t start{ 0uLL }, end{ size - 1 };

  while (true)
  {
    size_t mid{ end - start };
    mid >>= 1;
    mid += start;

    if (el == c_vector[mid])
      return mid;
    if (start >= end)
      goto END;
    if (c_vector[mid] < el)
      start = mid;
    else end = mid;
  }

END:
  return fail_code;
}

template<class _Ty>
size_t Search::binary_pos(const _Ty* c_vector, const size_t size, const _Ty& el)
{
  size_t left{ 0uLL };
  size_t right{ size - 1 };
  size_t middle{};

  while (right > left && ~right > 0uLL)
  {
    middle = (left & right) + ((left ^ right) >> 1);

    if (el == c_vector[middle])
    {
      ++middle;
      while (middle < size)
        if (el != c_vector[middle]) break;

      return middle;
    }

    if (el < c_vector[middle]) right = middle - 1;
    else left = middle + 1;
  }

  return left + (el > c_vector[left]);
}