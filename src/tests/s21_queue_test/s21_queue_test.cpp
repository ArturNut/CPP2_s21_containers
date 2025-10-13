#include "../../includes/s21_queue.h"

#include <gtest/gtest.h>

TEST(QueueTest, DefaultConstructor) {
  s21::queue<int> v;
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
}

TEST(QueueTest, ConstructorInitList) {
  s21::queue<int> v1 = {1, 2, 3};

  EXPECT_EQ(v1.size(), 3);
  EXPECT_EQ(v1.front(), 1);
  EXPECT_EQ(v1.back(), 3);
  EXPECT_FALSE(v1.empty());
}

TEST(QueueTest, CopyConstructor) {
  s21::queue<int> v1 = {1, 2, 3};
  s21::queue<int> v2 = v1;

  EXPECT_EQ(v1.size(), v2.size());
  EXPECT_EQ(v1.front(), v2.front());
  EXPECT_EQ(v1.back(), v2.back());
  EXPECT_FALSE(v1.empty());
  EXPECT_FALSE(v2.empty());
}

TEST(QueueTest, MoveConstructor) {
  s21::queue<int> v1 = {1, 2, 3};
  s21::queue<int> v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 3);
  EXPECT_EQ(v1.size(), 0);
  EXPECT_FALSE(v2.empty());
  EXPECT_TRUE(v1.empty());
}

TEST(QueueTest, OperatorCopy) {
  s21::queue<int> v1 = {1, 2, 3};
  s21::queue<int> v2 = {4, 5, 6, 7, 8};
  v2 = v1;

  EXPECT_EQ(v1.size(), v2.size());
  EXPECT_EQ(v1.front(), v2.front());
  EXPECT_EQ(v1.back(), v2.back());
  EXPECT_FALSE(v1.empty());
  EXPECT_FALSE(v2.empty());

  // Ensure deep copy
  v1.push(7);
  v2.push(8);
  EXPECT_EQ(v1.back(), 7);
  EXPECT_EQ(v2.back(), 8);
}

TEST(QueueTest, OperatorMove) {
  s21::queue<int> v1 = {1, 2, 3};
  s21::queue<int> v2 = {4, 5, 6, 7, 8};
  v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 3);
  EXPECT_FALSE(v2.empty());
  EXPECT_TRUE(v1.empty());  // Should be empty after move
  EXPECT_EQ(v1.size(), 0);  // Should be 0 after move
}

TEST(QueueTest, OperatorInitList) {
  s21::queue<int> v2 = {1, 2, 3};
  v2 = {4, 5, 6, 7, 8};

  EXPECT_EQ(v2.size(), 5);
  EXPECT_FALSE(v2.empty());
}

TEST(QueueTest, Front) {
  s21::queue<int> v = {1, 2, 3};

  EXPECT_EQ(v.front(), 1);
  v.pop();
  EXPECT_EQ(v.front(), 2);
  v.pop();
  EXPECT_EQ(v.front(), 3);
  v.pop();

  EXPECT_EQ(v.size(), 0);
  EXPECT_TRUE(v.empty());
}

TEST(QueueTest, FrontConst) {
  const s21::queue<int> v = {1, 2, 3};

  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.size(), 3);
  EXPECT_FALSE(v.empty());
}

TEST(QueueTest, PushCopy) {
  int a = 1;
  int b = 2;
  int c = 3;
  s21::queue<int> v;
  v.push(a);
  EXPECT_EQ(v.back(), 1);
  v.push(b);
  EXPECT_EQ(v.back(), 2);
  v.push(c);

  EXPECT_EQ(v.back(), 3);
  EXPECT_EQ(v.size(), 3);
}

TEST(QueueTest, PushMove) {
  s21::queue<int> v;
  v.push(1);
  EXPECT_EQ(v.back(), 1);
  v.push(2);
  EXPECT_EQ(v.back(), 2);
  v.push(3);

  EXPECT_EQ(v.back(), 3);
  EXPECT_EQ(v.size(), 3);
}

TEST(QueueTest, Pop) {
  s21::queue<int> v = {1, 2, 3};

  EXPECT_EQ(v.front(), 1);
  v.pop();
  EXPECT_EQ(v.front(), 2);
  v.pop();
  EXPECT_EQ(v.front(), 3);
  v.pop();

  EXPECT_EQ(v.size(), 0);
  EXPECT_TRUE(v.empty());
}

TEST(QueueTest, DifferentTypes) {
  // Test with primitive types
  s21::queue<double> v1 = {1.1, 2.2, 3.3};
  EXPECT_DOUBLE_EQ(v1.front(), 1.1);

  // Test with strings
  s21::queue<std::string> v2 = {"hello", "world"};
  EXPECT_EQ(v2.front(), "hello");

  // Test with custom struct
  struct Point {
    int x, y;
  };
  s21::queue<Point> v3 = {{1, 2}, {3, 4}};
  EXPECT_EQ(v3.front().x, 1);
  EXPECT_EQ(v3.front().y, 2);
}

TEST(QueueTest, Swap) {
  s21::queue<int> v1 = {1, 2, 3};
  s21::queue<int> v2;
  v2.swap(v1);

  EXPECT_EQ(v1.size(), 0);
  EXPECT_EQ(v2.size(), 3);
  EXPECT_EQ(v2.front(), 1);
  EXPECT_TRUE(v1.empty());
  EXPECT_FALSE(v2.empty());
}

TEST(QueueTest, InsertManyBack) {
  s21::queue<std::string> v;
  v.insert_many_back("hello");

  EXPECT_EQ(v.size(), 1);
  EXPECT_EQ(v.back(), "hello");

  v.insert_many_back("A", "B", "C", "D", "E", "F");

  EXPECT_EQ(v.size(), 7);
  EXPECT_EQ(v.back(), "F");
}