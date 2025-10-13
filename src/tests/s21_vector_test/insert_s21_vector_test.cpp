#include <gtest/gtest.h>

#include "../../includes/s21_vector.h"

TEST(VectorInsertTest, InsertLvalueAtBeginning) {
  s21::s21_vector<int> v = {2, 3, 4};
  int value = 1;

  auto it = v.insert(v.begin(), value);

  EXPECT_EQ(v.size(), 4);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(v[3], 4);
  EXPECT_EQ(*it, 1);
  EXPECT_EQ(it, v.begin());
}

TEST(VectorInsertTest, InsertRvalueAtBeginning) {
  s21::s21_vector<std::string> v = {"world", "!"};

  auto it = v.insert(v.begin(), "hello");

  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v[0], "hello");
  EXPECT_EQ(v[1], "world");
  EXPECT_EQ(v[2], "!");
  EXPECT_EQ(*it, "hello");
}

TEST(VectorInsertTest, InsertLvalueInMiddle) {
  s21::s21_vector<int> v = {1, 3, 4};
  int value = 2;

  auto it = v.insert(v.begin() + 1, value);

  EXPECT_EQ(v.size(), 4);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(v[3], 4);
  EXPECT_EQ(*it, 2);
}

TEST(VectorInsertTest, InsertRvalueInMiddle) {
  s21::s21_vector<std::string> v = {"hello", "!"};

  auto it = v.insert(v.begin() + 1, "world");

  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v[0], "hello");
  EXPECT_EQ(v[1], "world");
  EXPECT_EQ(v[2], "!");
  EXPECT_EQ(*it, "world");
}

TEST(VectorInsertTest, InsertLvalueAtEnd) {
  s21::s21_vector<int> v = {1, 2, 3};
  int value = 4;

  auto it = v.insert(v.end(), value);

  EXPECT_EQ(v.size(), 4);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(v[3], 4);
  EXPECT_EQ(*it, 4);
  EXPECT_EQ(it, v.end() - 1);
}

TEST(VectorInsertTest, InsertRvalueAtEnd) {
  s21::s21_vector<std::string> v = {"hello", "world"};

  auto it = v.insert(v.end(), "!");

  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v[0], "hello");
  EXPECT_EQ(v[1], "world");
  EXPECT_EQ(v[2], "!");
  EXPECT_EQ(*it, "!");
}

TEST(VectorInsertTest, InsertIntoEmptyVector) {
  s21::s21_vector<int> v;
  int value = 42;

  auto it = v.insert(v.begin(), value);

  EXPECT_EQ(v.size(), 1);
  EXPECT_EQ(v[0], 42);
  EXPECT_EQ(*it, 42);
  EXPECT_EQ(it, v.begin());
}

TEST(VectorInsertTest, MoveSemantics) {
  s21::s21_vector<std::string> v = {"hello"};
  std::string str = "world";

  // Test that move semantics work (original string should be moved from)
  auto it = v.insert(v.end(), std::move(str));

  EXPECT_EQ(v.size(), 2);
  EXPECT_EQ(v[0], "hello");
  EXPECT_EQ(v[1], "world");
  EXPECT_EQ(*it, "world");
  EXPECT_TRUE(str.empty());  // String was moved from
}

TEST(VectorInsertTest, MultipleInsertions) {
  s21::s21_vector<int> v = {1, 5};
  // не сохраняю итераторы так как после вставки не валидны
  v.insert(v.begin() + 1, 2);
  v.insert(v.begin() + 2, 3);
  auto it3 = v.insert(v.begin() + 3, 4);

  EXPECT_EQ(v.size(), 5);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(v[3], 4);
  EXPECT_EQ(v[4], 5);
  EXPECT_EQ(*it3, 4);
}

TEST(VectorInsertTest, InsertWithReallocation) {
  s21::s21_vector<int> v;
  v.reserve(2);
  v.push_back(1);
  v.push_back(3);

  // This should trigger reallocation
  auto it = v.insert(v.begin() + 1, 2);

  EXPECT_EQ(v.size(), 3);
  EXPECT_GE(v.capacity(), 3);  // Capacity should be increased
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(*it, 2);
}

TEST(VectorInsertTest, ReturnValuePointsToInsertedElement) {
  s21::s21_vector<int> v = {1, 3, 4};

  auto it = v.insert(v.begin() + 1, 2);

  EXPECT_EQ(*it, 2);
  // Modify through returned iterator
  *it = 42;
  EXPECT_EQ(v[1], 42);
}

TEST(VectorInsertTest, ConstIteratorUsage) {
  s21::s21_vector<int> v = {1, 3, 4};
  const auto& const_v = v;

  auto it = v.insert(const_v.begin() + 1, 2);

  EXPECT_EQ(v.size(), 4);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(*it, 2);
}

TEST(VectorInsertTest, ExceptionSafety) {
  struct ThrowOnCopy {
    ThrowOnCopy() = default;
    ThrowOnCopy(const ThrowOnCopy&) { throw std::runtime_error("Copy failed"); }
  };

  s21::s21_vector<ThrowOnCopy> v;
  v.insert_many_back();  // One element

  ThrowOnCopy value;
  EXPECT_THROW(v.insert(v.begin(), value), std::runtime_error);

  // Vector should remain unchanged
  EXPECT_EQ(v.size(), 0);
}