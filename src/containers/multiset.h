#ifndef multiset_h
#define multiset_h

#include "includes.h"

namespace s21 {
template <typename Key>
class multiset {
 private:
  multiset_node<Key>* root;
  size_t tree_size = 1;

 public:
  using key_type = Key;
  using value_type = Key;
  using reference = key_type&;
  using const_reference = const key_type&;
  using iterator = multiset_node<Key>*;
  using const_iterator = const multiset_node<Key>*;
  using size_type = size_t;

 private:
  void clear_(multiset_node<Key>* elem);
  void insert_or_ret(iterator elem);

 public:
  multiset();
  multiset(std::initializer_list<key_type> const& items);
  multiset(const multiset& ms);
  multiset(multiset&& ms);
  ~multiset();
  multiset<Key> operator=(multiset&& ms);

  iterator begin();
  iterator end();

  bool empty();
  size_type size();
  size_type max_size();

  void clear();
  iterator insert(const key_type& key);
  void erase(iterator pos);
  void swap(multiset& other);

  iterator find(const Key& key);
  size_type count(const Key& key);
  bool contains(const Key& key);
};
}  // namespace s21

using namespace s21;

template <typename Key>
multiset<Key>::multiset() {
  root = nullptr;
  tree_size = 0;
}

template <typename Key>
multiset<Key>::multiset(std::initializer_list<key_type> const& items) {
  root = nullptr;
  tree_size = 0;
  for (auto it = items.begin(); it != items.end(); ++it) insert(*it);
}

template <typename Key>
multiset<Key>::multiset(const multiset& ms) {
  root = nullptr;
  tree_size = 0;
  insert_or_ret(root);
}

template <typename Key>
multiset<Key>::multiset(multiset&& ms) {
  root = std::move(ms.root);
  tree_size = std::move(ms.tree_size);
  ms.root = nullptr;
  ms.root = nullptr;
}

template <typename Key>
multiset<Key> multiset<Key>::operator=(multiset&& ms) {
  if (this != &ms) {
    clear_(root);
    root = std::move(ms.root);
    tree_size = std::move(ms.tree_size);
    ms.root = nullptr;
    ms.root = nullptr;
  }
}

template <typename Key>
multiset<Key>::~multiset() {
  clear_(root);
}

template <typename Key>
multiset<Key>::iterator multiset<Key>::insert(const key_type& key) {
  multiset_node<Key>* elem = root;
  multiset_node<Key>* elem_next = root;
  int flag = 1;
  while (elem_next != nullptr && flag) {
    if (key < elem->key) {
      elem_next = elem->left;
      flag = 1;
    } else if (key > elem->key) {
      elem_next = elem->right;
      flag = 2;
    } else
      flag = 0;
    if (elem_next != nullptr) elem = elem_next;
  }
  if (flag) {
    multiset_node<Key>* el;
    el = new multiset_node<Key>;
    el->key = key;
    el->left = nullptr;
    el->right = nullptr;
    if (root == nullptr)
      root = el;
    else if (flag == 1)
      elem->left = el;
    else if (flag == 2)
      elem->right = el;
    elem = el;
  }
  ++tree_size;
  ++elem->key_number;
  return elem;
}

template <typename Key>
multiset<Key>::size_type multiset<Key>::count(const Key& key) {
  iterator elem = root;
  while (elem && key != elem->key) {
    if (key < elem->key)
      elem = elem->left;
    else
      elem = elem->right;
  }
  return elem ? elem->key_number : 0;
}

template <typename Key>
multiset<Key>::iterator multiset<Key>::begin() {
  iterator elem = root;
  while (elem->left) elem = elem->left;
  return elem;
}

template <typename Key>
multiset<Key>::iterator multiset<Key>::end() {
  iterator elem = root;
  while (elem->right) elem = elem->right;
  return elem;
}

template <typename Key>
bool multiset<Key>::empty() {
  return tree_size ? 0 : 1;
}

template <typename Key>
multiset<Key>::size_type multiset<Key>::size() {
  return tree_size;
}

template <typename Key>
multiset<Key>::size_type multiset<Key>::max_size() {
  return std::numeric_limits<size_type>::max() / sizeof(key_type);
}

template <typename Key>
void multiset<Key>::clear() {
  clear_(root);
  tree_size = 0;
}

template <typename Key>
void multiset<Key>::erase(iterator pos) {
  --pos->key_number;
  --tree_size;
  if (pos->key_number == 0) {
    multiset_node<Key>* elem = root;
    multiset_node<Key>* elem_prev = root;
    int flag = 1;
    if (pos == root) {
      if (root->left == nullptr && root->right == nullptr) {
        delete root;
        root = nullptr;
      } else if (root->left == nullptr) {
        multiset_node<Key>* k = root;
        root = root->right;
        delete k;
      } else if (root->right == nullptr) {
        multiset_node<Key>* k = root;
        root = root->left;
        delete k;
      } else {
        multiset_node<Key>* q = root->right;
        multiset_node<Key>* q_prev = root;
        while (q != nullptr) {
          q_prev = q;
          q = q->left;
        }
        root->key = q_prev->key;
      }
    } else
      while (flag == 1) {
        if (pos->key < elem->key) {
          if (elem->left == nullptr)
            flag = 2;
          else
            elem = elem->left;
        } else if (pos->key > elem->key) {
          if (elem->right == nullptr)
            flag = 2;
          else
            elem = elem->right;
        }
        if (elem->key != pos->key)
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
        multiset_node<Key>* e = elem->right;
        multiset_node<Key>* e_prev = elem;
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
        elem->key = e->key;
        delete e;
      }
    }
  }
}

template <typename Key>
void multiset<Key>::clear_(multiset_node<Key>* elem) {
  if (elem == nullptr) return;
  clear_(elem->left);
  clear_(elem->right);
  elem->key_number = 0;
  delete elem;
}

template <typename Key>
void multiset<Key>::insert_or_ret(iterator elem) {
  if (elem == nullptr) return;
  insert(elem->key);
  insert_or_ret(elem->left);
  insert_or_ret(elem->right);
}

template <typename Key>
void multiset<Key>::swap(multiset& other) {
  std::swap(root, other.root);
  std::swap(tree_size, other.tree_size);
}

template <typename Key>
multiset<Key>::iterator multiset<Key>::find(const Key& key) {
  iterator elem = root;
  while (elem && key != elem->key) {
    if (key < elem->key)
      elem = elem->left;
    else
      elem = elem->right;
  }
  return elem;
}

template <typename Key>
bool multiset<Key>::contains(const Key& key) {
  iterator elem = root;
  while (elem && key != elem->key) {
    if (key < elem->key)
      elem = elem->left;
    else
      elem = elem->right;
  }
  return elem ? 1 : 0;
}

#endif