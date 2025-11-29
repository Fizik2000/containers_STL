#ifndef includes_h
#define includes_h

#include <iostream>
#include <limits>

namespace s21 {
template <typename T>
class node {
 public:
  T value;
  node* prev;
  node* next = prev;
  node* right;
  node* left = prev;
};

template <typename Key, typename T>
class map_node {
 public:
  Key key;
  T value;
  map_node* prev;
  map_node* right;
  map_node* left;
};

template <typename Key>
class multiset_node {
 public:
  Key key;
  size_t key_number = 0;
  multiset_node* right;
  multiset_node* left;
};

}  // namespace s21

#endif