#include <gtest/gtest.h>

#include <algorithm>

#include "../../includes/s21_list.h"

TEST(ListUniqueTest, UniqueEmptyList) {
  s21::list<int> lst;

  lst.unique();

  EXPECT_TRUE(lst.empty());
  EXPECT_EQ(lst.size(), 0);
}

TEST(ListUniqueTest, UniqueSingleElement) {
  s21::list<int> lst = {7};

  lst.unique();

  EXPECT_EQ(lst.size(), 1);
  EXPECT_EQ(lst.front(), 7);
}

TEST(ListUniqueTest, UniqueAllElementsSame) {
  s21::list<int> lst = {1, 1, 1, 1, 1};

  lst.unique();

  EXPECT_EQ(lst.size(), 1);
  EXPECT_EQ(lst.front(), 1);
  EXPECT_EQ(lst.back(), 1);
}

TEST(ListUniqueTest, UniqueNoDuplicates) {
  s21::list<int> lst = {1, 2, 3, 4, 5};

  lst.unique();

  EXPECT_EQ(lst.size(), 5);  // Не должно измениться
  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListUniqueTest, UniqueConsecutiveDuplicates) {
  s21::list<int> lst = {1, 1, 2, 2, 3, 3, 3, 4, 4, 5};

  lst.unique();

  EXPECT_EQ(lst.size(), 5);
  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListUniqueTest, UniqueNonConsecutiveDuplicates) {
  s21::list<int> lst = {1, 2, 1, 3, 2, 4, 1};

  lst.unique();  // Удаляет только последовательные дубликаты!

  // Non-consecutive duplicates remain
  EXPECT_EQ(lst.size(), 7);
  s21::list<int> expected = {1, 2, 1, 3, 2, 4, 1};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListUniqueTest, UniqueMixedDuplicates) {
  s21::list<int> lst = {1, 1, 2, 3, 3, 4, 5, 5, 5, 6};

  lst.unique();

  EXPECT_EQ(lst.size(), 6);
  s21::list<int> expected = {1, 2, 3, 4, 5, 6};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListUniqueTest, UniqueWithStrings) {
  s21::list<std::string> lst = {"apple", "apple", "banana", "banana", "cherry"};

  lst.unique();

  EXPECT_EQ(lst.size(), 3);
  s21::list<std::string> expected = {"apple", "banana", "cherry"};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListUniqueTest, UniqueAfterSort) {
  s21::list<int> lst = {3, 1, 2, 3, 1, 2, 3};

  lst.sort();    // {1, 1, 2, 2, 3, 3, 3}
  lst.unique();  // {1, 2, 3}

  EXPECT_EQ(lst.size(), 3);
  s21::list<int> expected = {1, 2, 3};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListUniqueTest, UniqueCustomStruct) {
  struct Person {
    std::string name;
    int age;

    bool operator==(const Person& other) const {
      return name == other.name && age == other.age;
    }
  };

  s21::list<Person> lst = {
      {"Alice", 25}, {"Alice", 25}, {"Bob", 30}, {"Bob", 30}, {"Charlie", 35}};

  lst.unique();

  EXPECT_EQ(lst.size(), 3);
  auto it = lst.begin();
  EXPECT_EQ(it->name, "Alice");
  EXPECT_EQ(it->age, 25);
  ++it;
  EXPECT_EQ(it->name, "Bob");
  EXPECT_EQ(it->age, 30);
  ++it;
  EXPECT_EQ(it->name, "Charlie");
  EXPECT_EQ(it->age, 35);
}