#pragma once

/**
 * @file    string_literal.hpp
 * @version 1.0.0
 *
 * @author David Maiorescu, Claude Sonnet
 * @date   07/04/2026
 * 
 * @brief  String implementation for template parameter usage
 * @detail You can't use C-strings for template parameters so
 *         this is just an implementation just for that case.
 *         Thanks to Claude for showing me this!
 */

#include <cstdint>
#include <xutility> // std::copy_n

template <size_t _Size>
struct string_literal {
  char buffer[_Size]{};

  constexpr string_literal(const char(&string)[_Size]) 
  {
    std::copy_n(string, _Size, buffer);
  }

  constexpr bool operator==(const string_literal&) const = default;

  operator const char* () const { return buffer; }
};