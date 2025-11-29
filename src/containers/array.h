#ifndef array_h
#define array_h

#include "includes.h"

namespace s21 {
template <typename T, size_t N>
class array {
 private:
  size_t size_ = N;
  T arr_[N];

 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = size_t;

 private:
 public:
  array();
  array(std::initializer_list<value_type> const &items);
  array(const array &a);
  array(array &&a);
  ~array();
  array operator=(array &&a);

  reference at(size_type pos);
  reference operator[](size_type pos);
  const_reference front();
  const_reference back();
  iterator data();

  iterator begin();
  iterator end();

  bool empty();
  size_type size();
  size_type max_size();

  void swap(array &other);
  void fill(const_reference value);
};
}  // namespace s21

using namespace s21;

template <typename T, size_t N>
array<T, N>::array() {
  size_ = N;
}

template <typename T, size_t N>
array<T, N>::array(std::initializer_list<value_type> const &items) {
  size_ = N;
  size_type i = 0;
  for (auto it = items.begin(); it != items.end(); ++it) arr_[i++] = *it;
}

template <typename T, size_t N>
array<T, N>::array(const array &a) {
  for (size_t i = 0; i < size_; ++i) arr_[i] = a.arr_[i];
}

template <typename T, size_t N>
array<T, N>::array(array &&a) {
  arr_ = std::move(a.arr_);
  a.arr_ = nullptr;
}

template <typename T, size_t N>
array<T, N>::~array() {}

template <typename T, size_t N>
array<T, N> array<T, N>::operator=(array &&a) {
  if (this != &a) {
    for (size_t i = 0; i < size_; ++i) arr_[i] = std::move(a.arr_[i]);
    a.arr_ = nullptr;
  }
  return *this;
}

template <typename T, size_t N>
array<T, N>::reference array<T, N>::at(size_type pos) {
  return arr_[pos];
}

template <typename T, size_t N>
array<T, N>::reference array<T, N>::operator[](size_type pos) {
  return arr_[pos];
}

template <typename T, size_t N>
array<T, N>::const_reference array<T, N>::front() {
  return *arr_;
}

template <typename T, size_t N>
array<T, N>::const_reference array<T, N>::back() {
  return arr_[size_ - 1];
}

template <typename T, size_t N>
array<T, N>::iterator array<T, N>::data() {
  return arr_;
}

template <typename T, size_t N>
array<T, N>::iterator array<T, N>::begin() {
  return arr_;
}

template <typename T, size_t N>
array<T, N>::iterator array<T, N>::end() {
  return arr_ + size_;
}

template <typename T, size_t N>
bool array<T, N>::empty() {
  return !N;
}

template <typename T, size_t N>
array<T, N>::size_type array<T, N>::size() {
  return size_;
}

template <typename T, size_t N>
array<T, N>::size_type array<T, N>::max_size() {
  return size_;
}

template <typename T, size_t N>
void array<T, N>::swap(array &other) {
  std::swap(arr_, other.arr_);
}

template <typename T, size_t N>
void array<T, N>::fill(const_reference value) {
  for (size_t i = 0; i < size_; ++i) arr_[i] = value;
}

#endif