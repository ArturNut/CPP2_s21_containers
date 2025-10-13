#include <gtest/gtest.h>

#include "../../includes/s21_vector.h"

TEST(VectorConstIteratorTest, Dereference) {
  const s21::s21_vector<int> v = {7};
  s21::s21_vector<int>::const_iterator it = v.begin();
  EXPECT_EQ(*it, 7);
}

TEST(VectorConstIteratorTest, MemberAccess) {
  struct Point {
    int x, y;
  };
  const s21::s21_vector<Point> v = {{1, 2}, {3, 4}};

  auto it = v.begin();
  EXPECT_EQ(it->x, 1);
  EXPECT_EQ(it->y, 2);
}

TEST(VectorConstIteratorTest, Increment) {
  const s21::s21_vector<int> v = {1, 2, 3};
  // auto вместо s21::s21_vector<int>::iterator
  auto it = v.begin();
  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  it++;
  EXPECT_EQ(*it, 3);
}

TEST(VectorConstIteratorTest, Decrement) {
  const s21::s21_vector<int> v = {1, 2, 3};
  auto it = v.end();
  --it;  // т.к. end() указывает ЗА последний элемент
  EXPECT_EQ(*it, 3);
  --it;
  EXPECT_EQ(*it, 2);
  it--;
  EXPECT_EQ(*it, 1);
}

TEST(VectorConstIteratorTest, Arithmetic) {
  const s21::s21_vector<int> v = {1, 2, 3, 4, 5};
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

TEST(VectorConstIteratorTest, Dereference_1) {
  const s21::s21_vector<int> v = {1, 2, 3};
  auto it = v.begin();
  EXPECT_EQ(it[0], 1);
  EXPECT_EQ(it[1], 2);
  EXPECT_EQ(it[2], 3);
}

TEST(VectorConstIteratorTest, Comparison) {
  const s21::s21_vector<int> v = {1, 2, 3};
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

TEST(VectorConstIteratorTest, EmptyVector) {
  const s21::s21_vector<int> v;
  EXPECT_TRUE(v.begin() == v.end());

  // Итераторы пустого вектора должны быть равны
  auto it1 = v.begin();
  auto it2 = v.end();
  EXPECT_EQ(it1, it2);
}

// TEST(VectorConstIteratorTest, ConstIterator) {
//     const s21::s21_vector<int> v = {1, 2, 3};
//     auto it = v.begin();  // Должен возвращать const_iterator

//     EXPECT_EQ(*it, 1);
//     // *it = 42;  // Должна быть ошибка компиляции - нельзя менять через
//     const_iterator
// }

TEST(VectorConstIteratorTest, UsingTypeAliases) {
  const s21::s21_vector<int> v = {1, 2, 3, 4, 5};

  // Forward iteration
  int sum = 0;

  for (int val : v) {
    sum += val;
  }
  EXPECT_EQ(sum, 15);
}

TEST(VectorConstIteratorTest, UsingTypeAliasesIteratorCategory) {
  // Проверка что наш iterator - random access
  static_assert(std::is_same_v<std::iterator_traits<const s21::s21_vector<
                                   int>::iterator>::iterator_category,
                               std::random_access_iterator_tag>);
}