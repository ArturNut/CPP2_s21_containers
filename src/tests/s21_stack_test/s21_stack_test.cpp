#include "../../includes/s21_stack.h"

#include <gtest/gtest.h>

TEST(StackTest, DefaultConstructor) {
  s21::stack<int> v;
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
}

TEST(StackTest, ConstructorInitList) {
  s21::stack<int> v1 = {1, 2, 3};

  EXPECT_EQ(v1.size(), 3);
  EXPECT_EQ(v1.top(), 3);
  EXPECT_FALSE(v1.empty());
}

TEST(StackTest, CopyConstructor) {
  s21::stack<int> v1 = {1, 2, 3};
  s21::stack<int> v2 = v1;

  EXPECT_EQ(v1.size(), v2.size());
  EXPECT_EQ(v1.top(), v2.top());
  EXPECT_FALSE(v1.empty());
  EXPECT_FALSE(v2.empty());
}

TEST(StackTest, MoveConstructor) {
  s21::stack<int> v1 = {1, 2, 3};
  s21::stack<int> v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 3);
  EXPECT_FALSE(v2.empty());
}

TEST(StackTest, OperatorCopy) {
  s21::stack<int> v1 = {1, 2, 3};
  s21::stack<int> v2 = {4, 5, 6, 7, 8};
  v2 = v1;

  EXPECT_EQ(v1.size(), v2.size());
  EXPECT_EQ(v1.top(), v2.top());
  EXPECT_FALSE(v1.empty());
  EXPECT_FALSE(v2.empty());

  // Ensure deep copy
  v1.push(7);
  v2.push(8);
  EXPECT_EQ(v1.top(), 7);
  EXPECT_EQ(v2.top(), 8);
}

TEST(StackTest, OperatorMove) {
  s21::stack<int> v1 = {1, 2, 3};
  s21::stack<int> v2 = {4, 5, 6, 7, 8};
  v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 3);
  EXPECT_FALSE(v2.empty());
  EXPECT_TRUE(v1.empty());  // Should be empty after move
  EXPECT_EQ(v1.size(), 0);  // Should be 0 after move
}

TEST(StackTest, OperatorInitList) {
  s21::stack<int> v2 = {1, 2, 3};
  v2 = {4, 5, 6, 7, 8};

  EXPECT_EQ(v2.size(), 5);
  EXPECT_FALSE(v2.empty());
}

TEST(StackTest, Top) {
  s21::stack<int> v = {1, 2, 3};

  EXPECT_EQ(v.top(), 3);
  v.pop();
  EXPECT_EQ(v.top(), 2);
  v.pop();
  EXPECT_EQ(v.top(), 1);
  v.pop();

  EXPECT_EQ(v.size(), 0);
  EXPECT_TRUE(v.empty());
}

TEST(StackTest, TopConst) {
  const s21::stack<int> v = {1, 2, 3};

  EXPECT_EQ(v.top(), 3);
  EXPECT_EQ(v.size(), 3);
  EXPECT_FALSE(v.empty());
}

TEST(StackTest, PushCopy) {
  int a = 1;
  int b = 2;
  int c = 3;
  s21::stack<int> v;
  v.push(a);
  EXPECT_EQ(v.top(), 1);
  v.push(b);
  EXPECT_EQ(v.top(), 2);
  v.push(c);

  EXPECT_EQ(v.top(), 3);
  EXPECT_EQ(v.size(), 3);
}

TEST(StackTest, PushMove) {
  s21::stack<int> v;
  v.push(1);
  EXPECT_EQ(v.top(), 1);
  v.push(2);
  EXPECT_EQ(v.top(), 2);
  v.push(3);

  EXPECT_EQ(v.top(), 3);
  EXPECT_EQ(v.size(), 3);
}

TEST(StackTest, Pop) {
  s21::stack<int> v = {1, 2, 3};

  EXPECT_EQ(v.top(), 3);
  v.pop();
  EXPECT_EQ(v.top(), 2);
  v.pop();
  EXPECT_EQ(v.top(), 1);
  v.pop();

  EXPECT_EQ(v.size(), 0);
  EXPECT_TRUE(v.empty());
}

TEST(StackTest, DifferentTypes) {
  // Test with primitive types
  s21::stack<double> v1 = {1.1, 2.2, 3.3};
  EXPECT_DOUBLE_EQ(v1.top(), 3.3);

  // Test with strings
  s21::stack<std::string> v2 = {"hello", "world"};
  EXPECT_EQ(v2.top(), "world");

  // Test with custom struct
  struct Point {
    int x, y;
  };
  s21::stack<Point> v3 = {{1, 2}, {3, 4}};
  EXPECT_EQ(v3.top().x, 3);
  EXPECT_EQ(v3.top().y, 4);
}

TEST(StackTest, Swap) {
  s21::stack<int> v1 = {1, 2, 3};
  s21::stack<int> v2;
  v2.swap(v1);

  EXPECT_EQ(v1.size(), 0);
  EXPECT_EQ(v2.size(), 3);
  EXPECT_EQ(v2.top(), 3);
  EXPECT_TRUE(v1.empty());
  EXPECT_FALSE(v2.empty());
}

TEST(StackTest, InsertManyBack) {
  s21::stack<std::string> v;
  v.insert_many_back("hello");

  EXPECT_EQ(v.size(), 1);
  EXPECT_EQ(v.top(), "hello");

  v.insert_many_back("A", "B", "C", "D", "E", "F");

  EXPECT_EQ(v.size(), 7);
  EXPECT_EQ(v.top(), "F");
}