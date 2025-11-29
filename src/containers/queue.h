#ifndef queue_h
#define queue_h

#include "includes.h"

namespace s21 {

template <typename T>
class queue {
 private:
  node<T> *first_element;
  node<T> *last_element;
  int m_size;

 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using size_type = size_t;

  queue();
  queue(std::initializer_list<value_type> const &items);
  queue(const queue &q);
  queue(queue &&q);
  ~queue();
  queue<T> operator=(queue<T> &&q);

  const_reference front();
  const_reference back();

  bool empty();
  size_type size();

  void push(const_reference value);
  void pop();
  void swap(queue &other);

  template <typename... Args>
  void insert_many_back(Args &&...args);
};

using namespace s21;

template <typename T>
queue<T>::queue() {
  m_size = 0;
}

template <typename T>
queue<T>::~queue() {
  while (m_size) pop();
}

template <typename T>
queue<T>::queue(std::initializer_list<value_type> const &items) {
  m_size = 0;
  for (auto it = items.begin(); it != items.end(); it++) this->push(*it);
}

template <typename T>
void queue<T>::push(const_reference value) {
  if (!m_size) {
    first_element = new node<T>;
    first_element->next = nullptr;
    last_element = first_element;
  } else {
    node<T> *time_node = new node<T>;
    time_node->next = first_element;
    first_element = time_node;
  }
  first_element->value = value;
  ++m_size;
}

template <typename T>
void queue<T>::pop() {
  if (m_size) {
    node<T> *time_node = first_element;
    first_element = first_element->next;
    --m_size;
    delete time_node;
  }
}

template <typename T>
typename queue<T>::const_reference queue<T>::front() {
  return last_element->value;
}

template <typename T>
typename queue<T>::const_reference queue<T>::back() {
  return first_element->value;
}

template <typename T>
bool queue<T>::empty() {
  return !m_size;
}

template <typename T>
typename queue<T>::size_type queue<T>::size() {
  return m_size;
}

template <typename T>
void queue<T>::swap(queue &other) {
  std::swap(first_element, other.first_element);
  std::swap(last_element, other.last_element);
  std::swap(m_size, other.m_size);
}

template <typename T>
queue<T> queue<T>::operator=(queue<T> &&q) {
  if (this != &q) {
    this->~queue();
    first_element = std::move(q.first_element);
    last_element = std::move(q.last_element);
    m_size = std::move(q.m_size);
    q.first_element = nullptr;
    q.last_element = nullptr;
    q.m_size = 0;
  }
  return *this;
}

template <typename T>
queue<T>::queue(const queue &q) {
  m_size = 0;
  for (node<T> *elem = q.first_element; m_size < q.m_size; elem = elem->next)
    this->push(elem->value);
}

template <typename T>
queue<T>::queue(queue &&q) {
  if (this != &q) {
    first_element = std::move(q.first_element);
    last_element = std::move(q.last_element);
    m_size = std::move(q.m_size);
    q.first_element = nullptr;
    q.last_element = nullptr;
    q.m_size = 0;
  }
}

template <typename T>
template <typename... Args>
void queue<T>::insert_many_back(Args &&...args) {
  (push(std::forward<Args>(args)), ...);
}

}  // namespace s21

#endif