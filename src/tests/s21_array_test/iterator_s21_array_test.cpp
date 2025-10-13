#include <gtest/gtest.h>

#include "../../includes/s21_array.h"

TEST(ArrayIteratorTest, Dereference) {
  s21::s21_array<int, 1> v = {7};
  s21::s21_array<int, 1>::iterator it = v.begin();
  EXPECT_EQ(*it, 7);
}

TEST(ArrayIteratorTest, MemberAccess) {
  struct Point {
    int x, y;
  };
  s21::s21_array<Point, 2> v = {{1, 2}, {3, 4}};

  auto it = v.begin();
  EXPECT_EQ(it->x, 1);
  EXPECT_EQ(it->y, 2);
}

TEST(ArrayIteratorTest, Increment) {
  s21::s21_array<int, 3> v = {1, 2, 3};
  // auto вместо s21::s21_array<int>::iterator
  auto it = v.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  it++;
  EXPECT_EQ(*it, 3);
}

TEST(ArrayIteratorTest, Decrement) {
  s21::s21_array<int, 3> v = {1, 2, 3};
  auto it = v.end();
  --it;  // т.к. end() указывает ЗА последний элемент
  EXPECT_EQ(*it, 3);
  --it;
  EXPECT_EQ(*it, 2);
  it--;
  EXPECT_EQ(*it, 1);
}

TEST(ArrayIteratorTest, Arithmetic) {
  s21::s21_array<int, 5> v = {1, 2, 3, 4, 5};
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

TEST(ArrayIteratorTest, Dereference_1) {
  s21::s21_array<int, 3> v = {1, 2, 3};
  auto it = v.begin();
  EXPECT_EQ(it[0], 1);
  EXPECT_EQ(it[1], 2);
  EXPECT_EQ(it[2], 3);
}

TEST(ArrayIteratorTest, Comparison) {
  s21::s21_array<int, 3> v = {1, 2, 3};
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

TEST(ArrayIteratorTest, EmptyVector) {
  s21::s21_array<int, 0> v;
  EXPECT_TRUE(v.begin() == v.end());

  // Итераторы пустого вектора должны быть равны
  auto it1 = v.begin();
  auto it2 = v.end();
  EXPECT_EQ(it1, it2);
}

// TEST(ArrayIteratorTest, ConstIterator) {
//     const s21::s21_array<int> v = {1, 2, 3};
//     auto it = v.begin();  // Должен возвращать const_iterator

//     EXPECT_EQ(*it, 1);
//     // *it = 7;  // Должна быть ошибка компиляции - нельзя менять через
//     const_iterator
// }

TEST(ArrayIteratorTest, UsingTypeAliases) {
  s21::s21_array<int, 5> v = {1, 2, 3, 4, 5};

  // Forward iteration
  int sum = 0;

  for (int val : v) {
    sum += val;
  }
  EXPECT_EQ(sum, 15);
}

TEST(ArrayIteratorTest, UsingTypeAliases_1) {
  s21::s21_array<int, 5> v = {7, 4, 8, 1, 5};
  std::sort(v.begin(), v.end());
  auto it = v.begin();
  EXPECT_EQ(it[0], 1);
  EXPECT_EQ(it[1], 4);
  EXPECT_EQ(it[2], 5);
  EXPECT_EQ(it[3], 7);
  EXPECT_EQ(it[4], 8);
}

TEST(ArrayIteratorTest, UsingTypeAliasesIteratorCategory) {
  // Проверка что наш iterator - random access
  static_assert(
      std::is_same_v<std::iterator_traits<
                         s21::s21_array<int, 1>::iterator>::iterator_category,
                     std::random_access_iterator_tag>);
}