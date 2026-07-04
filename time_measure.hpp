#pragma once

/**
 * @file    time_measure.hpp
 * @version 1.0.0
 *
 * @author  David Maiorescu
 * @date    07/04/2026
 *
 * @brief   Measure execution time of a function
 * @detail  Uses std::steady_clock for time measurement
 */

#include <chrono>
#include <iostream>
#include <type_traits>

#include "string_literal.hpp"

namespace Time_Measure
{
  template<string_literal _Function_Name, class _Function, class ..._Parameters>
  std::invoke_result_t<_Function> capture(_Function&& _in_function_ptr, _Parameters ..._in_parameters)
  {
    static_assert(std::is_same_v<std::invoke_result_t<_Function>, void> == false, "Functions marked with void cannot be captured!");

    auto begin = std::chrono::steady_clock::now();
    std::invoke_result_t<_Function> result = _in_function_ptr(_in_parameters...);
    auto end = std::chrono::steady_clock::now();

    std::cout << _Function_Name << ": " << std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << " microseconds" << std::endl;
    return result;
  }

  template<string_literal _Function_Name, class _Function, class ..._Parameters>
  void execute(_Function&& _in_function_ptr, _Parameters ..._in_parameters)
  {
    auto begin = std::chrono::steady_clock::now();
    _in_function_ptr(_in_parameters...);
    auto end = std::chrono::steady_clock::now();

    std::cout << _Function_Name << ": " << std::chrono::duration_cast<std::chrono::microseconds>(end - begin).count() << " microseconds" << std::endl;
    return;
  }
}