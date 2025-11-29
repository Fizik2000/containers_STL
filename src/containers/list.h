#ifndef list_h
#define list_h

#include "includes.h"

namespace s21 {
template <class T>
class list {
 private:
  node<T>* first;
  node<T>* last;
  size_t list_size;

 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using iterator = node<T>*;
  using const_iterator = const node<T>*;
  using size_type = size_t;

 private:
 public:
  list();
  list(size_type n);
  list(std::initializer_list<value_type> const& items);
  list(const list& l);
  list(list&& l);
  ~list();
  list<T> operator=(list&& l);

  const_reference front();
  const_reference back();

  iterator begin();
  iterator end();

  bool empty();
  size_type size();
  size_type max_size();

  void clear();
  iterator insert(iterator pos, const_reference value);
  void erase(iterator pos);
  void push_back(const_reference value);
  void pop_back();
  void push_front(const_reference value);
  void pop_front();
  void swap(list& other);
  void merge(list& other);
  void splice(iterator pos, list& other);
  void reverse();
  void unique();

  template <typename... Args>
  iterator insert_many(iterator pos, Args&&... args);
  template <typename... Args>
  void insert_many_back(Args&&... args);
  template <typename... Args>
  void insert_many_front(Args&&... args);
};
}  // namespace s21

using namespace s21;

template <typename T>
list<T>::list() {
  first = nullptr;
  last = first;
  list_size = 0;
}

template <typename T>
list<T>::list(size_type n) {
  first = nullptr;
  last = first;
  list_size = 0;
  for (size_type st = 0; st < n; ++st) push_back(0);
}

template <typename T>
list<T>::list(std::initializer_list<value_type> const& items) {
  first = nullptr;
  last = first;
  list_size = 0;
  for (auto it = items.begin(); it != items.end(); ++it) push_back(*it);
}

template <typename T>
list<T>::list(const list& l) {
  first = nullptr;
  last = first;
  list_size = 0;
  iterator it = l.first;
  while (it != nullptr) {
    push_back(it->value);
    it = it->next;
  }
}

template <typename T>
list<T>::list(list&& l) {
  first = std::move(l.first);
  last = std::move(l.last);
  list_size = std::move(l.list_size);
  l.first = nullptr;
  l.last = nullptr;
  l.list_size = 0;
}

template <typename T>
list<T> list<T>::operator=(list&& l) {
  if (this != &l) {
    this->~list();
    first = std::move(l.first);
    last = std::move(l.last);
    list_size = std::move(l.list_size);
    l.first = nullptr;
    l.last = nullptr;
    l.list_size = 0;
  }
  return *this;
}

template <typename T>
list<T>::~list() {
  clear();
}

template <typename T>
void list<T>::push_back(const_reference value) {
  iterator element = new node<T>;
  element->next = nullptr;
  element->value = value;
  element->prev = last;

  if (last == nullptr) {
    first = element;
    last = element;
  } else {
    last->next = element;
    last = element;
  }
  ++list_size;
}

template <typename T>
void list<T>::push_front(const_reference value) {
  iterator element = new node<T>;

  element->prev = nullptr;
  element->next = first;
  element->value = value;

  if (first == nullptr) last = element;
  if (first != nullptr) first->prev = element;

  first = element;
  ++list_size;
}

template <typename T>
void list<T>::pop_back() {
  iterator element = last;
  last = last->prev;
  if (last != nullptr) last->next = nullptr;
  delete element;
  --list_size;
  if (list_size == 0) {
    first = nullptr;
    last = nullptr;
  }
}

template <typename T>
void list<T>::pop_front() {
  iterator element = first;
  first = first->next;
  if (first != nullptr) first->prev = nullptr;
  delete element;
  --list_size;
  if (list_size == 0) {
    first = nullptr;
    last = nullptr;
  }
}

template <typename T>
typename list<T>::const_reference list<T>::front() {
  return first->value;
}

template <typename T>
typename list<T>::const_reference list<T>::back() {
  return last->value;
}

template <typename T>
typename list<T>::iterator list<T>::begin() {
  return first;
}

template <typename T>
typename list<T>::iterator list<T>::end() {
  return last;
}

template <typename T>
bool list<T>::empty() {
  return !list_size;
}

template <typename T>
typename list<T>::size_type list<T>::size() {
  return list_size;
}

template <typename T>
typename list<T>::size_type list<T>::max_size() {
  return (std::numeric_limits<std::size_t>::max() / sizeof(node<T>) / 2);
}

template <typename T>
void list<T>::clear() {
  while (last != nullptr) pop_back();
}

template <typename T>
typename list<T>::iterator list<T>::insert(iterator pos,
                                           const_reference value) {
  iterator element;

  if (pos == last) {
    push_back(value);
    element = last;
  } else {
    element = new node<T>;
    element->next = pos->next;
    element->prev = pos;
    element->value = value;
    pos->next->prev = element;
    pos->next = element;
    ++list_size;
  }

  return element;
}

template <typename T>
void list<T>::erase(iterator pos) {
  if (pos == first)
    pop_front();
  else if (pos == last)
    pop_back();
  else {
    pos->prev->next = pos->next;
    pos->next->prev = pos->prev;
    delete pos;
    --list_size;
  }
}

template <typename T>
void list<T>::swap(list& other) {
  std::swap(first, other.first);
  std::swap(last, other.last);
  std::swap(list_size, other.list_size);
}

template <typename T>
void list<T>::merge(list& other) {
  last->next = other.first;
  other.first->prev = last;
  last = other.last;
  list_size += other.list_size;
  other.list_size = 0;
  other.first = nullptr;
  other.last = nullptr;
}

template <typename T>
void list<T>::splice(iterator pos, list& other) {
  iterator pos2 = pos;
  for (iterator ll = other.begin(); ll; ll = ll->next) {
    insert(pos2, ll->value);
  }
  other.list_size = 0;
  other.first = nullptr;
  other.last = nullptr;
}

template <typename T>
void list<T>::reverse() {
  for (iterator it = first; it != nullptr; it = it->prev)
    std::swap(it->next, it->prev);
  std::swap(first, last);
}

template <typename T>
void list<T>::unique() {
  for (iterator it = first; it != nullptr; it = it->next) {
    bool has_it = 0;
    iterator it2 = first;
    for (; it2 != it && has_it == 0; it2 = it2->next) {
      if (it2->value == it->value) {
        has_it = true;
        has_it = 1;
      }
    }
    if (has_it) {
      it2 = it;
      it = it->prev;
      erase(it2);
    }
  }
}

template <typename T>
template <typename... Args>
list<T>::iterator list<T>::insert_many(iterator pos, Args&&... args) {
  iterator pos2 = pos;
  list<value_type> l;
  (l.push_back(std::forward<Args>(args)), ...);
  for (iterator ll = l.begin(); ll; ll = ll->next) {
    insert(pos2, ll->value);
  }
  return pos;
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_back(Args&&... args) {
  (push_back(std::forward<Args>(args)), ...);
}

template <typename T>
template <typename... Args>
void list<T>::insert_many_front(Args&&... args) {
  (push_front(std::forward<Args>(args)), ...);
}
#endif