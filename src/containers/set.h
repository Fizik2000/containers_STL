#ifndef set_h
#define set_h

#include <vector>

#include "includes.h"

namespace s21 {
template <typename key>
class set {
 private:
  node<key>* root;
  size_t tree_size;

 public:
  using T = key;
  using key_type = key;
  using value_type = key;
  using reference = value_type&;
  using const_reference = const value_type&;
  using iterator = node<key>*;
  using const_iterstor = const key*;
  using size_type = size_t;

 private:
  iterator get_parent(iterator element);
  void clear_(node<key>* elem);
  iterator next_smallest(iterator element);

 public:
  set();
  set(std::initializer_list<value_type> const& items);
  set(set& s);
  set(set&& s);
  ~set();
  set operator=(set&& s);

  iterator begin();
  iterator end();

  bool empty();
  size_type size();
  size_type max_size();

  void clear();
  std::pair<iterator, bool> insert(const value_type& value);
  void erase(iterator pos);
  void swap(set& other);
  void merge(set& other);

  iterator find(const key& my_key);
  bool contains(const key& my_key);

  template <class... Args>
  std::vector<std::pair<iterator, bool>> insert_many(Args&&... args);
};
}  // namespace s21

using namespace s21;

template <typename key>
set<key>::set() {
  root = nullptr;
  tree_size = 0;
}

template <typename key>
set<key>::set(std::initializer_list<value_type> const& items) {
  root = nullptr;
  tree_size = 0;
  for (auto it = items.begin(); it != items.end(); it++) insert(*it);
}

template <typename key>
set<key>::set(set& s) {
  root = nullptr;
  tree_size = 0;
  iterator element = s.begin();
  while (element != s.end()) {
    insert(element->value);
    element = s.next_smallest(element);
  }
  insert(element->value);
}

template <typename key>
set<key>::set(set&& s) {
  if (this != &s) {
    root = nullptr;
    tree_size = 0;
    std::swap(root, s.root);
    std::swap(tree_size, s.tree_size);
    s.root = nullptr;
    s.tree_size = 0;
  }
}

template <typename key>
set<key> set<key>::operator=(set&& s) {
  if (this != &s) {
    ~set();
    std::swap(root, s.root);
    std::swap(tree_size, s.tree_size);
    s.root = nullptr;
    s.tree_size = 0;
  }
  return *this;
}

template <typename key>
set<key>::~set() {
  clear_(root);
}

template <typename key>
std::pair<typename set<key>::iterator, bool> set<key>::insert(
    const value_type& value) {
  std::pair<typename set<key>::iterator, bool> p;
  p.second = true;
  node<key>* elem = root;
  node<key>* elem_next = root;
  int flag = 1;
  while (elem_next != nullptr && flag) {
    if (value < elem->value) {
      elem_next = elem->left;
      flag = 1;
    } else if (value > elem->value) {
      elem_next = elem->right;
      flag = 2;
    } else
      flag = 0;
    if (elem_next != nullptr) elem = elem_next;
  }
  if (flag) {
    node<key>* el;
    el = new node<key>;
    el->value = value;
    el->left = nullptr;
    el->right = nullptr;
    if (root == nullptr)
      root = el;
    else if (flag == 1)
      elem->left = el;
    else if (flag == 2)
      elem->right = el;
    p.first = el;
  } else {
    p.first = elem;
    p.second = false;
  }

  if (p.second) ++tree_size;
  return p;
}

template <typename key>
typename set<key>::iterator set<key>::find(const key& my_key) {
  node<key>* r = nullptr;
  node<key>* elem = root;
  node<key>* elem_next = root;
  int flag = 1;
  while (elem_next != nullptr && flag) {
    if (my_key < elem->value) {
      elem_next = elem->left;
      flag = 1;
    } else if (my_key > elem->value) {
      elem_next = elem->right;
      flag = 2;
    } else
      flag = 0;
    if (elem_next != nullptr) elem = elem_next;
  }

  if (flag) {
    node<key>* el;
    el = new node<key>;
    el->value = my_key;
    el->left = nullptr;
    el->right = nullptr;
    if (root == nullptr)
      root = el;
    else if (flag == 1)
      elem->left = el;
    else if (flag == 2)
      elem->right = el;
    elem = el;
    ++tree_size;
  }
  r = elem;
  return r;
}

template <typename key>
bool set<key>::contains(const key& my_key) {
  bool b = false;
  node<key>* elem = root;
  int flag = 1;
  while (elem != nullptr && flag) {
    if (my_key < elem->value)
      elem = elem->left;
    else if (my_key > elem->value)
      elem = elem->right;
    else {
      flag = 0;
      b = true;
    }
  }
  return b;
}

template <typename key>
void set<key>::clear() {
  clear_(root);
  root = nullptr;
  tree_size = 0;
}

template <typename key>
void set<key>::clear_(node<key>* elem) {
  if (elem == nullptr) return;
  clear_(elem->left);
  clear_(elem->right);
  delete elem;
}

template <typename key>
void set<key>::erase(iterator pos) {
  node<key>* elem = root;
  node<key>* elem_prev = root;
  int flag = 1;
  if (pos == root) {
    if (root->left == nullptr && root->right == nullptr) {
      delete root;
      root = nullptr;
    } else if (root->left == nullptr) {
      node<key>* k = root;
      root = root->right;
      delete k;
    } else if (root->right == nullptr) {
      node<key>* k = root;
      root = root->left;
      delete k;
    } else {
      node<key>* q = root->right;
      node<key>* q_prev = root;
      while (q != nullptr) {
        q_prev = q;
        q = q->left;
      }
      root->value = q_prev->value;
    }
    --tree_size;
  } else
    while (flag == 1) {
      if (pos->value < elem->value) {
        if (elem->left == nullptr)
          flag = 2;
        else
          elem = elem->left;
      } else if (pos->value > elem->value) {
        if (elem->right == nullptr)
          flag = 2;
        else
          elem = elem->right;
      }
      if (elem->value != pos->value)
        elem_prev = elem;
      else
        flag = 0;
    }

  if (flag == 0) {
    if (elem_prev->left == elem) flag = 1;

    if (elem->left == nullptr && elem->right == nullptr) {
      if (flag == 1)
        elem_prev->left = nullptr;
      else
        elem_prev->right = nullptr;
      delete elem;
    } else if (elem->left == nullptr) {
      if (flag == 1)
        elem_prev->left = elem->right;
      else
        elem_prev->right = elem->right;
      delete elem;
    } else if (elem->right == nullptr) {
      if (flag == 1)
        elem_prev->left = elem->left;
      else
        elem_prev->right = elem->left;
      delete elem;
    } else {
      node<key>* e = elem->right;
      node<key>* e_prev = elem;
      if (e->left != nullptr) {
        e = e->left;
        e_prev = e->right;
      }

      while (e->left != nullptr) {
        e = e->left;
        e_prev = e->left;
      }
      if (e->right && e_prev == elem)
        e_prev->right = e;
      else if (e->right)
        e_prev->left = e;
      elem->value = e->value;
      delete e;
    }
    --tree_size;
  }
}

template <typename key>
void set<key>::swap(set& other) {
  std::swap(root, other.root);
  std::swap(tree_size, other.tree_size);
}

template <typename key>
void set<key>::merge(set& other) {
  if (other.root) {
    iterator other_last = other.root;
    while (other_last->right != nullptr) other_last = other_last->right;

    iterator other_element = other.root;
    while (other_element->left != nullptr) other_element = other_element->left;

    while (other_element != other_last) {
      std::pair<typename set<key>::iterator, bool> p =
          insert(other_element->value);
      iterator del = other_element;

      other_element = other.next_smallest(other_element);
      if (p.second) other.erase(del);
    }
    std::pair<typename set<key>::iterator, bool> p =
        insert(other_element->value);
    if (p.second) other.erase(other_element);
  }
}

template <typename key>
typename set<key>::size_type set<key>::size() {
  return tree_size;
}

template <typename key>
bool set<key>::empty() {
  return !tree_size;
}

template <typename key>
typename set<key>::size_type set<key>::max_size() {
  return std::numeric_limits<size_type>::max() / sizeof(key_type);
}

template <typename key>
typename set<key>::iterator set<key>::begin() {
  iterator element = root;
  if (root) {
    while (element->left) element = element->left;
  }
  return element;
}

template <typename key>
typename set<key>::iterator set<key>::end() {
  iterator element = root;
  if (root) {
    while (element->right) element = element->right;
  }
  return element;
}

template <typename key>
typename set<key>::iterator set<key>::get_parent(iterator element) {
  iterator elem = element == nullptr ? nullptr : root;
  int flag = 1;
  while (flag && elem != nullptr) {
    if (element->value < elem->value) {
      if (elem->left == element)
        flag = 0;
      else
        elem = elem->left;
    } else if (element->value > elem->value) {
      if (elem->right == element)
        flag = 0;
      else
        elem = elem->right;
    } else
      flag = 0;
  }
  return elem;
}

template <typename key>
typename set<key>::iterator set<key>::next_smallest(iterator element) {
  iterator r = element;
  if (element->right) {
    r = element->right;
    while (r->left != nullptr) r = r->left;
  } else {
    while (r->value > get_parent(r)->value) {
      r = get_parent(r);
    }
    r = get_parent(r);
  }
  return r;
}

template <typename Key>
template <class... Args>
std::vector<std::pair<typename set<Key>::iterator, bool>> set<Key>::insert_many(
    Args&&... args) {
  std::vector<value_type> v;
  (v.push_back(std::forward<Args>(args)), ...);
  std::vector<std::pair<typename set<Key>::iterator, bool>> vec;
  for (size_t i = 0; i < v.size(); ++i) {
    vec.push_back(insert(v[i]));
  }
  return vec;
}

#endif