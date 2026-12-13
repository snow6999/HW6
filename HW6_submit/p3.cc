#ifndef DYNARRAY_HPP
#define DYNARRAY_HPP

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <ostream>
#include <stdexcept>
#include <type_traits>
#include <utility>

template <typename T> class Dynarray {
  static_assert(!std::is_reference_v<T>,
                "Dynarray cannot store reference types.");
  static_assert(!std::is_const_v<T> && !std::is_volatile_v<T>,
                "Dynarray cannot store const- or volatile-qualified types.");

public:
  using size_type = std::size_t;
  using difference_type = std::ptrdiff_t;
  using value_type = T;
  using pointer = value_type *;
  using const_pointer = const value_type *;
  using reference = value_type &;
  using const_reference = const value_type &;
  using iterator = pointer;
  using const_iterator = const_pointer;
  using reverse_iterator = std::reverse_iterator<iterator>;
  using const_reverse_iterator = std::reverse_iterator<const_iterator>;

private:
  size_type mLen;
  T *mData;

  void swap(Dynarray &other) noexcept {
    std::swap(mData, other.mData);
    std::swap(mLen, other.mLen);
  }

public:
  Dynarray() : mLen{0}, mData{nullptr} {}

  explicit Dynarray(size_type n) : mLen{n}, mData{n ? new T[n]() : nullptr} {}

  Dynarray(size_type n, const T &value)
      : mLen{n}, mData{n ? new T[n] : nullptr} {
    if (mLen != 0) {
      std::fill_n(mData, mLen, value);
    }
  }

  template <typename ForwardIter,
            typename = std::enable_if_t<std::is_base_of_v<
                std::forward_iterator_tag,
                typename std::iterator_traits<
                    ForwardIter>::iterator_category>>>
  Dynarray(ForwardIter first, ForwardIter last)
      : mLen{static_cast<size_type>(std::distance(first, last))},
        mData{mLen ? new T[mLen] : nullptr} {
    if (mLen != 0) {
      std::copy(first, last, mData);
    }
  }

  Dynarray(const Dynarray &other)
      : mLen{other.mLen}, mData{other.mLen ? new T[other.mLen] : nullptr} {
    if (mLen != 0) {
      std::copy(other.mData, other.mData + other.mLen, mData);
    }
  }

  Dynarray &operator=(const Dynarray &other) {
    if (this != &other) {
      Dynarray copy{other};
      swap(copy);
    }
    return *this;
  }

  Dynarray(Dynarray &&other) noexcept
      : mLen{std::exchange(other.mLen, 0)},
        mData{std::exchange(other.mData, nullptr)} {
    // Both members were initialized above; the source is already empty.
  }

  Dynarray &operator=(Dynarray &&other) noexcept {
    if (this != &other) {
      delete[] mData;
      mData = other.mData;
      mLen = other.mLen;
      other.mData = nullptr;
      other.mLen = 0;
    }
    return *this;
  }

  ~Dynarray() { delete[] mData; }

  size_type size() const noexcept { return mLen; }

  bool empty() const noexcept { return mLen == 0; }

  reference at(size_type i) {
    if (i >= mLen) {
      throw std::out_of_range("Dynarray::at: index out of range");
    }
    return mData[i];
  }

  const_reference at(size_type i) const {
    if (i >= mLen) {
      throw std::out_of_range("Dynarray::at: index out of range");
    }
    return mData[i];
  }

  reference operator[](size_type i) noexcept { return mData[i]; }

  const_reference operator[](size_type i) const noexcept { return mData[i]; }

  iterator begin() noexcept { return mData; }

  const_iterator begin() const noexcept { return mData; }

  const_iterator cbegin() const noexcept { return mData; }

  iterator end() noexcept { return mLen ? mData + mLen : mData; }

  const_iterator end() const noexcept {
    return mLen ? mData + mLen : mData;
  }

  const_iterator cend() const noexcept {
    return mLen ? mData + mLen : mData;
  }

  reverse_iterator rbegin() noexcept { return reverse_iterator{end()}; }

  const_reverse_iterator rbegin() const noexcept {
    return const_reverse_iterator{end()};
  }

  const_reverse_iterator crbegin() const noexcept {
    return const_reverse_iterator{cend()};
  }

  reverse_iterator rend() noexcept { return reverse_iterator{begin()}; }

  const_reverse_iterator rend() const noexcept {
    return const_reverse_iterator{begin()};
  }

  const_reverse_iterator crend() const noexcept {
    return const_reverse_iterator{cbegin()};
  }

  friend bool operator==(const Dynarray &left, const Dynarray &right) {
    return std::equal(left.begin(), left.end(),
                      right.begin(), right.end());
  }

  friend bool operator!=(const Dynarray &left, const Dynarray &right) {
    return !(left == right);
  }

  friend bool operator<(const Dynarray &left, const Dynarray &right) {
    return std::lexicographical_compare(left.begin(), left.end(),
                                        right.begin(), right.end());
  }

  friend bool operator>(const Dynarray &left, const Dynarray &right) {
    return right < left;
  }

  friend bool operator<=(const Dynarray &left, const Dynarray &right) {
    return !(right < left);
  }

  friend bool operator>=(const Dynarray &left, const Dynarray &right) {
    return !(left < right);
  }

  friend std::ostream &operator<<(std::ostream &os, const Dynarray &array) {
    os << '[';
    for (size_type i = 0; i < array.mLen; ++i) {
      if (i != 0) {
        os << ", ";
      }
      os << array.mData[i];
    }
    return os << ']';
  }
};

template <typename ForwardIter>
Dynarray(ForwardIter, ForwardIter)
    -> Dynarray<typename std::iterator_traits<ForwardIter>::value_type>;

#endif // DYNARRAY_HPP