#include "../../includes/s21_list.h"

#include <gtest/gtest.h>

#include <list>

TEST(ListTest, DefaultConstructor) {
  s21::list<int> v;
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
}

TEST(ListTest, SizeConstructor) {
  s21::list<int> v(7);

  EXPECT_EQ(v.size(), 7);
  EXPECT_FALSE(v.empty());

  for (size_t i = 0; i < 7; ++i) {
    EXPECT_EQ(v.back(), 0);
    v.pop_back();
  }

  EXPECT_EQ(v.size(), 0);
  EXPECT_TRUE(v.empty());
}

TEST(ListTest, SizeValueConstructor) {
  s21::list<int> v(7, 8);

  EXPECT_EQ(v.size(), 7);
  EXPECT_FALSE(v.empty());

  for (size_t i = 0; i < 7; ++i) {
    EXPECT_EQ(v.back(), 8);
    v.pop_back();
  }

  EXPECT_EQ(v.size(), 0);
  EXPECT_TRUE(v.empty());
}

TEST(ListTest, CopyConstructor) {
  s21::list<int> v1 = {1, 2, 3};
  s21::list<int> v2 = v1;

  for (; v1.size() > 0;) {
    EXPECT_EQ(v1.front(), v2.front());
    EXPECT_EQ(v1.back(), v2.back());
    EXPECT_EQ(v1.size(), v2.size());

    v1.pop_back();
    v2.pop_back();
  }

  EXPECT_EQ(v1.size(), 0);
  EXPECT_TRUE(v1.empty());
  EXPECT_EQ(v2.size(), 0);
  EXPECT_TRUE(v2.empty());

  // Ensure deep copy
  v1.push_back(100);
  v2.push_back(50);
  EXPECT_NE(v1.front(), v2.front());
}

TEST(ListTest, MoveConstructor) {
  s21::list<int> v1 = {1, 2, 3};
  s21::list<int> v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 3);
  EXPECT_TRUE(v1.empty());  // Should be empty after move
  EXPECT_EQ(v1.size(), 0);  // Should be 0 after move
}

TEST(ListTest, MoveConstructor_1) {
  s21::list<int> v1(7, 8);
  s21::list<int> v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 7);
  EXPECT_EQ(v2.size(), 7);
  EXPECT_FALSE(v2.empty());

  EXPECT_TRUE(v1.empty());  // Should be empty after move
  EXPECT_EQ(v1.size(), 0);  // Should be 0 after move
}

TEST(ListTest, AssignmentOperatorCopy) {
  s21::list<int> v1 = {1, 2, 3};
  s21::list<int> v2;
  v2 = v1;

  for (; v1.size() > 0;) {
    EXPECT_EQ(v1.front(), v2.front());
    EXPECT_EQ(v1.back(), v2.back());
    EXPECT_EQ(v1.size(), v2.size());

    v1.pop_back();
    v2.pop_back();
  }

  EXPECT_EQ(v1.size(), 0);
  EXPECT_TRUE(v1.empty());
  EXPECT_EQ(v2.size(), 0);
  EXPECT_TRUE(v2.empty());

  // Ensure deep copy
  v1.push_back(100);
  v2.push_back(50);
  EXPECT_NE(v1.front(), v2.front());
}

TEST(ListTest, AssignmentOperatorCopy_1) {
  s21::list<int> v1 = {1, 2, 3};
  s21::list<int> v2;
  v2 = {1, 2, 3, 4, 5, 6, 7};

  auto it = v2.begin();
  int index = 1;

  for (; it != v2.end(); it++) {
    EXPECT_EQ(*it, index);
    ++index;
  }

  EXPECT_EQ(v2.size(), 7);
  EXPECT_FALSE(v2.empty());

  // Ensure deep copy
  v1.push_back(7);
  v2.push_back(8);
  EXPECT_NE(v1.back(), v2.back());
}

TEST(ListTest, AssignmentOperatorMove) {
  s21::list<int> v1 = {1, 2, 3};
  s21::list<int> v2;

  v2 = std::move(v1);

  EXPECT_EQ(v2.size(), 3);
  EXPECT_TRUE(v1.empty());
  EXPECT_EQ(v1.size(), 0);
}

TEST(ListTest, AccessToElements) {
  s21::list<int> v = {1, 2, 3, 4, 5};

  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 5);

  const s21::list<int> v1 = {1, 2, 3, 4, 5};

  EXPECT_EQ(v1.front(), 1);
  EXPECT_EQ(v1.back(), 5);
}

TEST(ListTest, MaxSizeMethod) {
  const s21::list<int> v = {1, 2, 3, 4, 5, 6, 7};
  // std::cout << "max_size = " << v.max_size();
  EXPECT_EQ(v.max_size(), 768614336404564650);
}

TEST(ListTest, Clear) {
  s21::list<int> v = {1, 2, 3};
  v.clear();

  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
  EXPECT_EQ(v.begin(), s21::list<int>::iterator());
  EXPECT_EQ(v.end(), s21::list<int>::iterator());
}

TEST(ListTest, InsertLink) {
  s21::list<std::string> v;

  std::string a = "!";
  std::string b = "World";
  std::string c = "Hello";

  v.insert(v.begin(), a);
  v.insert(v.begin(), b);
  v.insert(v.begin(), c);

  EXPECT_EQ(v.size(), 3);

  auto it = v.begin();
  EXPECT_EQ(*it, "Hello");
  ++it;
  EXPECT_EQ(*it, "World");
  ++it;
  EXPECT_EQ(*it, "!");
}

TEST(ListTest, InsertMove) {
  s21::list<std::string> v;

  v.insert(v.begin(), "!");
  v.insert(v.begin(), "World");
  v.insert(v.begin(), "Hello");

  EXPECT_EQ(v.size(), 3);

  auto it = v.begin();
  EXPECT_EQ(*it, "Hello");
  ++it;
  EXPECT_EQ(*it, "World");
  ++it;
  EXPECT_EQ(*it, "!");
}

TEST(ListTest, Erase) {
  s21::list<int> v = {1, 2, 3, 4, 5};

  auto it = v.erase(v.begin());  // {2, 3, 4, 5};
  ++it;
  v.erase(it);         // {2, 4, 5};
  v.erase(--v.end());  // {2, 4};

  EXPECT_EQ(v.size(), 2);
  EXPECT_EQ(v.front(), 2);
  EXPECT_EQ(v.back(), 4);

  s21::list<int> expected = {2, 4};
  EXPECT_TRUE(std::equal(v.begin(), v.end(), expected.begin()));
}

TEST(ListTest, EraseWhenPosNulptr) {
  s21::list<int> v = {1, 2, 3, 4, 5};

  v.erase(v.end());  // {1, 2, 3, 4, 5};

  EXPECT_EQ(v.size(), 5);
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 5);

  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(v.begin(), v.end(), expected.begin()));
}

TEST(ListTest, PushBack) {
  s21::list<int> v;
  v.push_back(1);
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 1);
  v.push_back(2);
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 2);
  v.push_back(3);
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 3);
  v.push_back(4);
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 4);
  v.push_back(5);
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 5);

  EXPECT_EQ(v.size(), 5);
  EXPECT_FALSE(v.empty());
}

TEST(ListTest, PopBack) {
  s21::list<int> v = {1, 2, 3};

  v.pop_back();

  EXPECT_EQ(v.size(), 2);
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 2);

  v.pop_back();

  EXPECT_EQ(v.size(), 1);
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 1);

  v.pop_back();

  EXPECT_EQ(v.size(), 0);
}

TEST(ListTest, PushFrontLink) {
  s21::list<int> v;
  int a = 1;
  int b = 2;
  int c = 3;
  int d = 4;
  int e = 5;
  v.push_front(a);
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 1);
  v.push_front(b);
  EXPECT_EQ(v.front(), 2);
  EXPECT_EQ(v.back(), 1);
  v.push_front(c);
  EXPECT_EQ(v.front(), 3);
  EXPECT_EQ(v.back(), 1);
  v.push_front(d);
  EXPECT_EQ(v.front(), 4);
  EXPECT_EQ(v.back(), 1);
  v.push_front(e);
  EXPECT_EQ(v.front(), 5);
  EXPECT_EQ(v.back(), 1);

  EXPECT_EQ(v.size(), 5);
  EXPECT_FALSE(v.empty());
}

TEST(ListTest, PushFrontMove) {
  s21::list<int> v;
  v.push_front(1);
  EXPECT_EQ(v.front(), 1);
  EXPECT_EQ(v.back(), 1);
  v.push_front(2);
  EXPECT_EQ(v.front(), 2);
  EXPECT_EQ(v.back(), 1);
  v.push_front(3);
  EXPECT_EQ(v.front(), 3);
  EXPECT_EQ(v.back(), 1);
  v.push_front(4);
  EXPECT_EQ(v.front(), 4);
  EXPECT_EQ(v.back(), 1);
  v.push_front(5);
  EXPECT_EQ(v.front(), 5);
  EXPECT_EQ(v.back(), 1);

  EXPECT_EQ(v.size(), 5);
  EXPECT_FALSE(v.empty());
}

TEST(ListTest, PopFront) {
  s21::list<int> v = {1, 2, 3, 4, 5};

  v.pop_front();

  EXPECT_EQ(v.size(), 4);
  EXPECT_EQ(v.front(), 2);
  EXPECT_EQ(v.back(), 5);

  v.pop_front();

  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v.front(), 3);
  EXPECT_EQ(v.back(), 5);

  v.pop_front();

  EXPECT_EQ(v.size(), 2);
  EXPECT_EQ(v.front(), 4);
  EXPECT_EQ(v.back(), 5);

  v.pop_front();

  EXPECT_EQ(v.size(), 1);
  EXPECT_EQ(v.front(), 5);
  EXPECT_EQ(v.back(), 5);

  v.pop_front();
  EXPECT_EQ(v.size(), 0);
  EXPECT_TRUE(v.empty());
}

TEST(ListTest, SwapFriendFunct) {
  s21::list<int> v = {1, 2, 3, 4, 5};
  s21::list<int> v1 = {6, 7, 8, 9, 10};

  swap(v, v1);

  s21::list<int> expected = {6, 7, 8, 9, 10};
  EXPECT_TRUE(std::equal(v.begin(), v.end(), expected.begin()));

  s21::list<int> expected1 = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(v1.begin(), v1.end(), expected1.begin()));
}

TEST(ListTest, InsertMany) {
  s21::list<int> v;
  v.insert_many(v.begin(), 1, 2);  //{1, 2}
  v.insert_many(v.end(), 9, 10);   //{1, 2, 9, 10}
  auto it = v.begin();
  ++it;
  ++it;
  v.insert_many(it, 3, 4, 5, 6, 7, 8);

  s21::list<int> expected = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  EXPECT_TRUE(std::equal(v.begin(), v.end(), expected.begin()));
}

TEST(ListTest, InsertManyEmpty) {
  s21::list<int> v = {1, 2, 3, 4, 5};
  v.insert_many(v.begin());

  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(v.begin(), v.end(), expected.begin()));
}

TEST(ListTest, InsertManyBack) {
  s21::list<int> v;
  v.insert_many_back(1, 2, 3, 4, 5);

  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(v.begin(), v.end(), expected.begin()));

  s21::list<std::string> v1;
  v1.insert_many_back("A", "B", "C", "D", "E");

  s21::list<std::string> expected1 = {"A", "B", "C", "D", "E"};
  EXPECT_TRUE(std::equal(v1.begin(), v1.end(), expected1.begin()));
}

TEST(ListTest, InsertManyFront) {
  s21::list<int> v = {4, 5};
  v.insert_many_front(1, 2, 3);

  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(v.begin(), v.end(), expected.begin()));

  s21::list<std::string> v1 = {"D", "E"};
  v1.insert_many_front("A", "B", "C");

  s21::list<std::string> expected1 = {"A", "B", "C", "D", "E"};
  EXPECT_TRUE(std::equal(v1.begin(), v1.end(), expected1.begin()));
}

TEST(ListTest, DifferentTypes) {
  // Test with primitive types
  s21::list<double> v1 = {1.1, 2.2, 3.3};
  EXPECT_DOUBLE_EQ(v1.front(), 1.1);

  // Test with strings
  s21::list<std::string> v2 = {"hello", "world"};
  EXPECT_EQ(v2.front(), "hello");
  EXPECT_EQ(v2.back(), "world");

  // Test with custom struct
  struct Point {
    int x, y;
  };
  s21::list<Point> v3 = {{1, 2}, {3, 4}};
  EXPECT_EQ(v3.front().x, 1);
  EXPECT_EQ(v3.front().y, 2);
}