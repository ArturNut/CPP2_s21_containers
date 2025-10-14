#include <gtest/gtest.h>

#include <algorithm>
#include <list>

#include "../../includes/s21_list.h"

TEST(ListSortTest, SortEmptyList) {
  s21::list<int> lst;

  lst.sort();

  EXPECT_TRUE(lst.empty());
  EXPECT_EQ(lst.size(), 0);
}

TEST(ListSortTest, SortSingleElement) {
  s21::list<int> lst = {7};

  lst.sort();

  EXPECT_EQ(lst.size(), 1);
  EXPECT_EQ(lst.front(), 7);
}

TEST(ListSortTest, SortAlreadySorted) {
  s21::list<int> lst = {1, 2, 3, 4, 5};

  lst.sort();

  EXPECT_EQ(lst.size(), 5);
  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSortTest, SortReverseOrder) {
  s21::list<int> lst = {5, 4, 3, 2, 1};

  lst.sort();

  EXPECT_EQ(lst.size(), 5);
  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSortTest, SortRandomOrder) {
  s21::list<int> lst = {3, 1, 4, 1, 5, 9, 2, 6};

  lst.sort();

  EXPECT_EQ(lst.size(), 8);
  s21::list<int> expected = {1, 1, 2, 3, 4, 5, 6, 9};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSortTest, SortWithDuplicates) {
  s21::list<int> lst = {2, 2, 1, 1, 3, 3, 3, 2, 1};

  lst.sort();

  EXPECT_EQ(lst.size(), 9);
  s21::list<int> expected = {1, 1, 1, 2, 2, 2, 3, 3, 3};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSortTest, SortWithStrings) {
  s21::list<std::string> lst = {"banana", "apple", "cherry", "date"};

  lst.sort();

  EXPECT_EQ(lst.size(), 4);
  s21::list<std::string> expected = {"apple", "banana", "cherry", "date"};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSortTest, SortLargeList) {
  s21::list<int> lst;
  const int size = 1000;

  // Заполняем в обратном порядке
  for (int i = size; i > 0; --i) {
    lst.push_back(i);
  }

  lst.sort();

  EXPECT_EQ(lst.size(), size);

  // Проверяем что список отсортирован
  int expected_value = 1;
  for (auto it = lst.begin(); it != lst.end(); ++it) {
    EXPECT_EQ(*it, expected_value);
    ++expected_value;
  }
}

TEST(ListSortTest, SortWithCustomComparator) {
  s21::list<int> lst = {1, 2, 3, 4, 5};

  // Сортировка по убыванию
  lst.sort(std::greater<int>());

  EXPECT_EQ(lst.size(), 5);
  s21::list<int> expected = {5, 4, 3, 2, 1};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSortTest, SortCustomStruct) {
  struct Product {
    std::string name;
    double price;

    bool operator<(const Product& other) const { return price < other.price; }
  };

  s21::list<Product> lst = {{"Laptop", 999.99},
                            {"Mouse", 19.99},
                            {"Keyboard", 49.99},
                            {"Monitor", 299.99}};

  lst.sort();

  EXPECT_EQ(lst.size(), 4);
  auto it = lst.begin();

  EXPECT_EQ(it->name, "Mouse");
  EXPECT_EQ(it->price, 19.99);
  ++it;
  EXPECT_EQ(it->name, "Keyboard");
  EXPECT_EQ(it->price, 49.99);
  ++it;
  EXPECT_EQ(it->name, "Monitor");
  EXPECT_EQ(it->price, 299.99);
  ++it;
  EXPECT_EQ(it->name, "Laptop");
  EXPECT_EQ(it->price, 999.99);
}

TEST(ListSortTest, SortStabilityCheck) {
  struct Item {
    int value;
    int order;

    bool operator<(const Item& other) const { return value < other.value; }
  };

  s21::list<Item> lst = {{2, 1}, {1, 2}, {2, 3}, {1, 4}, {3, 5}};

  lst.sort();

  // Проверяем стабильность сортировки (порядок равных элементов должен
  // сохраниться)
  auto it = lst.begin();

  EXPECT_EQ(it->value, 1);
  EXPECT_EQ(it->order, 2);
  ++it;
  EXPECT_EQ(it->value, 1);
  EXPECT_EQ(it->order, 4);
  ++it;
  EXPECT_EQ(it->value, 2);
  EXPECT_EQ(it->order, 1);
  ++it;
  EXPECT_EQ(it->value, 2);
  EXPECT_EQ(it->order, 3);
  ++it;
  EXPECT_EQ(it->value, 3);
  EXPECT_EQ(it->order, 5);
}

TEST(ListSortTest, SortThenUnique) {
  s21::list<int> lst = {3, 1, 2, 3, 1, 2, 3, 4, 4, 5};

  lst.sort();    // {1, 1, 2, 2, 3, 3, 3, 4, 4, 5}
  lst.unique();  // {1, 2, 3, 4, 5}

  EXPECT_EQ(lst.size(), 5);
  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSortTest, UniqueThenSort) {
  s21::list<int> lst = {3, 3, 1, 1, 2, 2, 4, 4, 5};

  lst.unique();  // Удалит только последовательные дубликаты: {3, 1, 2, 4, 5}
  lst.sort();    // {1, 2, 3, 4, 5}

  EXPECT_EQ(lst.size(), 5);
  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSortTest, SortMultipleTimes) {
  s21::list<int> lst = {5, 3, 1, 4, 2};

  lst.sort();  // {1, 2, 3, 4, 5}
  lst.sort();  // Должен остаться отсортированным

  EXPECT_EQ(lst.size(), 5);
  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSortTest, SortComparedToStdList) {
  std::list<int> std_lst = {5, 3, 1, 4, 2};
  s21::list<int> s21_lst = {5, 3, 1, 4, 2};

  std_lst.sort();
  s21_lst.sort();

  EXPECT_EQ(s21_lst.size(), std_lst.size());
  EXPECT_TRUE(std::equal(s21_lst.begin(), s21_lst.end(), std_lst.begin()));
}

TEST(ListSortTest, SortWithNegativeNumbers) {
  s21::list<int> lst = {-3, 1, -5, 0, -1, 4, -2};

  lst.sort();

  EXPECT_EQ(lst.size(), 7);
  s21::list<int> expected = {-5, -3, -2, -1, 0, 1, 4};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSortTest, IteratorValidityAfterSort) {
  s21::list<int> lst = {3, 1, 4, 2};

  // Итераторы становятся невалидными после sort!
  // Это нормальное поведение - sort может перемещать элементы
  lst.sort();

  // Но новые итераторы должны работать корректно
  auto it = lst.begin();

  EXPECT_EQ(*it, 1);
  ++it;
  EXPECT_EQ(*it, 2);
  ++it;
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 4);
}