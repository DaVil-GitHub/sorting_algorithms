#pragma once

/**
 * @file    sort_unit_test.hpp
 * @version 1.0.0
 *
 * @author  David Maiorescu
 * @date    07/04/2026
 * 
 * @brief   Timing and testing functions for the sorting algorithms in sort.hpp
 * @detail  Less of a unit test and more of a "Does it behave oddly?" test. 
 *          Sort_Unit_Test::randomize needs to be called first before testing can resume.
 */

#include <vector>
#include <cstdlib>
#include <algorithm>

#include "sort.hpp"
#include "time_measure.hpp"
#include "index_range.hpp"

namespace Sort_Unit_Test
{
  static std::vector<int32_t> input{};

  /**
   * @brief Checks if an array of elements is sorted.
   * 
   * @return Returns the first index at which array[i] < array[i - 1]
   * @return Returns 0 if the array is sorted.
   */
  template<class _Ty>
  inline size_t sorted(_Ty* c_vector, const size_t size)
  {
    for (size_t i{ 1ULL }; i < size; ++i)
      if (c_vector[i] < c_vector[i - 1])
        return i;
    return 0uLL;
  }

  // "Randomizes" using rand() without calling srand(), meaning you get the same behaviour
  // every single time, which is nice for testing
  void randomize(size_t size)
  {
    input.resize(size);
    for (size_t i : index_range(input.size()))
      input[i] = rand();
  }

  template<string_literal _Function_Name, class _Ty, class _Return>
  int test_sort(_Return(*_Function)(_Ty*, size_t))
  {
    std::vector<int32_t> copy_vector = input;

    _Function(copy_vector.data(), copy_vector.size());
    copy_vector = input;

    Time_Measure::execute<_Function_Name>(_Function, copy_vector.data(), copy_vector.size());

    size_t index = sorted(copy_vector.data(), copy_vector.size());
    if (index) std::cout << "Unsorted at position " << index << std::endl;

    return 0x0;
  }

  // For comparison to std::sort
  void test_std()
  {
    std::vector<int32_t> copy_vector = input;

    std::sort(copy_vector.data(), copy_vector.data() + copy_vector.size());
    copy_vector = input;

    Time_Measure::execute<"std::sort">(std::sort<int32_t*>, copy_vector.data(), copy_vector.data() + copy_vector.size());
  }
}