#include <gtest/gtest.h>

#include <array>
#include <list>
#include <map>
#include <queue>
#include <set>
#include <stack>
#include <vector>

#include "containers.h"

TEST(set, case13) {
  s21::set<int> s;
  s.find(8);
  EXPECT_EQ(s.size(), 1);
}

TEST(Multiset, case1) {
  s21::multiset<int> mn{8, 8, 8, 5, 6, 11, 15, 31};
  EXPECT_EQ(mn.size(), 8);
  EXPECT_EQ(mn.empty(), 0);
  EXPECT_EQ(mn.count(8), 3);
  EXPECT_EQ(mn.count(5), 1);
  EXPECT_EQ(mn.count(31), 1);
}

TEST(Map, case1) {
  s21::array<int, 5> a{1, 2, 3, 4, 5};
  EXPECT_EQ(a.at(1), 2);
  EXPECT_EQ(a[4], 5);
  EXPECT_EQ(a.size(), 5);
  EXPECT_EQ(a.empty(), 0);
}

TEST(Map, case2) {
  s21::map<int, char> m;
  s21::map<int, char> l{{10, 'y'}, {11, 'e'}, {12, 's'}};
  std::pair<int, char> p = {14, 'f'};
  m.insert(8, 'w');
  m.insert(5, 'a');
  m.insert(11, 'f');
  m.insert(3, 'a');
  m.insert(p);
  m.insert(8, 'r');
  m.insert_or_assign(14, 'l');
  s21::map<int, char> m3(m);
  s21::map<int, char> m4(std::move(m3));
  s21::map<int, char> m2 = m4;
  EXPECT_EQ(m.at(8), 'w');
  EXPECT_EQ(m.at(5), 'a');
  EXPECT_EQ(m.at(11), 'f');
  EXPECT_EQ(m2.at(8), 'w');
  EXPECT_EQ(m2.at(5), 'a');
  EXPECT_EQ(m2.at(11), 'f');
  EXPECT_EQ(m.at(14), 'l');
  EXPECT_EQ(l.at(10), 'y');
  EXPECT_EQ(l.at(11), 'e');
  EXPECT_EQ(l.at(12), 's');
}

TEST(List, case1) {
  s21::list<int> l{3, 5, 7, 1, 2, 3, 3, 5, 7, 4};
  l.unique();
  EXPECT_EQ(l.size(), 6);
}

TEST(List, case2) {
  s21::list<int> l{3, 5, 7, 1, 2};
  s21::list<int> l2{8, 3, 6, 1, 7};
  l2.reverse();
  l.reverse();

  EXPECT_EQ(l.front(), 2);
  EXPECT_EQ(l.back(), 3);
  EXPECT_EQ(l2.front(), 7);
  EXPECT_EQ(l2.back(), 8);
}

TEST(List, case3) {
  s21::list<int> l{3, 5, 7, 1, 2};
  s21::list<int> l2{8, 3, 6, 1, 7};
  l2.swap(l);
  l.merge(l2);

  EXPECT_EQ(l.size(), 10);
  EXPECT_EQ(l2.size(), 0);
  EXPECT_EQ(l.front(), 8);
  EXPECT_EQ(l.back(), 2);
  for (int i = 0; i < 10; ++i) l.pop_front();
  EXPECT_EQ(l.size(), 0);
}

TEST(List, case4) {
  s21::list<int> l{3, 5, 7, 1, 2};
  auto er = l.begin();
  l.insert(er, 4);

  er = l.insert(l.end(), 9);
  er = er->prev->prev->prev;

  l.erase(l.begin());
  l.erase(er);
  l.erase(l.end());

  EXPECT_EQ(l.front(), 4);
  EXPECT_EQ(l.back(), 2);
  EXPECT_EQ(l.size(), 4);
}

TEST(List, case5) {
  s21::list<int> l{3, 5, 7, 1, 2};
  auto er = l.begin();
  for (int i = 0; i < 2; ++i) er = er->next;
  er = l.insert(er, 8);

  EXPECT_EQ(er->prev->value, 7);
  EXPECT_EQ(er->value, 8);
  EXPECT_EQ(er->next->value, 1);

  for (int i = 0; i < 2; ++i) er = er->next;
  er = l.insert(er, 8);

  EXPECT_EQ(er, l.end());

  er = l.insert(l.begin(), 31);
  er = er->prev;

  EXPECT_EQ(er, l.begin());
}

TEST(List, case6) {
  s21::list<int> l{1, 2, 3, 4, 5, 6, 7, 8};
  std::list<int> ll{1, 2, 3, 4, 5, 6, 7, 8};
  EXPECT_EQ(l.size(), ll.size());
  EXPECT_EQ(l.empty(), ll.empty());
  EXPECT_EQ(l.begin()->value, ll.front());
  EXPECT_EQ(l.back(), ll.back());
  EXPECT_EQ(l.front(), ll.front());
  EXPECT_EQ(l.end()->value, ll.back());
}

TEST(Set, case1) {
  s21::set<int> s{6, 3, 2, 4, 1, 5, 8, 9};
  s21::set<int> s2{2, 4, 9};
  EXPECT_EQ(s.size(), 8);
  EXPECT_EQ(s2.size(), 3);
  s.find(5);
  s.find(7);
  s.insert(7);
  EXPECT_EQ(s.size(), 9);
  EXPECT_EQ(s2.size(), 3);
  s.find(13);
  EXPECT_EQ(s.empty(), 0);
  EXPECT_EQ(s2.empty(), 0);
}

TEST(Queue, case1) {
  s21::queue<int> q;
  q.push(1);
  q.push(3);
  q.push(7);
  q.push(9);
  EXPECT_EQ(q.size(), 4);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 9);
}

TEST(Stack, case1) {
  s21::stack<int> st;
  st.push(4);
  EXPECT_EQ(st.top(), 4);
  st.push(8);
  st.push(11);
  s21::stack<int> st2(std::move(st));
  EXPECT_EQ(st2.size(), 3);
}

TEST(Stack, case2) {
  s21::stack<int> st{1, 2, 3, 4, 5, 6, 7};

  s21::stack<int> st2(st);

  st2.swap(st);

  s21::stack<int> st3;

  st3 = st2;
  EXPECT_EQ(st2.size(), st.size());
  EXPECT_EQ(st3.empty(), false);
}

TEST(vector_constructor, case1) {
  s21::vector<int> s21_vec_int;
  s21::vector<double> s21_vec_double;
  s21::vector<std::string> s21_vec_string;

  EXPECT_EQ(s21_vec_int.size(), 0U);
  EXPECT_EQ(s21_vec_int.capacity(), 0U);
  EXPECT_EQ(s21_vec_int.empty(), true);

  EXPECT_EQ(s21_vec_double.size(), 0U);
  EXPECT_EQ(s21_vec_double.capacity(), 0U);
  EXPECT_EQ(s21_vec_double.empty(), true);

  EXPECT_EQ(s21_vec_string.size(), 0U);
  EXPECT_EQ(s21_vec_string.capacity(), 0U);
  EXPECT_EQ(s21_vec_string.empty(), true);
}

TEST(vector_constructor, case2) {
  s21::vector<int> s21_vec_int(5);
  s21::vector<double> s21_vec_double(5);
  s21::vector<std::string> s21_vec_string(5);

  EXPECT_EQ(s21_vec_int.size(), 5U);
  EXPECT_EQ(s21_vec_int.capacity(), 5U);
  EXPECT_NE(&s21_vec_int.at(0), nullptr);

  EXPECT_EQ(s21_vec_double.size(), 5U);
  EXPECT_EQ(s21_vec_double.capacity(), 5U);
  EXPECT_NE(&s21_vec_double.at(0), nullptr);

  EXPECT_EQ(s21_vec_string.size(), 5U);
  EXPECT_EQ(s21_vec_string.capacity(), 5U);
  EXPECT_NE(&s21_vec_string.at(0), nullptr);
}

TEST(vector_constructor, case3) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  EXPECT_EQ(s21_vec_int.size(), 4U);
  EXPECT_EQ(s21_vec_int.capacity(), 4U);
  EXPECT_EQ(s21_vec_int[0], 1);
  EXPECT_EQ(s21_vec_int[1], 4);
  EXPECT_EQ(s21_vec_int[2], 8);
  EXPECT_EQ(s21_vec_int[3], 9);

  EXPECT_EQ(s21_vec_double.size(), 4U);
  EXPECT_EQ(s21_vec_double.capacity(), 4U);
  EXPECT_EQ(s21_vec_double[0], 1.4);
  EXPECT_EQ(s21_vec_double[1], 4.8);
  EXPECT_EQ(s21_vec_double[2], 8.9);
  EXPECT_EQ(s21_vec_double[3], 9.1);

  EXPECT_EQ(s21_vec_string.size(), 4U);
  EXPECT_EQ(s21_vec_string.capacity(), 4U);
  EXPECT_EQ(s21_vec_string[0], "Hello");
  EXPECT_EQ(s21_vec_string[1], ",");
  EXPECT_EQ(s21_vec_string[2], "world");
  EXPECT_EQ(s21_vec_string[3], "!");
}

TEST(vector_constructor, case4) {
  s21::vector<int> s21_vec_ref_int{1, 4, 8, 9};
  s21::vector<int> s21_vec_res_int(s21_vec_ref_int);

  s21::vector<double> s21_vec_ref_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<double> s21_vec_res_double(s21_vec_ref_double);

  s21::vector<std::string> s21_vec_ref_string{"Hello", ",", "world", "!"};
  s21::vector<std::string> s21_vec_res_string(s21_vec_ref_string);

  EXPECT_EQ(s21_vec_ref_int.size(), s21_vec_res_int.size());
  EXPECT_EQ(s21_vec_ref_int.capacity(), s21_vec_res_int.capacity());
  EXPECT_EQ(s21_vec_ref_int[0], s21_vec_res_int[0]);
  EXPECT_EQ(s21_vec_ref_int[1], s21_vec_res_int[1]);
  EXPECT_EQ(s21_vec_ref_int[2], s21_vec_res_int[2]);
  EXPECT_EQ(s21_vec_ref_int[3], s21_vec_res_int[3]);

  EXPECT_EQ(s21_vec_ref_double.size(), s21_vec_res_double.size());
  EXPECT_EQ(s21_vec_ref_double.capacity(), s21_vec_res_double.capacity());
  EXPECT_EQ(s21_vec_ref_double[0], s21_vec_res_double[0]);
  EXPECT_EQ(s21_vec_ref_double[1], s21_vec_res_double[1]);
  EXPECT_EQ(s21_vec_ref_double[2], s21_vec_res_double[2]);
  EXPECT_EQ(s21_vec_ref_double[3], s21_vec_res_double[3]);

  EXPECT_EQ(s21_vec_ref_string.size(), s21_vec_res_string.size());
  EXPECT_EQ(s21_vec_ref_string.capacity(), s21_vec_res_string.capacity());
  EXPECT_EQ(s21_vec_ref_string[0], s21_vec_res_string[0]);
  EXPECT_EQ(s21_vec_ref_string[1], s21_vec_res_string[1]);
  EXPECT_EQ(s21_vec_ref_string[2], s21_vec_res_string[2]);
  EXPECT_EQ(s21_vec_ref_string[3], s21_vec_res_string[3]);
}

TEST(vector_at, case1) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  EXPECT_EQ(s21_vec_int.at(0), 1);
  EXPECT_EQ(s21_vec_double.at(0), 1.4);
  EXPECT_EQ(s21_vec_string.at(0), "Hello");
}

TEST(vector_square_braces, case1) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  EXPECT_EQ(s21_vec_int[3], 9);
  EXPECT_EQ(s21_vec_double[0], 1.4);
  EXPECT_EQ(s21_vec_string[0], "Hello");
}

TEST(vector_front, case1) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  EXPECT_EQ(s21_vec_int.front(), 1);
  EXPECT_EQ(s21_vec_double.front(), 1.4);
  EXPECT_EQ(s21_vec_string.front(), "Hello");
}

TEST(vector_back, case1) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  EXPECT_EQ(s21_vec_int.back(), 9);
  EXPECT_EQ(s21_vec_double.back(), 9.1);
  EXPECT_EQ(s21_vec_string.back(), "!");
}

TEST(vector_data, case1) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  EXPECT_EQ(*(s21_vec_int.data()), s21_vec_int[0]);
  EXPECT_EQ(*(s21_vec_double.data()), s21_vec_double[0]);
  EXPECT_EQ(*(s21_vec_string.data()), s21_vec_string[0]);
}

TEST(vector_begin, case1) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  EXPECT_EQ(*s21_vec_int.begin(), s21_vec_int[0]);
  EXPECT_EQ(*s21_vec_double.begin(), s21_vec_double[0]);
  EXPECT_EQ(*s21_vec_string.begin(), s21_vec_string[0]);
}

TEST(vector_end, case1) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  EXPECT_EQ(s21_vec_int.end(), s21_vec_int.begin() + 4);
  EXPECT_EQ(s21_vec_double.end(), s21_vec_double.begin() + 4);
  EXPECT_EQ(s21_vec_string.end(), s21_vec_string.begin() + 4);
}

TEST(vector_reserve, case1) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  s21_vec_int.reserve(60);
  s21_vec_double.reserve(60);
  s21_vec_string.reserve(60);

  EXPECT_EQ(s21_vec_int.capacity(), 60U);
  EXPECT_EQ(s21_vec_double.capacity(), 60U);
  EXPECT_EQ(s21_vec_string.capacity(), 60U);
}

TEST(vector_reserve, case2) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  s21_vec_int.reserve(2);
  s21_vec_double.reserve(2);
  s21_vec_string.reserve(2);

  EXPECT_EQ(s21_vec_int.capacity(), 4U);
  EXPECT_EQ(s21_vec_double.capacity(), 4U);
  EXPECT_EQ(s21_vec_string.capacity(), 4U);
}
TEST(vector_capacity, case2) {
  s21::vector<int> s21_vec_int{};
  s21::vector<double> s21_vec_double{};
  s21::vector<std::string> s21_vec_string{};

  EXPECT_EQ(s21_vec_int.capacity(), 0U);
  EXPECT_EQ(s21_vec_double.capacity(), 0U);
  EXPECT_EQ(s21_vec_string.capacity(), 0U);
}

TEST(vector_shrink_to_fit, case1) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  s21_vec_int.reserve(20);
  s21_vec_double.reserve(20);
  s21_vec_string.reserve(20);

  s21_vec_int.shrink_to_fit();
  s21_vec_double.shrink_to_fit();
  s21_vec_string.shrink_to_fit();

  EXPECT_EQ(s21_vec_int.capacity(), 4U);
  EXPECT_EQ(s21_vec_double.capacity(), 4U);
  EXPECT_EQ(s21_vec_string.capacity(), 4U);
}

TEST(vector_shrink_to_fit, case2) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  s21_vec_int.shrink_to_fit();
  s21_vec_double.shrink_to_fit();
  s21_vec_string.shrink_to_fit();

  EXPECT_EQ(s21_vec_int.capacity(), 4U);
  EXPECT_EQ(s21_vec_double.capacity(), 4U);
  EXPECT_EQ(s21_vec_string.capacity(), 4U);
}

TEST(vector_push_back, case1) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};

  s21_vec_int.push_back(10);
  s21_vec_double.push_back(10.0);

  EXPECT_EQ(*(s21_vec_int.end() - 1), 10);
  EXPECT_EQ(*(s21_vec_double.end() - 1), 10.0);
}

TEST(vector_push_back, case2) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  s21_vec_int.reserve(20);
  s21_vec_double.reserve(20);
  s21_vec_string.reserve(20);

  s21_vec_int.push_back(10);
  s21_vec_double.push_back(10.0);
  s21_vec_string.push_back("!!");

  EXPECT_EQ(*(s21_vec_int.end() - 1), 10);
  EXPECT_EQ(*(s21_vec_double.end() - 1), 10.0);
  EXPECT_EQ(*(s21_vec_string.end() - 1), "!!");
}

TEST(vector_pop_back, case1) {
  s21::vector<int> s21_vec_int{1, 4, 8, 9};
  s21::vector<double> s21_vec_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<std::string> s21_vec_string{"Hello", ",", "world", "!"};

  s21_vec_int.pop_back();
  s21_vec_double.pop_back();
  s21_vec_string.pop_back();

  EXPECT_EQ(s21_vec_int.size(), 3U);
  EXPECT_EQ(s21_vec_int.capacity(), 4U);
  EXPECT_EQ(s21_vec_double.size(), 3U);
  EXPECT_EQ(s21_vec_double.capacity(), 4U);
  EXPECT_EQ(s21_vec_string.size(), 3U);
  EXPECT_EQ(s21_vec_string.capacity(), 4U);
}

TEST(vector_swap, case1) {
  s21::vector<int> s21_vec_ref_int{1, 4, 8, 9};
  s21::vector<int> s21_vec_res_int{};
  s21_vec_res_int.push_back(0);
  s21_vec_res_int.push_back(0);
  s21_vec_res_int.push_back(0);

  s21::vector<double> s21_vec_ref_double{1.4, 4.8, 8.9, 9.1};
  s21::vector<double> s21_vec_res_double{0.0, 0.0, 0.0};

  s21::vector<std::string> s21_vec_ref_string{"Hello", ",", "world", "!"};
  s21::vector<std::string> s21_vec_res_string{"", "", ""};

  s21_vec_ref_int.swap(s21_vec_res_int);
  s21_vec_ref_double.swap(s21_vec_res_double);
  s21_vec_ref_string.swap(s21_vec_res_string);

  EXPECT_EQ(s21_vec_res_int.size(), 4U);
  EXPECT_EQ(s21_vec_res_int.capacity(), 4U);
  EXPECT_EQ(s21_vec_res_int[2], 8);

  EXPECT_EQ(s21_vec_res_double.size(), 4U);
  EXPECT_EQ(s21_vec_res_double.capacity(), 4U);
  EXPECT_EQ(s21_vec_res_double[2], 8.9);

  EXPECT_EQ(s21_vec_res_string.size(), 4U);
  EXPECT_EQ(s21_vec_res_string.capacity(), 4U);
  EXPECT_EQ(s21_vec_res_string[2], "world");
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}