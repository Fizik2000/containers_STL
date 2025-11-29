#ifndef stack_h
#define stack_h

#include "includes.h"

namespace s21 {

template <typename T>
class stack {
 private:
  node<T> *top_element;
  int m_size;

 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = size_t;

 private:
  T element(size_type i) const;

 public:
  stack();
  stack(std::initializer_list<value_type> const &items);
  stack(const stack &s);
  stack(stack &&s);
  ~stack();
  stack<T> &operator=(const stack<T> &other);

  // Element acsess
  const_reference top();

  // Stack Capacity
  bool empty();
  size_type size() const;

  // Stack Modifiers
  void push(const_reference value);
  void pop();
  void swap(stack &other);

  template <typename... Args>
  void insert_many_back(Args &&...args);
};

}  // namespace s21

using namespace s21;

template <typename T>
stack<T>::stack() {
  m_size = 0;
}

template <typename T>
stack<T>::stack(std::initializer_list<value_type> const &items) {
  m_size = 0;
  for (auto it = items.begin(); it != items.end(); it++) push(*it);
}

template <typename T>
stack<T>::stack(const stack &s) {
  m_size = 0;
  *this = s;
}

template <typename T>
stack<T>::stack(stack<T> &&other) {
  this->m_size = std::move(other.m_size);
  this->top_element = std::move(other.top_element);
  other.m_size = 0;
  other.top_element = nullptr;
}

template <typename T>
stack<T> &stack<T>::operator=(const stack<T> &other) {
  if (this != &other) {
    this->~stack();
    for (size_type i = 1; i <= other.size(); ++i) this->push(other.element(i));
  }
  return *this;
}

template <typename T>
stack<T>::~stack() {
  while (m_size) this->pop();
}

template <typename T>
void stack<T>::pop() {
  if (m_size) {
    --m_size;
    node<T> *time_top_element = top_element;
    top_element = top_element->prev;
    delete time_top_element;
  }
}

template <typename T>
void stack<T>::push(const_reference value) {
  if (!m_size) {
    top_element = new node<T>;
    top_element->prev = nullptr;
  } else {
    node<T> *time_top_element = new node<T>;
    time_top_element->prev = top_element;
    top_element = time_top_element;
  }
  top_element->value = value;
  ++m_size;
}

template <typename T>
typename stack<T>::const_reference stack<T>::top() {
  return top_element->value;
}

template <typename T>
bool stack<T>::empty() {
  return !m_size;
}

template <typename T>
typename stack<T>::size_type stack<T>::size() const {
  return (size_type)m_size;
}

template <typename T>
void stack<T>::swap(stack &other) {
  std::swap(top_element, other.top_element);
  std::swap(m_size, other.m_size);
}

template <typename T>
T stack<T>::element(stack<T>::size_type i) const {
  size_type l = this->size() - i;
  node<T> *ret = this->top_element;
  for (; l > 1; --l) ret = ret->prev;
  return ret->value;
}

template <typename T>
template <typename... Args>
void stack<T>::insert_many_back(Args &&...args) {
  (push(std::forward<Args>(args)), ...);
}

#endif
