#include <gtest/gtest.h>

#include "../../includes/s21_vector.h"

TEST(VecorAssignmentOperatorsTest, MoveAssignmentOperator) {
  s21::s21_vector<int> v1 = {1, 2, 3, 4, 5};
  s21::s21_vector<int> v2;

  v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 5);
  EXPECT_EQ(v2[0], 1);
  EXPECT_EQ(v2[1], 2);
  EXPECT_EQ(v2[2], 3);
  EXPECT_EQ(v2[3], 4);
  EXPECT_EQ(v2[4], 5);

  EXPECT_EQ(v1.size(), 0);
  EXPECT_EQ(v1.capacity(), 0);
  EXPECT_EQ(v1.data(), nullptr);
}

TEST(VecorAssignmentOperatorsTest, MoveAssignmentToNonEmpty) {
  s21::s21_vector<int> v1 = {1, 2, 3};
  s21::s21_vector<int> v2 = {4, 5, 6, 7, 8};

  v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 3);
  EXPECT_EQ(v2[0], 1);
  EXPECT_EQ(v2[1], 2);
  EXPECT_EQ(v2[2], 3);

  EXPECT_EQ(v1.size(), 0);
  EXPECT_EQ(v1.capacity(), 0);
  EXPECT_EQ(v1.data(), nullptr);
}

TEST(VecorAssignmentOperatorsTest, MoveAssignmentFromEmpty) {
  s21::s21_vector<int> v1;
  s21::s21_vector<int> v2 = {1, 2, 3};

  v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 0);
  EXPECT_EQ(v2.capacity(), 0);
  EXPECT_EQ(v2.data(), nullptr);

  EXPECT_EQ(v1.size(), 0);
  EXPECT_EQ(v1.capacity(), 0);
  EXPECT_EQ(v1.data(), nullptr);
}

TEST(VecorAssignmentOperatorsTest, MoveAssignmentWithStrings) {
  s21::s21_vector<std::string> v1 = {"hello", "world", "test"};
  s21::s21_vector<std::string> v2;

  v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 3);
  EXPECT_EQ(v2[0], "hello");
  EXPECT_EQ(v2[1], "world");
  EXPECT_EQ(v2[2], "test");

  EXPECT_EQ(v1.size(), 0);
  EXPECT_TRUE(v1.empty());
}

TEST(VecorAssignmentOperatorsTest, InitializerListAssignment) {
  s21::s21_vector<int> v = {1, 2, 3};

  v = {4, 5, 6, 7, 8};

  EXPECT_EQ(v.size(), 5);
  EXPECT_EQ(v[0], 4);
  EXPECT_EQ(v[1], 5);
  EXPECT_EQ(v[2], 6);
  EXPECT_EQ(v[3], 7);
  EXPECT_EQ(v[4], 8);
}

TEST(VecorAssignmentOperatorsTest, InitializerListAssignmentToEmpty) {
  s21::s21_vector<int> v;

  v = {1, 2, 3, 4, 5};

  EXPECT_EQ(v.size(), 5);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
  EXPECT_EQ(v[3], 4);
  EXPECT_EQ(v[4], 5);
}

TEST(VecorAssignmentOperatorsTest, InitializerListAssignmentFromEmpty) {
  s21::s21_vector<int> v = {1, 2, 3};

  v = {};

  EXPECT_EQ(v.size(), 0);
  EXPECT_TRUE(v.empty());
}

TEST(VecorAssignmentOperatorsTest, InitializerListAssignmentWithStrings) {
  s21::s21_vector<std::string> v = {"old"};

  v = {"hello", "world", "test"};

  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v[0], "hello");
  EXPECT_EQ(v[1], "world");
  EXPECT_EQ(v[2], "test");
}

TEST(VecorAssignmentOperatorsTest, ChainedMoveAssignment) {
  s21::s21_vector<int> v1 = {1, 2, 3};
  s21::s21_vector<int> v2;
  s21::s21_vector<int> v3;

  v3 = v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 3);
  EXPECT_EQ(v2[0], 1);
  EXPECT_EQ(v2[1], 2);
  EXPECT_EQ(v2[2], 3);

  EXPECT_EQ(v3.size(), 3);
  EXPECT_EQ(v3[0], 1);
  EXPECT_EQ(v3[1], 2);
  EXPECT_EQ(v3[2], 3);

  EXPECT_EQ(v1.size(), 0);
}

TEST(VecorAssignmentOperatorsTest, ChainedInitializerListAssignment) {
  s21::s21_vector<int> v1;
  s21::s21_vector<int> v2;

  v1 = v2 = {1, 2, 3, 4, 5};

  EXPECT_EQ(v1.size(), 5);
  EXPECT_EQ(v1[0], 1);
  EXPECT_EQ(v1[1], 2);
  EXPECT_EQ(v1[2], 3);
  EXPECT_EQ(v1[3], 4);
  EXPECT_EQ(v1[4], 5);

  EXPECT_EQ(v2.size(), 5);
  EXPECT_EQ(v2[0], 1);
  EXPECT_EQ(v2[1], 2);
  EXPECT_EQ(v2[2], 3);
  EXPECT_EQ(v2[3], 4);
  EXPECT_EQ(v2[4], 5);
}

TEST(VecorAssignmentOperatorsTest, NoexceptProperty) {
  // Эмулирует вызов vector<int>& = vector<int>&&
  // static_assert - проверка на этапе компиляции
  static_assert(noexcept(std::declval<s21::s21_vector<int>&>() =
                             std::declval<s21::s21_vector<int>&&>()),
                "Move assignment should be noexcept");
}

TEST(VecorAssignmentOperatorsTest, MemoryManagement) {
  s21::s21_vector<int> v1 = {1, 2, 3, 4, 5};
  void* original_data = v1.data();

  s21::s21_vector<int> v2;
  v2 = std::move(v1);

  EXPECT_EQ(v2.data(), original_data);
  EXPECT_EQ(v1.data(), nullptr);

  EXPECT_EQ(v1.size(), 0);
  EXPECT_EQ(v1.capacity(), 0);
}

TEST(VecorAssignmentOperatorsTest, ExceptionSafetyInitializerList) {
  struct ThrowOnCopy {
    ThrowOnCopy() = default;
    ThrowOnCopy(const ThrowOnCopy&) { throw std::runtime_error("Copy failed"); }
  };

  s21::s21_vector<ThrowOnCopy> v;
  v.insert_many_back();
  EXPECT_EQ(v.size(), 0);

  EXPECT_THROW(v.push_back(ThrowOnCopy{}), std::runtime_error);

  EXPECT_EQ(v.size(), 0);
}

TEST(VecorAssignmentOperatorsTest, ExceptionSafetyInitializerList_1) {
  struct ThrowOnCopy {
    ThrowOnCopy() = default;
    ThrowOnCopy(const ThrowOnCopy&) { throw std::runtime_error("Copy failed"); }
  };

  s21::s21_vector<ThrowOnCopy> v;
  v.insert_many_back();
  EXPECT_EQ(v.size(), 0);

  EXPECT_THROW((v = {ThrowOnCopy(), ThrowOnCopy()}), std::runtime_error);

  EXPECT_EQ(v.size(), 0);
}