#ifndef vector_h
#define vector_h

#include "includes.h"

namespace s21 {
template <class T>
class vector {
 private:
  size_t m_size;
  size_t m_capacity;
  T *arr;

 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = size_t;

 private:
  void reserve_more_capacity(size_type size);

 public:
  vector() : m_size(0U), m_capacity(0U), arr(nullptr) {}
  explicit vector(size_type n)
      : m_size(n), m_capacity(n), arr(n ? new T[n] : nullptr) {}
  vector(std::initializer_list<value_type> const &items);
  vector(const vector &v)
      : m_size(v.m_size),
        m_capacity(v.m_capacity),
        arr(v.m_size ? new T[v.m_capacity] : nullptr) {
    for (size_type i = 0; i < m_capacity; ++i) arr[i] = v.arr[i];
  };
  vector(vector &&v) : m_size(v.m_size), m_capacity(v.m_capacity), arr(v.arr) {
    v.arr = nullptr;
    v.m_size = 0;
  }
  vector<T> operator=(vector &v) noexcept;

  // destructor
  ~vector() { delete[] arr; }

  // element access
  reference at(size_type i);
  T operator[](size_type i) { return *(arr + i); };
  const_reference front();
  const_reference back();
  T *data();

  // iterators
  iterator begin();
  iterator end();

  // capacity information
  bool empty();
  size_type size();
  size_type max_size();
  void reserve(size_type size);
  size_type capacity();
  void shrink_to_fit();

  // modifiers
  void clear();
  iterator insert(iterator pos, const_reference value);
  void erase(iterator pos);
  void push_back(const_reference value);
  void pop_back();
  void swap(vector &other);

  template <typename... Args>
  iterator insert_many(iterator pos, Args &&...args);
  template <typename... Args>
  void insert_many_back(Args &&...args);

  // operators
};
}  // namespace s21

using namespace s21;

template <typename T>
void vector<T>::reserve_more_capacity(size_t size) {
  if (size > m_capacity) {
    value_type *buff = new value_type[size];
    for (size_t i = 0; i < m_size; ++i) buff[i] = std::move(arr[i]);
    delete[] arr;
    arr = buff;
    m_capacity = size;
  }
}

// initializer list constructor (allows creating lists with initializer lists,
// see main.cpp)
template <typename T>
vector<T>::vector(std::initializer_list<value_type> const &items) {
  arr = new value_type[items.size()];
  int i = 0;
  for (auto it = items.begin(); it != items.end(); it++) {
    arr[i] = *it;
    i++;
  }
  m_size = items.size();
  m_capacity = items.size();
};

template <typename T>
size_t vector<T>::size() {
  return m_size;
}

template <typename T>
typename vector<T>::reference vector<T>::at(size_type i) {
  return arr[i];
}

template <typename T>
typename vector<T>::const_reference vector<T>::front() {
  return *arr;
}

template <typename T>
typename vector<T>::const_reference vector<T>::back() {
  return arr[m_size - 1];
}

template <typename T>
T *vector<T>::data() {
  return arr;
}

template <typename T>
typename vector<T>::iterator vector<T>::begin() {
  return arr;
}

template <typename T>
typename vector<T>::iterator vector<T>::end() {
  return arr + m_size;
}

template <typename T>
bool vector<T>::empty() {
  return !m_size;
}

template <typename T>
typename vector<T>::size_type vector<T>::max_size() {
  return std::numeric_limits<std::size_t>::max() / sizeof(value_type);
}

template <typename T>
void vector<T>::reserve(size_type size) {
  if (size <= m_capacity) {
    return;
  }

  m_capacity = size;
  iterator new_arr = new value_type[size];
  std::copy(arr, arr + m_size, new_arr);
  delete[] arr;
  arr = new_arr;
}

template <typename T>
typename vector<T>::size_type vector<T>::capacity() {
  return m_capacity;
}

template <typename T>
void vector<T>::shrink_to_fit() {
  m_capacity = m_size;
  iterator new_arr = new value_type[m_size];
  std::copy(arr, arr + m_size, new_arr);
  delete[] arr;
  arr = new_arr;
}

template <typename T>
void vector<T>::clear() {
  delete[] arr;
  m_size = 0U;
  m_capacity = 0U;
}

template <typename T>
typename vector<T>::iterator vector<T>::insert(iterator pos,
                                               const_reference value) {
  size_type ind = pos - begin();
  if (m_size == m_capacity) reserve_more_capacity(m_size ? m_size * 2 : 1);

  iterator new_pos = begin() + ind;
  for (iterator iter = end(); iter >= pos; --iter) *(iter + 1) = *iter;

  *(new_pos) = value;
  ++m_size;
  return new_pos;
}
template <typename T>
void vector<T>::erase(iterator pos) {
  for (iterator iter = pos; iter < end(); ++iter) *(iter) = *(iter + 1);
  --m_size;
}

template <typename T>
void vector<T>::swap(vector<T> &other) {
  std::swap(arr, other.arr);
  std::swap(m_size, other.m_size);
  std::swap(m_capacity, other.m_capacity);
}

template <typename T>
void vector<T>::push_back(const_reference value) {
  if (m_size == m_capacity) {
    reserve_more_capacity(m_size ? m_size * 2 : 1);
  }
  arr[m_size++] = value;
}

template <typename T>
void vector<T>::pop_back() {
  if (m_size > 0) --m_size;
}

template <typename T>
vector<T> vector<T>::operator=(vector<T> &v) noexcept {
  if (this != &v) {
    this->~vector();
    m_size = v.m_size;
    m_capacity = v.m_capacity;
    arr = new T[m_capacity];
    for (int i = 0; i < m_capacity; ++i) arr[i] = v.arr[i];
  }
  return *this;
}

template <typename T>
template <typename... Args>
vector<T>::iterator vector<T>::insert_many(iterator pos, Args &&...args) {
  vector<T> tmp;
  (tmp.push_back(std::forward<Args>(args)), ...);
  pos = insert(pos, 8);
  return begin();
}

template <typename T>
template <typename... Args>
void vector<T>::insert_many_back(Args &&...args) {
  (push_back(std::forward<Args>(args)), ...);
}

#endif