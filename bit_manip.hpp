#pragma once

#include <cstdint>
#include <climits>

namespace bit_manip
{
  template<size_t _bit_count>
  consteval size_t partial_mask()
  {
    static_assert(_bit_count <= CHAR_BIT * sizeof(size_t), "Too many bits");

    size_t result{ 0ULL };

    for (size_t i{ 0ULL }; i < _bit_count; i++)
      result |= (1ULL << i);

    return result;
  }

  template<class _Integral>
  consteval _Integral full_mask()
  {
    _Integral null{ 0 };
    return ~null;
  }
}