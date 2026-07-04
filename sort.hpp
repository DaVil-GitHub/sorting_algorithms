#pragma once

/**
 * @file    sort.hpp
 * @version 1.0.0
 * 
 * @author  David Maiorescu
 * @date    07/04/2026
 * 
 * @brief   Implementation of common sorting algorithms
 * @detail  All sorting algorithms use less-operator to sort
 *          any given array of elements. All sorting algorithms
 *          have the signature (*name)(_Ty*, size_t).
 *          Those who allocate memory via new return true on successful
 *          allocation and false otherwise.
 *          All algorithms have been tested at least with one random sequence
 *          of elements using Sort_Unit_Test::test_sort.
 */

#include <climits> // CHAR_BIT
#include <cstdint> // auto_include in most of my implementations
#include <type_traits> // std::is_integral_v, std::is_pointer_v, std::is_trivially_copyable_v

#include <stack> // for quick_sort()
#include <vector> // for tim_sort()

#include "bit_manip.hpp" // partial_mask()
#include "search.hpp" // binary_pos()

// DECLARATIONS

namespace Sort
{
  template<class _Ty>
  inline void swap(_Ty& left, _Ty& right);

  template<class _Ty>
  inline void reverse(_Ty* c_vector, const size_t size);

  template<class _Ty>
  bool merge_sort(_Ty* c_vector, const size_t size);

  template<class _Ty>
  void heap_sort(_Ty* c_vector, const size_t size);

  template<class _Ty>
  void insertion_sort(_Ty* c_vector, const size_t size);

  template<class _Ty>
  void binary_insertion_sort(_Ty* c_vector, const size_t size);

  template<class _Ty>
  void bubble_sort(_Ty* c_vector, const size_t size);

  template<class _Ty>
  bool radix_sort(_Ty* c_vector, const size_t size);

  // Uses Hoare's partitioning
  template<class _Ty>
  void quick_sort(_Ty* c_vector, const size_t size);

  // For whatever reason very slow
  template<class _Ty>
  bool tim_sort(_Ty* c_vector, const size_t size);

  // As of now, std::sort is the better pick
  template<class _Ty>
  void intro_sort(_Ty* c_vector, const size_t size);

  // HELPERS

  namespace Helpers
  {
    template<class _Ty>
    inline const _Ty& min(const _Ty& left, const _Ty& right)
    {
      return (left < right) ? left : right;
    }

    template<class _Ty>
    inline void heapify_pos(_Ty* c_vector, const size_t size, const size_t pos)
    {
      if (pos >= size) return;

      size_t current_index{ pos };

      while (true)
      {
        if (current_index > bit_manip::partial_mask<CHAR_BIT * sizeof(size_t) - 1>())
          return;

        size_t child_index{ (current_index << 1) | 1 };

        if (child_index >= size)
          return;

        // Pick the larger child

        if (child_index + 1 == size) // child_index can't be greater size
          goto SKIP;

        if (c_vector[child_index] < c_vector[child_index + 1])
          ++child_index;

      SKIP:
        if (c_vector[current_index] < c_vector[child_index])
        {
          Sort::swap(c_vector[current_index], c_vector[child_index]);
          current_index = child_index;
          continue;
        }

        break;
      }

      return;
    }

    template<class _Ty>
    void merge_runs(_Ty* c_vector, const size_t begin, const size_t middle, const size_t end, _Ty* buffer_ptr)
    {
      _Ty* buffer{ buffer_ptr };

      if (nullptr == buffer)
      {
        buffer = new _Ty[end - begin + 1];
        if (nullptr == buffer)
          return;
      }

      size_t left{ begin }, right{ middle };
      size_t buffer_index{ 0uLL };

      size_t min_gallop{ 7uLL };
      size_t count_left{ 0uLL };
      size_t count_right{ 0uLL };

      while ((left < middle) && (right <= end))
      {
        if (count_left >= min_gallop) // Left side winning
        {
          size_t next = Search::binary_pos(c_vector + right, end - right + 1, c_vector[left]); // Check logic
          if (next < 4)
          {
            count_left ^= count_left;
            ++min_gallop;
            continue;
          }

          while(next)
          {
            buffer[buffer_index] = (_Ty&&)c_vector[right];
            ++buffer_index;
            ++right;
            --next;
          }
        }
        else if (count_right >= min_gallop) // Right side winning
        {
          size_t next = Search::binary_pos(c_vector + left, middle - left + 1, c_vector[right]); // Check logic
          if (next < 4)
          {
            count_right ^= count_right;
            ++min_gallop;
            continue;
          }

          while(next)
          {
            buffer[buffer_index] = (_Ty&&)c_vector[left];
            ++buffer_index;
            ++left;
            --next;
          }
        }
        else  // Iterative merge with winning streak update
        {
          if (c_vector[left] < c_vector[right])
          {
            buffer[buffer_index] = (_Ty&&)c_vector[left];
            ++left;
            ++count_right;
            count_left ^= count_left;
          }
          else
          {
            buffer[buffer_index] = (_Ty&&)c_vector[right];
            ++right;
            ++count_left;
            count_right ^= count_right;
          }
          ++buffer_index;
        }
      }

      while (left < middle)
      {
        buffer[buffer_index] = (_Ty&&)c_vector[left];
        ++buffer_index;
        ++left;
      }

      while (right <= end)
      {
        buffer[buffer_index] = (_Ty&&)c_vector[right];
        ++buffer_index;
        ++right;
      }

      std::copy(buffer, buffer + buffer_index, c_vector + begin);

      if (nullptr == buffer_ptr)
        delete[] buffer;
      return;
    }
  }
}

// IMPLEMENTATIONS

template<class _Ty>
inline void Sort::swap(_Ty& left, _Ty& right)
{
  if constexpr (std::is_integral_v<_Ty>)
  {
    // XOR instructions
    left ^= right;
    right ^= left;
    left ^= right;
  }
  else if (std::is_pointer_v<_Ty>)
  {
    // XOR instructions by casting pointer types to integer types
    (uintptr_t&)left ^= (uintptr_t&)right;
    (uintptr_t&)right ^= (uintptr_t&)left;
    (uintptr_t&)left ^= (uintptr_t&)right;
  }
  else
  {
    // Classical swap
    _Ty temp = static_cast<_Ty&&>(left);
    left = static_cast<_Ty&&>(right);
    right = static_cast<_Ty&&>(temp);
  }
  return;
}

template<class _Ty>
void Sort::reverse(_Ty* c_vector, const size_t size)
{
  // No size check needed
  for (size_t i{ 0uLL }; i < size >> 1; ++i)
    Sort::swap(c_vector[i], c_vector[size - 1 - i]);
}

template<class _Ty>
bool Sort::merge_sort(_Ty* c_vector, const size_t size)
{
  if (size < 2) return true;

  _Ty* input = c_vector;
  _Ty* output = new _Ty[size];

  if (!(output))
    return false;

  size_t subarray_size{ 0b1ULL };

  while (subarray_size < size)
  {
    uint64_t output_index{ 0ULL };

    for (uint64_t i{ 0ULL }; i < size; i += subarray_size * 2)
    {
      uint64_t lower_index{ i },
        lower_bound{ std::min<uint64_t>(i + subarray_size, size) },
        upper_index{ i + subarray_size },
        upper_bound{ std::min<uint64_t>(upper_index + subarray_size, size) };

      // Actual algorithm
      while ((upper_index < upper_bound) && (lower_index < lower_bound))
      {
        if (input[lower_index] < input[upper_index])
        {
          output[output_index] = (_Ty&&)input[lower_index];
          ++lower_index;
        }
        else
        {
          output[output_index] = (_Ty&&)input[upper_index];
          ++upper_index;
        }
        ++output_index;
      }

      // Remaining elements
      while (lower_index < lower_bound)
      {
        output[output_index] = (_Ty&&)input[lower_index];
        ++lower_index;
        ++output_index;
      }
      while (upper_index < upper_bound)
      {
        output[output_index] = (_Ty&&)input[upper_index];
        ++upper_index;
        ++output_index;
      }
    }

    Sort::swap(input, output);
    subarray_size <<= 1;

    if (!subarray_size)
      subarray_size = ~subarray_size;
  }

  // Sorted vector is always at addr of input

  if (input != c_vector)
  {
    std::copy(input, input + size, output);
    delete[] input;
  }
  else
  {
    delete[] output;
  }

  return true;
}

template<class _Ty>
void Sort::heap_sort(_Ty* c_vector, const size_t size)
{
  if (size < 2ULL) return;

  for (size_t i{ size >> 1 }; i != bit_manip::full_mask<size_t>(); --i)
    Helpers::heapify_pos(c_vector, size, i);

  for (size_t i{ size - 1 }; i > 0; --i)
  {
    Sort::swap(c_vector[0], c_vector[i]);
    Helpers::heapify_pos(c_vector, i, 0);
  }

  return;
}

template<class _Ty>
void Sort::insertion_sort(_Ty* c_vector, const size_t size)
{
  if (size < 2) return;

  // A single element is sorted by definition
  for (size_t index{ 1ULL }; index < size; ++index)
  {
    size_t sub_index{ 0ULL };
    
    while (c_vector[sub_index] < c_vector[index]) // Does not exceep index, since a < a == false
      ++sub_index;

    size_t diff = index - sub_index;

    switch (diff)
    {
    case 0ULL:
      break;

    case 1ULL:
      Sort::swap(c_vector[sub_index], c_vector[index]);
      break;

    default:
      _Ty temp = (_Ty&&)c_vector[index];
      if constexpr (std::is_trivially_copyable_v<_Ty>)
      {
        _Ty temp = (_Ty&&)c_vector[index];
        memmove((void*)(c_vector + sub_index + 1), (void*)(c_vector + sub_index), diff * sizeof(_Ty));
        c_vector[sub_index] = (_Ty&&)temp;
      }
      else
      {
        for (size_t j{ index }; j > sub_index; --j)
          c_vector[j] = (_Ty&&)c_vector[j - 1];
        c_vector[sub_index] = (_Ty&&)temp;
      }
      break;
    }
  }

  return;
}

template<class _Ty>
void Sort::binary_insertion_sort(_Ty* c_vector, const size_t size)
{
  for (size_t i{ 1uLL }; i < size; ++i)
  {
    if (c_vector[i - 1] <= c_vector[i])
      continue;

    size_t pos = Search::binary_pos(c_vector, i, c_vector[i]);
    size_t diff = i - pos;

    switch (diff)
    {
    case 0ULL:
      break;

    case 1ULL:
      Sort::swap(c_vector[pos], c_vector[i]);
      break;

    default:
      _Ty temp = (_Ty&&)c_vector[i];
      if constexpr (std::is_trivially_copyable_v<_Ty>)
      {
        memmove((void*)(c_vector + pos + 1), (void*)(c_vector + pos), diff * sizeof(_Ty));
        c_vector[pos] = (_Ty&&)temp;
      }
      else
      {
        for (size_t j = i; j > pos; --j)
          c_vector[j] = (_Ty&&)c_vector[j - 1];
        c_vector[pos] = (_Ty&&)temp;
      }
      break;
    }
  }
  return;
}

template<class _Ty>
void Sort::bubble_sort(_Ty* c_vector, const size_t size)
{
  bool invalidated{ false };

  if (size < 2) return;

  do
  {
    invalidated = false;
    for (uint64_t i{ 1ULL }; i < size; ++i)
      if (c_vector[i] < c_vector[i - 1])
      {
        Sort::swap(c_vector[i], c_vector[i - 1]);
        invalidated = true;
      }

  } while (invalidated);
  return;
}

template<class _Ty>
bool Sort::radix_sort(_Ty* c_vector, const size_t size)
{
  static_assert(std::is_arithmetic_v<_Ty>, "Requires arithmetic typing");

  if (size < 2ULL) return true;

  _Ty* input = c_vector;
  _Ty* output = (_Ty*)malloc(sizeof(_Ty) * size);

  if (!(output))
    return false;

  size_t bit{ 0b1ULL };

  for (uint64_t iteration{ 0ULL }; iteration < CHAR_BIT * sizeof(_Ty); ++iteration) // Since it's an arithmetic type, we can do bit operations
  {
    size_t front{ 0ULL }, back{ size - 1 };

    for (uint64_t index{ 0ULL }; index < size; ++index)
      if (!(input[index] & bit))
      {
        output[front] = input[index];
        ++front;
      }

    for (uint64_t index{ size }; index-- > 0;)
      if (input[index] & bit)
      {
        output[back] = input[index];
        --back;
      }

    Sort::swap(input, output);
    bit <<= 1;
  }

  if constexpr (CHAR_BIT & sizeof(_Ty) & 0b1) // for fringe systems like the N64
  {
    std::copy(c_vector, c_vector + size, input);
    Sort::swap(input, output);
  }

  free(output);
  return true;
}

template<class _Ty>
void Sort::quick_sort(_Ty* c_vector, const size_t size)
{
  if (size < 2) return;
  
  std::stack<size_t> pivots{};

  size_t input_left{ 0ULL },
         input_right{ size - 1 },
         left{},
         right{};

ALGORITHM:

  while (input_right > input_left)
  {
    left  = input_left - 1; // Underflow is handled
    right = input_right + 1;

    while (true)
    {
      _Ty& pivot = c_vector[input_left];

      // Hoare partition

      do { ++left; } while (c_vector[left] < pivot);
      do { --right; } while (c_vector[right] > pivot);
      if (left >= right) break;
      Sort::swap(c_vector[left], c_vector[right]);
    }

    pivots.push(right);
    input_right = right;
  }

  switch (pivots.size())
  {
  case 0ULL:
    break;

  case 1ULL:
    input_left = pivots.top() + 1;
    pivots.pop();
    input_right = size - 1;
    goto ALGORITHM;

  default:
    input_left = pivots.top() + 1;
    pivots.pop();
    input_right = pivots.top();
    goto ALGORITHM;
  }

  return;
}

template<class _Ty>
bool Sort::tim_sort(_Ty* c_vector, const size_t size)
{
  using run_t = std::pair<size_t, size_t>;

  constexpr size_t minRun{ 64uLL };

  if (size < 2uLL) return true;
  if (size < minRun)
  {
    Sort::binary_insertion_sort(c_vector, size);
    return true;
  }

  std::vector<_Ty> buffer{};
  buffer.resize(size);

  auto run_size_calc = [](const run_t& run) { return run.second - run.first + 1; };

  constexpr bool ascending{ false }, descending{ true };
  bool current_direction{ c_vector[0] <= c_vector[1] };

  std::vector<run_t> runs{};
  run_t current_run{0uLL, 0uLL};

  size_t index{ 2uLL };
  while (index < size)
  {
    if (c_vector[index] < c_vector[index - 1] != current_direction)
    {
      current_run.second = index - 1;
      { // Padding
        size_t run_size = run_size_calc(current_run);

        if (current_direction)
          Sort::reverse(c_vector + current_run.first, run_size);

        if (run_size < minRun)
        {
          current_run.second += Sort::Helpers::min(minRun - run_size, size - index);
          Sort::binary_insertion_sort(c_vector + current_run.first, minRun); // replace with binary insertion sort
          index = current_run.second;
        }
      }
      runs.push_back(current_run);
      goto CHECK;
    
    UPDATE:
      current_run.first = Sort::Helpers::min(index  + 1, size - 1);
      current_direction ^= current_direction;
    }
    ++index;
  }

  if (index - 1 != runs.back().second)
  {
    current_run.second = index - 1;
    if (current_direction) 
      Sort::reverse(c_vector + current_run.first, run_size_calc(current_run));
    runs.push_back(current_run);
  }

CHECK:
  if (runs.size() > 2)
  {
    run_t& a = runs.back(); // Right
    run_t& b = runs[runs.size() - 2]; // Middle
    run_t& c = runs[runs.size() - 3]; // Left

    size_t size_a = run_size_calc(a);
    size_t size_b = run_size_calc(b);
    size_t size_c = run_size_calc(c);

    if (size_a <= size_b + size_c || size_b <= size_c)
    {
      if (size_a < size_c)
      {
        Sort::Helpers::merge_runs(c_vector, b.first, a.first, a.second, buffer.data());
        b.second = a.second;
      }
      else
      {
        Sort::Helpers::merge_runs(c_vector, c.first, b.first, b.second, buffer.data());
        c.second = b.second;
        b = a;
      }
      runs.pop_back();
    }
  }

  if (index < size) goto UPDATE;

  // Merge remaining runs
  for (size_t i{ 1uLL }; i < runs.size(); ++i)
  {
    run_t& left{ runs[i - 1] }, 
      right{ runs[i] };

    Sort::Helpers::merge_runs(c_vector, left.first, right.first, right.second, buffer.data());
    right.first = 0uLL;
  }

  return true;
}

template<class _Ty>
void Sort::intro_sort(_Ty* c_vector, const size_t size)
{
  if (size < 2uLL) return;
  if (size < 16uLL) { Sort::insertion_sort(c_vector, size); return; }

  size_t input_left{ 0ULL }, input_right{ size - 1 }, left{}, right{};
  size_t current_size{};
  size_t depth{ 0uLL };
  std::stack<size_t> pivots{};

  for (size_t temp{ size >> 1 }; temp > 0uLL; temp >>= 1) ++depth; // log_2(n)
  depth <<= 1;

  auto median_to_start = [c_vector](size_t start, size_t end) {
    size_t middle = (start & end) + ((start ^ end) >> 1);
    _Ty& a{ c_vector[start] }, b{ c_vector[middle] }, c{ c_vector[end] };
    if (b < a) Sort::swap(a, b);
    if (c < b) Sort::swap(b, c); // biggest value at c
    if ( !(b < a) ) Sort::swap(a, b); // median value at a
    return;
  };

ALGORITHM:
  current_size = input_right - input_left + 1;

  if (current_size < 16) // Insertion sort
  {
    Sort::insertion_sort(c_vector + input_left, current_size);
    ++depth;
    goto NEXT_PIVOT;
  }
  else if (depth == 0)
  {
    Sort::heap_sort(c_vector + input_left, current_size);
    ++depth;
    goto NEXT_PIVOT;
  }
  else // Quicksort part
  {
    median_to_start(input_left, input_right);
    _Ty& pivot = c_vector[input_left];

    left = input_left - 1; // Underflow is handled
    right = input_right + 1;

    while (true)
    {
      // Hoare partition

      do { ++left; } while (c_vector[left] < pivot);
      do { --right; } while (c_vector[right] > pivot);
      if (left >= right) break;
      Sort::swap(c_vector[left], c_vector[right]);
    }

    pivots.push(right);
    input_right = right;
    
    --depth;
  }
  goto ALGORITHM;

NEXT_PIVOT:
  switch (pivots.size())
  {
  case 0ULL:
    break;

  case 1ULL:
    input_left = pivots.top() + 1;
    pivots.pop();
    input_right = size - 1;
    goto ALGORITHM;

  default:
    input_left = pivots.top() + 1;
    pivots.pop();
    input_right = pivots.top();
    goto ALGORITHM;
  }

  return;
}