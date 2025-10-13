#include <gtest/gtest.h>

#include "../../includes/s21_list.h"

TEST(ListIteratorTest, Dereference) {
  s21_list<int> v = {42};
  s21_list<int>::iterator it = v.begin();
  EXPECT_EQ(*it, 42);
}

TEST(ListIteratorTest, MemberAccess) {
  struct Point {
    int x, y;
  };
  s21_list<Point> v = {{1, 2}, {3, 4}};

  auto it = v.begin();
  EXPECT_EQ(it->x, 1);
  EXPECT_EQ(it->y, 2);
}

TEST(ListIteratorTest, Increment) {
  s21_list<int> v = {1, 2, 3};
  // auto вместо s21_list<int>::iterator
  auto it = v.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  it++;
  EXPECT_EQ(*it, 3);
}

TEST(ListIteratorTest, Decrement) {
  s21_list<int> v = {1, 2, 3};
  auto it = v.end();
  --it;  // т.к. end() указывает ЗА последний элемент
  EXPECT_EQ(*it, 3);
  --it;
  EXPECT_EQ(*it, 2);
  it--;
  EXPECT_EQ(*it, 1);
}

TEST(ListIteratorTest, Comparison) {
  s21_list<int> v = {1, 2, 3};
  auto it1 = v.begin();
  auto it2 = v.begin();

  EXPECT_TRUE(it1 == it2);
  ++it1;
  EXPECT_TRUE(it1 != it2);
}

TEST(ListIteratorTest, EmptyVector) {
  s21_list<int> v;
  EXPECT_TRUE(v.begin() == v.end());

  // Итераторы пустого вектора должны быть равны
  auto it1 = v.begin();
  auto it2 = v.end();
  EXPECT_EQ(it1, it2);
}

TEST(ListIteratorTest, UsingTypeAliases) {
  s21_list<int> v = {1, 2, 3, 4, 5};

  // Forward iteration
  int sum = 0;

  for (int val : v) {
    sum += val;
  }
  EXPECT_EQ(sum, 15);
}

TEST(ListIteratorTest, UsingTypeAliasesIteratorCategory) {
  // Проверка что наш iterator - bidirectional
  static_assert(
      std::is_same_v<
          std::iterator_traits<s21_list<int>::iterator>::iterator_category,
          std::bidirectional_iterator_tag>);
}