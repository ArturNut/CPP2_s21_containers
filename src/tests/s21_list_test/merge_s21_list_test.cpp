#include <gtest/gtest.h>

#include <algorithm>
#include <functional>

#include "../../includes/s21_list.h"

TEST(ListMergeTest, MergeTwoSortedLists) {
  s21::list<int> list1 = {1, 3, 5};
  s21::list<int> list2 = {2, 4, 6};

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list2.size(), 0);
  EXPECT_EQ(list1.size(), 6);

  s21::list<int> expected = {1, 2, 3, 4, 5, 6};
  EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
}

TEST(ListMergeTest, MergeWithEmptyList) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2;

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list1.size(), 3);

  s21::list<int> expected = {1, 2, 3};
  EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
}

TEST(ListMergeTest, MergeEmptyWithNonEmpty) {
  s21::list<int> list1;
  s21::list<int> list2 = {1, 2, 3};

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list1.size(), 3);

  s21::list<int> expected = {1, 2, 3};
  EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
}

TEST(ListMergeTest, MergeTwoEmptyLists) {
  s21::list<int> list1;
  s21::list<int> list2;

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_TRUE(list1.empty());
}

TEST(ListMergeTest, MergeListsWithDuplicates) {
  s21::list<int> list1 = {1, 3, 3, 5};
  s21::list<int> list2 = {2, 3, 4, 6};

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list1.size(), 8);

  s21::list<int> expected = {1, 2, 3, 3, 3, 4, 5, 6};
  EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
}

TEST(ListMergeTest, MergeAlreadyMerged) {
  s21::list<int> list1 = {1, 2, 3};
  s21::list<int> list2 = {4, 5, 6};

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list1.size(), 6);

  s21::list<int> expected = {1, 2, 3, 4, 5, 6};
  EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
}

TEST(ListMergeTest, MergeWithSingleElement) {
  s21::list<int> list1 = {1, 2, 4, 5};
  s21::list<int> list2 = {3};

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list1.size(), 5);

  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
}

TEST(ListMergeTest, MergeIntoMiddle) {
  s21::list<int> list1 = {1, 5};
  s21::list<int> list2 = {2, 3, 4};

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list1.size(), 5);

  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
}

TEST(ListMergeTest, MergeDescendingOrder) {
  s21::list<int> list1 = {5, 3, 1};
  s21::list<int> list2 = {6, 4, 2};

  // Используем компаратор для сортировки по убыванию
  list1.merge(list2, std::greater<int>());

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list1.size(), 6);

  s21::list<int> expected = {6, 5, 4, 3, 2, 1};
  EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
}

TEST(ListMergeTest, MergeWithCustomComparator) {
  struct Person {
    std::string name;
    int age;

    bool operator<(const Person& other) const { return age < other.age; }
  };

  s21::list<Person> list1 = {{"Alice", 25}, {"Charlie", 30}};
  s21::list<Person> list2 = {{"Bob", 27}, {"David", 35}};

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list1.size(), 4);

  // Проверяем порядок по возрасту
  auto it = list1.begin();
  EXPECT_EQ(it->name, "Alice");
  EXPECT_EQ(it->age, 25);
  ++it;
  EXPECT_EQ(it->name, "Bob");
  EXPECT_EQ(it->age, 27);
  ++it;
  EXPECT_EQ(it->name, "Charlie");
  EXPECT_EQ(it->age, 30);
  ++it;
  EXPECT_EQ(it->name, "David");
  EXPECT_EQ(it->age, 35);
}

TEST(ListMergeTest, MergeSelf) {
  s21::list<int> list1 = {1, 2, 3};

  // Попытка слияния с самим собой
  list1.merge(list1);

  // Список должен остаться неизменным
  EXPECT_EQ(list1.size(), 3);
  s21::list<int> expected = {1, 2, 3};
  EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
}

TEST(ListMergeTest, MergeLargeLists) {
  s21::list<int> list1;
  s21::list<int> list2;

  // Заполняем списки
  for (int i = 0; i < 1000; i += 2) {
    list1.push_back(i);  // Четные числа: 0, 2, 4, ...
  }
  for (int i = 1; i < 1000; i += 2) {
    list2.push_back(i);  // Нечетные числа: 1, 3, 5, ...
  }

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list1.size(), 1000);

  // Проверяем что список отсортирован
  int expected_value = 0;
  for (auto it = list1.begin(); it != list1.end(); ++it, ++expected_value) {
    EXPECT_EQ(*it, expected_value);
  }
}

TEST(ListMergeTest, MergeStrings) {
  s21::list<std::string> list1 = {"apple", "cherry"};
  s21::list<std::string> list2 = {"banana", "date"};

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list1.size(), 4);

  s21::list<std::string> expected = {"apple", "banana", "cherry", "date"};
  EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
}

// TEST(ListMergeTest, MergeWithReverseOrder) {
//     s21::list<int> list1 = {1, 2, 3};        // Уже отсортирован
//     s21::list<int> list2 = {6, 5, 4};        // В обратном порядке

//     list1.merge(list2);

//     EXPECT_TRUE(list2.empty());
//     EXPECT_EQ(list1.size(), 6);

//     EXPECT_EQ(*(list1.begin()), 1);
//     EXPECT_EQ(*(++list1.begin()), 2);
//     EXPECT_EQ(*(++++list1.begin()), 3);
//     EXPECT_EQ(*(++++++list1.begin()), 4);
//     EXPECT_EQ(*(++++++++list1.begin()), 5);
//     EXPECT_EQ(*(++++++++++list1.begin()), 6);

//     // Результат должен быть отсортирован
//     s21::list<int> expected = {1, 2, 3, 4, 5, 6};
//     EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
// }

TEST(ListMergeTest, IteratorValidityAfterMerge) {
  s21::list<int> list1 = {1, 3, 5};
  s21::list<int> list2 = {2, 4, 6};

  auto it1 = list1.begin();
  auto it2 = list2.begin();
  ++it1;  // Указывает на 3
  ++it2;  // Указывает на 4

  list1.merge(list2);

  // Итераторы должны остаться валидными
  EXPECT_EQ(*it1, 3);  // Остался на своем месте
  EXPECT_EQ(*it2, 4);  // Теперь в list1
}

TEST(ListMergeTest, MergeWithEqualElements) {
  s21::list<int> list1 = {1, 2, 2, 5};
  s21::list<int> list2 = {2, 2, 3, 4};

  list1.merge(list2);

  EXPECT_TRUE(list2.empty());
  EXPECT_EQ(list1.size(), 8);

  s21::list<int> expected = {1, 2, 2, 2, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(list1.begin(), list1.end(), expected.begin()));
}