#ifndef map_h
#define map_h

#include "includes.h"

namespace s21 {
template <typename Key, typename T>
class map {
 private:
  map_node<Key, T>* root;
  size_t tree_size;

 public:
  using key_type = Key;
  using mapped_type = T;
  using value_type = std::pair<const key_type, mapped_type>;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = map_node<Key, T>*;
  using const_iterstor = const Key*;
  using size_type = size_t;

 private:
  void copy_(iterator elem);
  void clear_(map_node<Key, T>* elem);

 public:
  map();
  map(std::initializer_list<value_type> const& items);
  map(const map& m);
  map(map&& m);
  ~map();
  map<Key, T> operator=(map&& m);

  T& at(const Key& key);
  T& operator[](const Key& key);

  iterator begin();
  iterator end();
  iterator element(key_type key);

  bool empty();
  size_type size();
  size_type max_size();

  void clear();
  std::pair<iterator, bool> insert(const value_type& value);
  std::pair<iterator, bool> insert(const Key& key, const T& obj);
  std::pair<iterator, bool> insert_or_assign(const Key& key, const T& obj);
  void erase(iterator pos);
  void swap(map& other);

  bool contains(const Key& key);
};
}  // namespace s21

using namespace s21;

template <typename Key, typename T>
map<Key, T>::map() {
  root = nullptr;
  tree_size = 0;
}

template <typename Key, typename T>
map<Key, T>::map(std::initializer_list<value_type> const& items) {
  root = nullptr;
  tree_size = 0;
  for (auto it : items) insert(it);
}

template <typename Key, typename T>
map<Key, T>::map(const map& m) {
  root = nullptr;
  tree_size = 0;
  copy_(m.root);
}

template <typename Key, typename T>
map<Key, T>::map(map&& m) {
  root = std::move(m.root);
  tree_size = std::move(m.tree_size);
  m.root = nullptr;
  m.tree_size = 0;
}

template <typename Key, typename T>
map<Key, T>::~map() {
  clear_(root);
}

template <typename Key, typename T>
map<Key, T> map<Key, T>::operator=(map&& m) {
  if (this != &m) {
    clear_();
    root = std::move(m.root);
    tree_size = std::move(m.tree_size);
    m.root = nullptr;
    m.tree_size = 0;
  }
  return *this;
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert(
    const Key& key, const T& obj) {
  iterator elem = root;
  bool b = true;
  int flag = 0;
  if (!root) {
  } else
    while (flag == 0) {
      if (key < elem->key) {
        if (elem->left == nullptr)
          flag = 1;
        else
          elem = elem->left;
      } else if (key > elem->key) {
        if (elem->right == nullptr)
          flag = 2;
        else
          elem = elem->right;
      } else
        flag = 3;
    }
  iterator elem_next;
  if (flag != 3) {
    elem_next = new map_node<Key, T>;
    elem_next->prev = elem;
    elem_next->left = nullptr;
    elem_next->right = nullptr;
    elem_next->key = key;
    elem_next->value = obj;
    if (flag == 0) {
      root = elem_next;
      root->prev = nullptr;
    } else if (flag == 1)
      elem->left = elem_next;
    else if (flag == 2)
      elem->right = elem_next;
    ++tree_size;
  } else {
    elem_next = elem;
    b = false;
  }

  return std::make_pair(elem_next, b);
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert(
    const value_type& value) {
  return insert(value.first, value.second);
}

template <typename Key, typename T>
std::pair<typename map<Key, T>::iterator, bool> map<Key, T>::insert_or_assign(
    const Key& key, const T& obj) {
  std::pair<iterator, bool> p = insert(key, obj);
  if (p.second == false) p.first->value = obj;
  return p;
}

template <typename Key, typename T>
T& map<Key, T>::at(const Key& key) {
  iterator elem = root;
  while (elem->key != key) {
    if (key < elem->key)
      elem = elem->left;
    else if (key > elem->key)
      elem = elem->right;
  }
  return elem->value;
}

template <typename Key, typename T>
T& map<Key, T>::operator[](const Key& key) {
  iterator elem = root;
  int flag = 0;
  if (!root) {
  } else
    while (flag == 0) {
      if (key < elem->key) {
        if (elem->left == nullptr)
          flag = 1;
        else
          elem = elem->left;
      } else if (key > elem->key) {
        if (elem->right == nullptr)
          flag = 2;
        else
          elem = elem->right;
      } else
        flag = 3;
    }
  iterator elem_next;
  if (flag != 3) {
    elem_next = new map_node<Key, T>;
    elem_next->prev = elem;
    elem_next->left = nullptr;
    elem_next->right = nullptr;
    elem_next->key = key;
    if (flag == 0) {
      root = elem_next;
      root->prev = nullptr;
    } else if (flag == 1)
      elem->left = elem_next;
    else if (flag == 2)
      elem->right = elem_next;
    ++tree_size;
  } else
    elem_next = elem;
  return elem_next->value;
}

template <typename Key, typename T>
map<Key, T>::iterator map<Key, T>::begin() {
  iterator elem = root;
  while (elem->left) elem = elem->left;
  return elem;
}

template <typename Key, typename T>
bool map<Key, T>::empty() {
  return !tree_size;
}

template <typename Key, typename T>
map<Key, T>::size_type map<Key, T>::size() {
  return tree_size;
}

template <typename Key, typename T>
map<Key, T>::size_type map<Key, T>::max_size() {
  return std::numeric_limits<size_type>::max() / sizeof(key_type);
}

template <typename Key, typename T>
void map<Key, T>::erase(iterator pos) {
  int flag = 1;
  if (pos == root) {
    flag = 0;
    if (!(root->left) && !(root->right)) {
      root = nullptr;
    } else if (root->left == nullptr) {
      root = root->right;
      root->prev = nullptr;
    } else if (root->right == nullptr) {
      root = root->left;
      root->prev = nullptr;
    } else {
      pos = pos->right;
      while (pos->left != nullptr) pos = pos->left;
      root->key = pos->key;
      root->value = pos->value;
      flag = 1;
    }
  }

  if (flag == 1) {
    if (pos->prev->right == pos) flag = 2;
    if (!(pos->left) && !(pos->right)) {
      if (flag == 1)
        pos->prev->left = nullptr;
      else
        pos->prev->right = nullptr;
    } else if (!(pos->left)) {
      if (flag == 1)
        pos->prev->left = pos->right;
      else
        pos->prev->right = pos->right;
      pos->right = pos->prev;
    } else if (!(pos->right)) {
      if (flag == 1)
        pos->prev->left = pos->left;
      else
        pos->prev->right = pos->left;
      pos->left = pos->prev;
    } else {
      iterator old_pos = pos;
      pos = pos->right;
      flag = 2;
      while (pos->left != nullptr) {
        pos = pos->left;
        flag = 1;
      }
      old_pos->key = pos->key;
      old_pos->value = pos->value;
      if (flag == 1)
        pos->prev->left = nullptr;
      else if (flag == 2)
        pos->prev->right = nullptr;
    }
  }

  delete pos;
  --tree_size;
}

template <typename Key, typename T>
map<Key, T>::iterator map<Key, T>::end() {
  iterator elem = root;
  while (elem->right) elem = elem->right;
  return elem;
}

template <typename Key, typename T>
map<Key, T>::iterator map<Key, T>::element(key_type key) {
  iterator elem = root;
  while (key != elem->key) {
    if (key < elem->key)
      elem = elem->left;
    else
      elem = elem->right;
  }
  return elem;
}

template <typename Key, typename T>
void map<Key, T>::clear() {
  clear_(root);
  tree_size = 0;
  root = nullptr;
}

template <typename Key, typename T>
void map<Key, T>::swap(map& other) {
  std::swap(root, other.root);
  std::swap(tree_size, other.tree_size);
}

template <typename Key, typename T>
bool map<Key, T>::contains(const Key& key) {
  bool b = false;
  for (iterator elem = root; elem && !b;) {
    if (key < elem->key)
      elem = elem->left;
    else if (key > elem->key)
      elem = elem->right;
    else
      b = true;
  }
  return b;
}

template <typename Key, typename T>
void map<Key, T>::copy_(map_node<Key, T>* elem) {
  if (elem == nullptr) return;
  insert(std::make_pair(elem->key, elem->value));
  copy_(elem->left);
  copy_(elem->right);
}

template <typename Key, typename T>
void map<Key, T>::clear_(map_node<Key, T>* elem) {
  if (elem == nullptr) return;
  clear_(elem->left);
  clear_(elem->right);
  delete elem;
}

#endif