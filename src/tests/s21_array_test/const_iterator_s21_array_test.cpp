#include <gtest/gtest.h>

#include "../../includes/s21_array.h"

TEST(ArrayConstIteratorTest, Dereference) {
  const s21::s21_array<int, 1> v = {7};
  const s21::s21_array<int, 1>::const_iterator it = v.begin();
  EXPECT_EQ(*it, 7);
}

TEST(ArrayConstIteratorTest, MemberAccess) {
  struct Point {
    int x, y;
  };
  const s21::s21_array<Point, 2> v = {{1, 2}, {3, 4}};

  auto it = v.begin();
  EXPECT_EQ(it->x, 1);
  EXPECT_EQ(it->y, 2);
}

TEST(ArrayConstIteratorTest, Increment) {
  const s21::s21_array<int, 3> v = {1, 2, 3};
  // auto вместо const s21::s21_array<int>::const_iterator
  auto it = v.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  it++;
  EXPECT_EQ(*it, 3);
}

TEST(ArrayConstIteratorTest, Decrement) {
  const s21::s21_array<int, 3> v = {1, 2, 3};
  auto it = v.end();
  --it;  // т.к. end() указывает ЗА последний элемент
  EXPECT_EQ(*it, 3);
  --it;
  EXPECT_EQ(*it, 2);
  it--;
  EXPECT_EQ(*it, 1);
}

TEST(ArrayConstIteratorTest, Arithmetic) {
  const s21::s21_array<int, 5> v = {1, 2, 3, 4, 5};
  auto it = v.begin();

  EXPECT_EQ(*(it + 2), 3);
  EXPECT_EQ(*(2 + it), 3);  // Проверка friend оператора
  EXPECT_EQ(*(it += 2), 3);

  auto it2 = v.end();
  --it2;  // т.к. end() указывает ЗА последний элемент
  EXPECT_EQ(*(it2 - 2), 3);
  EXPECT_EQ(it2 - it, 2);
  EXPECT_EQ(*(it2 -= 2), 3);
}

TEST(ArrayConstIteratorTest, Dereference_1) {
  const s21::s21_array<int, 3> v = {1, 2, 3};
  auto it = v.begin();
  EXPECT_EQ(it[0], 1);
  EXPECT_EQ(it[1], 2);
  EXPECT_EQ(it[2], 3);
}

TEST(ArrayConstIteratorTest, Comparison) {
  const s21::s21_array<int, 3> v = {1, 2, 3};
  auto it1 = v.begin();
  auto it2 = v.begin();

  EXPECT_TRUE(it1 == it2);
  EXPECT_TRUE(it1 >= it2);
  EXPECT_TRUE(it1 <= it2);
  ++it1;
  EXPECT_TRUE(it1 != it2);
  EXPECT_TRUE(it1 > it2);
  EXPECT_TRUE(it2 < it1);
}

TEST(ArrayConstIteratorTest, EmptyVector) {
  const s21::s21_array<int, 0> v;
  EXPECT_TRUE(v.begin() == v.end());

  // Итераторы пустого вектора должны быть равны
  auto it1 = v.begin();
  auto it2 = v.end();
  EXPECT_EQ(it1, it2);
}

// TEST(ArrayConstIteratorTest, ConstIterator) {
//     const s21::s21_array<int> v = {1, 2, 3};
//     auto it = v.begin();  // Должен возвращать const_iterator

//     EXPECT_EQ(*it, 1);
//     // *it = 7;  // Должна быть ошибка компиляции - нельзя менять через
//     const_iterator
// }

TEST(ArrayConstIteratorTest, UsingTypeAliases) {
  const s21::s21_array<int, 5> v = {1, 2, 3, 4, 5};

  // Forward iteration
  int sum = 0;

  for (int val : v) {
    sum += val;
  }
  EXPECT_EQ(sum, 15);
}

TEST(ArrayConstIteratorTest, UsingTypeAliasesIteratorCategory) {
  // Проверка что наш const_iterator - random access
  static_assert(std::is_same_v<std::iterator_traits<const s21::s21_array<
                                   int, 1>::const_iterator>::iterator_category,
                               std::random_access_iterator_tag>);
}