#include "../../includes/s21_vector.h"

#include <gtest/gtest.h>

TEST(VectorTest, DefaultConstructor) {
  s21::s21_vector<int> v;
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
  EXPECT_EQ(v.capacity(), 0);
}

TEST(VectorTest, SizeConstructor) {
  s21::s21_vector<int> v(7);
  EXPECT_EQ(v.size(), 7);
  EXPECT_GE(v.capacity(), 7);
  for (size_t i = 0; i < 7; ++i) {
    EXPECT_EQ(v[i], 0);
  }
}

TEST(VectorTest, SizeValueConstructor) {
  s21::s21_vector<int> v(7, 8);
  EXPECT_EQ(v.size(), 7);
  for (size_t i = 0; i < 7; ++i) {
    EXPECT_EQ(v[i], 8);
  }
}

TEST(VectorTest, CopyConstructor) {
  s21::s21_vector<int> v1 = {1, 2, 3};
  s21::s21_vector<int> v2 = v1;

  EXPECT_EQ(v1.size(), v2.size());
  for (size_t i = 0; i < v1.size(); ++i) {
    EXPECT_EQ(v1[i], v2[i]);
  }
  // Ensure deep copy
  v1[0] = 100;
  EXPECT_EQ(v2[0], 1);
}

TEST(VectorTest, MoveConstructor) {
  s21::s21_vector<int> v1 = {1, 2, 3};
  s21::s21_vector<int> v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 3);
  EXPECT_TRUE(v1.empty());      // Should be empty after move
  EXPECT_EQ(v1.capacity(), 0);  // Should be 0 after move
}

TEST(VectorTest, MoveConstructor_1) {
  s21::s21_vector<int> v1(7, 8);
  s21::s21_vector<int> v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 7);
  EXPECT_EQ(v2.capacity(), 7);
  EXPECT_FALSE(v2.empty());

  EXPECT_TRUE(v1.empty());      // Should be empty after move
  EXPECT_EQ(v1.capacity(), 0);  // Should be 0 after move
}

TEST(VectorTest, AccessToElements) {
  s21::s21_vector<int> v = {1, 2, 3, 4, 5};

  EXPECT_EQ(v.at(0), 1);
  EXPECT_EQ(v.at(1), 2);
  EXPECT_EQ(v.at(2), 3);
  EXPECT_EQ(v.at(3), 4);
  EXPECT_EQ(v.at(4), 5);

  const s21::s21_vector<int> v1 = {1, 2, 3, 4, 5};

  EXPECT_EQ(v1.at(0), 1);
  EXPECT_EQ(v1.at(1), 2);
  EXPECT_EQ(v1.at(2), 3);
  EXPECT_EQ(v1.at(3), 4);
  EXPECT_EQ(v1.at(4), 5);
}

TEST(VectorTest, ThrowsExceptionWhenAccessToElements) {
  s21::s21_vector<int> v = {1, 2, 3};

  EXPECT_NO_THROW(v.at(0));
  EXPECT_THROW(v.at(5), std::out_of_range);
  EXPECT_THROW(v.at(-1), std::out_of_range);

  const s21::s21_vector<int> v1 = {1, 2, 3};

  EXPECT_NO_THROW(v1.at(0));
  EXPECT_THROW(v1.at(5), std::out_of_range);
  EXPECT_THROW(v1.at(-1), std::out_of_range);
}

TEST(VectorTest, AccessConstructor) {
  s21::s21_vector<int> v = {1, 2, 3, 4, 5, 6, 7};

  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(v[3], 4);
  EXPECT_EQ(v[4], 5);

  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 7);
  EXPECT_EQ(v.data(), &v[0]);
}

TEST(VectorTest, AccessConstructorWhenConst) {
  const s21::s21_vector<int> v = {1, 2, 3, 4, 5, 6, 7};

  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(v[3], 4);
  EXPECT_EQ(v[4], 5);

  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 7);
  EXPECT_EQ(v.data(), &v[0]);
}

TEST(VectorTest, MaxSizeMethod) {
  const s21::s21_vector<int> v = {1, 2, 3, 4, 5, 6, 7};
  // std::cout << "max_size = " << v.max_size();
  EXPECT_EQ(v.max_size(), 4611686018427387903);
}

TEST(VectorTest, ShrinkToFitMethod) {
  s21::s21_vector<int> v(7, 8);

  v.pop_back();

  EXPECT_EQ(v.size(), 6);
  EXPECT_EQ(v.capacity(), 7);
  EXPECT_FALSE(v.empty());

  v.shrink_to_fit();

  EXPECT_EQ(v.size(), 6);
  EXPECT_EQ(v.capacity(), 6);
  EXPECT_FALSE(v.empty());
}

TEST(VectorTest, InsertManyBack) {
  s21::s21_vector<std::string> v;
  v.insert_many_back("hello");

  EXPECT_EQ(v.size(), 1);
  EXPECT_EQ(v[0], "hello");

  v.insert_many_back("A", "B", "C", "D", "E", "F");

  EXPECT_EQ(v.size(), 7);
  EXPECT_EQ(v[0], "hello");
  EXPECT_EQ(v[1], "A");
  EXPECT_EQ(v[2], "B");
  EXPECT_EQ(v[3], "C");
  EXPECT_EQ(v[4], "D");
  EXPECT_EQ(v[5], "E");
  EXPECT_EQ(v[6], "F");
}

TEST(VectorTest, InsertManyBackConstructor) {
  s21::s21_vector<std::string> v;

  v.insert_many_back(std::string(5, 'a'));
  EXPECT_EQ(v.size(), 1);
  EXPECT_EQ(v[0], "aaaaa");
}

TEST(VectorTest, PushBack) {
  s21::s21_vector<int> v;
  v.push_back(1);
  v.push_back(2);
  v.push_back(3);

  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
}

TEST(VectorTest, PopBack) {
  s21::s21_vector<int> v = {1, 2, 3};
  v.pop_back();

  EXPECT_EQ(v.size(), 2);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
}

TEST(VectorTest, Erase) {
  s21::s21_vector<int> v = {1, 2, 3, 4, 5};
  auto it = v.erase(v.begin() + 2);

  EXPECT_EQ(v.size(), 4);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 4);
  EXPECT_EQ(v[3], 5);
  EXPECT_EQ(*it, 4);
}

TEST(VectorTest, Clear) {
  s21::s21_vector<int> v = {1, 2, 3};
  v.clear();

  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
  EXPECT_GE(v.capacity(), 3);  // Capacity should remain
}

TEST(VectorTest, Reserve) {
  s21::s21_vector<int> v;
  v.reserve(100);

  EXPECT_EQ(v.size(), 0);
  EXPECT_GE(v.capacity(), 100);
}

TEST(VectorTest, AssignmentOperator) {
  s21::s21_vector<int> v1 = {1, 2, 3};
  s21::s21_vector<int> v2;
  v2 = v1;

  EXPECT_EQ(v1.size(), v2.size());
  for (size_t i = 0; i < v1.size(); ++i) {
    EXPECT_EQ(v1[i], v2[i]);
  }
}

TEST(VectorTest, ExceptionSafety) {
  struct ThrowOnCopy {
    ThrowOnCopy() = default;
    ThrowOnCopy(const ThrowOnCopy&) { throw std::runtime_error("Copy failed"); }
  };

  s21::s21_vector<ThrowOnCopy> v;
  v.insert_many_back();  // First element ok

  EXPECT_THROW(v.insert_many_back(ThrowOnCopy{}), std::runtime_error);
  EXPECT_EQ(v.size(), 0);  // Should remain unchanged
}

TEST(VectorTest, DifferentTypes) {
  // Test with primitive types
  s21::s21_vector<double> v1 = {1.1, 2.2, 3.3};
  EXPECT_DOUBLE_EQ(v1[0], 1.1);

  // Test with strings
  s21::s21_vector<std::string> v2 = {"hello", "world"};
  EXPECT_EQ(v2[0], "hello");
  EXPECT_EQ(v2[1], "world");

  // Test with custom struct
  struct Point {
    int x, y;
  };
  s21::s21_vector<Point> v3 = {{1, 2}, {3, 4}};
  EXPECT_EQ(v3[0].x, 1);
  EXPECT_EQ(v3[0].y, 2);
}

TEST(VectorTest, ReserveReducesReallocations) {
  s21::s21_vector<int> v;
  v.reserve(1000);

  size_t initial_capacity = v.capacity();
  for (int i = 0; i < 1000; ++i) {
    v.push_back(i);
  }

  // Capacity should not change during insertion
  EXPECT_EQ(v.capacity(), initial_capacity);
}