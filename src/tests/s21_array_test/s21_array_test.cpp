#include "../../includes/s21_array.h"

#include <gtest/gtest.h>

TEST(ArrayTest, DefaultConstructorInt) {
  s21::s21_array<int, 7> v;

  for (size_t i = 0; i < 7; i++) {
    EXPECT_EQ(v[i], 0);
  }
}

TEST(ArrayTest, DefaultConstructorDouble) {
  s21::s21_array<double, 7> v;

  for (size_t i = 0; i < 7; i++) {
    EXPECT_EQ(v[i], 0.0);
  }
}

TEST(ArrayTest, ConstructorInitList) {
  s21::s21_array<int, 8> v = {0, 1, 2, 3, 4, 5, 6, 7};

  for (size_t i = 0; i < 8; i++) {
    EXPECT_EQ(v[i], i);
  }
}

TEST(ArrayTest, ConstructorInitList_1) {
  s21::s21_array<int, 8> v{0, 1, 2, 3, 4, 5, 6, 7};

  for (size_t i = 0; i < 8; i++) {
    EXPECT_EQ(v[i], i);
  }
}

TEST(ArrayTest, ConstructorInitListWhenOutOfRange) {
  try {
    s21::s21_array<int, 4> v = {0, 1, 2, 3, 4, 5, 6, 7};
    FAIL() << "Expected std::out_of_range";
  } catch (const std::out_of_range& e) {
    EXPECT_STREQ(e.what(), "Too many elements in initializer list");
  }
}

TEST(ArrayTest, ConstructorInitListWhenNMoreThanSize) {
  s21::s21_array<int, 7> v = {0, 1, 2, 3, 4};

  size_t i = 0;

  for (; i < 5; i++) {
    EXPECT_EQ(v[i], i);
  }

  for (; i < 7; i++) {
    EXPECT_EQ(v[i], 0);
  }
}

TEST(ArrayTest, CopyConstructor) {
  s21::s21_array<int, 3> v1 = {1, 2, 3};
  s21::s21_array<int, 3> v2 = v1;

  for (size_t i = 0; i < 3; ++i) {
    EXPECT_EQ(v1[i], v2[i]);
  }
  // Ensure deep copy
  v1[0] = 100;
  EXPECT_EQ(v2[0], 1);
}

TEST(ArrayTest, MoveConstructor) {
  s21::s21_array<int, 8> v1 = {0, 1, 2, 3, 4, 5, 6, 7};
  s21::s21_array<int, 8> v2 = std::move(v1);

  for (size_t i = 0; i < 8; ++i) {
    EXPECT_EQ(v2[i], i);
  }
}

TEST(ArrayTest, OperatorCopy) {
  s21::s21_array<int, 4> v1 = {0, 1, 2, 3};
  s21::s21_array<int, 4> v2 = {4, 5, 6, 7};
  v2 = v1;

  for (size_t i = 0; i < 4; ++i) {
    EXPECT_EQ(v2[i], i);
  }
}

TEST(ArrayTest, OperatorMove) {
  s21::s21_array<int, 4> v1 = {0, 1, 2, 3};
  s21::s21_array<int, 4> v2 = {4, 5, 6, 7};
  v2 = std::move(v1);

  for (size_t i = 0; i < 4; ++i) {
    EXPECT_EQ(v2[i], i);
  }
}

TEST(ArrayTest, OperatorInitList) {
  s21::s21_array<int, 4> v2 = {5, 6, 7, 8};
  v2 = {0, 1, 2, 3};

  for (size_t i = 0; i < 4; ++i) {
    EXPECT_EQ(v2[i], i);
  }
}

TEST(ArrayTest, AccessToElements) {
  s21::s21_array<int, 5> v = {1, 2, 3, 4, 5};

  EXPECT_EQ(v.at(0), 1);
  EXPECT_EQ(v.at(1), 2);
  EXPECT_EQ(v.at(2), 3);
  EXPECT_EQ(v.at(3), 4);
  EXPECT_EQ(v.at(4), 5);

  const s21::s21_array<int, 5> v1 = {1, 2, 3, 4, 5};

  EXPECT_EQ(v1.at(0), 1);
  EXPECT_EQ(v1.at(1), 2);
  EXPECT_EQ(v1.at(2), 3);
  EXPECT_EQ(v1.at(3), 4);
  EXPECT_EQ(v1.at(4), 5);
}

TEST(ArrayTest, ThrowsExceptionWhenAccessToElements) {
  s21::s21_array<int, 3> v = {1, 2, 3};

  EXPECT_NO_THROW(v.at(0));
  EXPECT_THROW(v.at(5), std::out_of_range);
  EXPECT_THROW(v.at(-1), std::out_of_range);

  const s21::s21_array<int, 3> v1 = {1, 2, 3};

  EXPECT_NO_THROW(v1.at(0));
  EXPECT_THROW(v1.at(5), std::out_of_range);
  EXPECT_THROW(v1.at(-1), std::out_of_range);
}

TEST(ArrayTest, AccessConstructor) {
  s21::s21_array<int, 8> v = {0, 1, 2, 3, 4, 5, 6, 7};

  for (size_t i = 0; i < 8; ++i) {
    EXPECT_EQ(v[i], i);
  }

  EXPECT_EQ(v.front(), 0);
  EXPECT_EQ(v.back(), 7);
  EXPECT_EQ(*(v.data()), 0);
}

TEST(ArrayTest, AccessConstructorWhenConst) {
  const s21::s21_array<int, 8> v = {0, 1, 2, 3, 4, 5, 6, 7};

  for (size_t i = 0; i < 8; ++i) {
    EXPECT_EQ(v[i], i);
  }

  EXPECT_EQ(v.front(), 0);
  EXPECT_EQ(v.back(), 7);
  EXPECT_EQ(*(v.data()), 0);
}

TEST(ArrayTest, EmptyAndSize) {
  s21::s21_array<int, 8> v;

  EXPECT_FALSE(v.empty());
  EXPECT_EQ(v.size(), 8);

  v = {0, 1, 2, 3, 4, 5, 6, 7};

  EXPECT_FALSE(v.empty());
  EXPECT_EQ(v.size(), 8);
}

TEST(ArrayTest, EmptyAndSizeWhenZero) {
  s21::s21_array<int, 0> v;

  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
}

TEST(ArrayTest, MaxSizeMethod) {
  const s21::s21_array<int, 7> v = {1, 2, 3, 4, 5, 6, 7};
  // std::cout << "max_size = " << v.max_size();
  EXPECT_EQ(v.max_size(), 4611686018427387903);
}

TEST(ArrayTest, ExceptionSafety) {
  struct ThrowOnCopy {
    ThrowOnCopy() = default;

    ThrowOnCopy(const ThrowOnCopy&) { throw std::runtime_error("Copy failed"); }

    ThrowOnCopy& operator=(const ThrowOnCopy&) {
      throw std::runtime_error("Assignment failed");
    }

    ~ThrowOnCopy() = default;
  };

  try {
    s21::s21_array<ThrowOnCopy, 1> v;
  } catch (const std::runtime_error& e) {
    EXPECT_STREQ(e.what(), "Copy failed");
  }

  try {
    s21::s21_array<ThrowOnCopy, 1> v = {ThrowOnCopy()};
  } catch (const std::runtime_error& e) {
    EXPECT_STREQ(e.what(), "Assignment failed");
  }
}

TEST(ArrayTest, DifferentTypes) {
  // Test with primitive types
  s21::s21_array<double, 3> v1 = {1.1, 2.2, 3.3};
  EXPECT_DOUBLE_EQ(v1[0], 1.1);

  // Test with strings
  s21::s21_array<std::string, 2> v2 = {"hello", "world"};
  EXPECT_EQ(v2[0], "hello");
  EXPECT_EQ(v2[1], "world");

  // Test with custom struct
  struct Point {
    int x, y;
  };
  s21::s21_array<Point, 2> v3 = {{1, 2}, {3, 4}};
  EXPECT_EQ(v3[0].x, 1);
  EXPECT_EQ(v3[0].y, 2);
}

TEST(ArrayTest, Swap) {
  s21::s21_array<int, 3> v1 = {1, 2, 3};
  s21::s21_array<int, 3> v2;
  v2.swap(v1);

  EXPECT_EQ(v1.size(), 3);
  EXPECT_EQ(v2.size(), 3);
  EXPECT_FALSE(v1.empty());
  EXPECT_FALSE(v2.empty());

  EXPECT_EQ(v1.front(), 0);
  EXPECT_EQ(v1.back(), 0);
  EXPECT_EQ(v2.front(), 1);
  EXPECT_EQ(v2.back(), 3);
}

TEST(ArrayTest, Swap_1) {
  s21::s21_array<int, 3> v1 = {1, 2, 3};
  s21::s21_array<int, 3> v2 = {4, 5, 6};
  v2.swap(v1);

  EXPECT_EQ(v1.size(), 3);
  EXPECT_EQ(v2.size(), 3);
  EXPECT_FALSE(v1.empty());
  EXPECT_FALSE(v2.empty());

  EXPECT_EQ(v1[0], 4);
  EXPECT_EQ(v1[1], 5);
  EXPECT_EQ(v1[2], 6);
  EXPECT_EQ(v2[0], 1);
  EXPECT_EQ(v2[1], 2);
  EXPECT_EQ(v2[2], 3);
}

TEST(ArrayTest, SwapStr) {
  s21::s21_array<std::string, 2> arr1 = {"hello", "world"};
  s21::s21_array<std::string, 2> arr2 = {"foo", "bar"};

  EXPECT_NO_THROW(arr1.swap(arr2));

  EXPECT_EQ(arr1[0], "foo");
  EXPECT_EQ(arr1[1], "bar");
  EXPECT_EQ(arr2[0], "hello");
  EXPECT_EQ(arr2[1], "world");
}

TEST(ArrayTest, SwapWhenPointerNotChange) {
  s21::s21_array<int, 3> arr1 = {1, 2, 3};
  s21::s21_array<int, 3> arr2 = {4, 5, 6};

  auto* arr1_original_data = &arr1[0];
  auto* arr2_original_data = &arr2[0];

  arr1.swap(arr2);

  EXPECT_EQ(&arr1[0], arr1_original_data);
  EXPECT_EQ(&arr2[0], arr2_original_data);
}