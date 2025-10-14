#include <gtest/gtest.h>

#include "../../includes/s21_list.h"

TEST(ListConstIteratorTest, Dereference) {
  const s21::list<int> v = {42};
  s21::list<int>::const_iterator it = v.begin();
  EXPECT_EQ(*it, 42);
}

TEST(ListConstIteratorTest, MemberAccess) {
  struct Point {
    int x, y;
  };
  const s21::list<Point> v = {{1, 2}, {3, 4}};

  auto it = v.begin();
  EXPECT_EQ(it->x, 1);
  EXPECT_EQ(it->y, 2);
}

TEST(ListConstIteratorTest, Increment) {
  const s21::list<int> v = {1, 2, 3};
  // auto вместо s21::list<int>::iterator
  auto it = v.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  it++;
  EXPECT_EQ(*it, 3);
}

TEST(ListConstIteratorTest, Decrement) {
  const s21::list<int> v = {1, 2, 3};
  auto it = v.end();
  --it;  // т.к. end() указывает ЗА последний элемент
  EXPECT_EQ(*it, 3);
  --it;
  EXPECT_EQ(*it, 2);
  it--;
  EXPECT_EQ(*it, 1);
}

TEST(ListConstIteratorTest, EmptyVector) {
  const s21::list<int> v;
  EXPECT_TRUE(v.begin() == v.end());

  // Итераторы пустого вектора должны быть равны
  auto it1 = v.begin();
  auto it2 = v.end();
  EXPECT_EQ(it1, it2);
}

TEST(ListConstIteratorTest, UsingTypeAliases) {
  const s21::list<int> v = {1, 2, 3, 4, 5};

  // Forward iteration
  int sum = 0;

  for (int val : v) {
    sum += val;
  }
  EXPECT_EQ(sum, 15);
}

TEST(ListConstIteratorTest, UsingTypeAliasesIteratorCategory) {
  // Проверка что наш iterator - bidirectional
  static_assert(std::is_same_v<std::iterator_traits<const s21::list<
                                   int>::const_iterator>::iterator_category,
                               std::bidirectional_iterator_tag>);
}