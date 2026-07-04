#pragma once

// Implementation for range-based for loops over [start, stop)
template<class _Ty>
struct index_range
{
  struct iterator
  {
    _Ty value{};

    iterator(_Ty starting_value) 
      : value{starting_value}
    {}

    _Ty operator*() { return value; }
    bool operator!=(const iterator& other) { return this->value < other.value; }
    iterator& operator++() { ++value; return *this; }
    iterator& operator--() { --value; return *this; }
  };

  _Ty start{};
  _Ty stop{};

  constexpr index_range() = default;
  constexpr index_range(_Ty stop_pos)
    : start{}
    , stop{stop_pos}
  {}
  constexpr index_range(_Ty start_pos, _Ty stop_pos)
    : start{start_pos}
    , stop{stop_pos}
  {}
  ~index_range() = default;

  iterator begin() const { return iterator(start); }
  iterator end() const { return iterator(stop); }
};

// Implementation for range-based for loops as i <- start : (stop, start]
template<class _Ty>
struct index_reverse_range
{
  struct iterator
  {
    _Ty value{};

    iterator(_Ty starting_value)
      : value{ starting_value }
    {}

    _Ty operator*() { return value; }
    bool operator!=(const iterator& other) { return this->value > other.value; }
    iterator& operator++() { --value; return *this; }
    iterator& operator--() { ++value; return *this; }
  };

  _Ty start{};
  _Ty stop{};

  constexpr index_reverse_range() = default;
  constexpr index_reverse_range(_Ty start_pos, _Ty stop_pos)
    : start{ start_pos }
    , stop{ stop_pos }
  {}
  ~index_reverse_range() = default;

  iterator begin() const { return iterator(start); }
  iterator end() const { return iterator(stop); }
};