#include <gtest/gtest.h>

#include <algorithm>
#include <list>

#include "../../includes/s21_list.h"

TEST(ListReverseTest, ReverseEmptyList) {
  s21::list<int> lst;

  lst.reverse();

  EXPECT_TRUE(lst.empty());
  EXPECT_EQ(lst.size(), 0);
  EXPECT_EQ(lst.begin(), lst.end());
}

TEST(ListReverseTest, ReverseSingleElement) {
  s21::list<int> lst = {42};

  lst.reverse();

  EXPECT_EQ(lst.size(), 1);
  EXPECT_EQ(lst.front(), 42);
  EXPECT_EQ(lst.back(), 42);

  // После реверса одного элемента список не должен измениться
  s21::list<int> expected = {42};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListReverseTest, ReverseTwoElements) {
  s21::list<int> lst = {1, 2};

  lst.reverse();

  EXPECT_EQ(lst.size(), 2);
  EXPECT_EQ(lst.front(), 2);
  EXPECT_EQ(lst.back(), 1);

  s21::list<int> expected = {2, 1};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListReverseTest, ReverseOddNumberOfElements) {
  s21::list<int> lst = {1, 2, 3, 4, 5};

  lst.reverse();

  EXPECT_EQ(lst.size(), 5);
  EXPECT_EQ(lst.front(), 5);
  EXPECT_EQ(lst.back(), 1);

  s21::list<int> expected = {5, 4, 3, 2, 1};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListReverseTest, ReverseEvenNumberOfElements) {
  s21::list<int> lst = {1, 2, 3, 4, 5, 6};

  lst.reverse();

  EXPECT_EQ(lst.size(), 6);
  EXPECT_EQ(lst.front(), 6);
  EXPECT_EQ(lst.back(), 1);

  s21::list<int> expected = {6, 5, 4, 3, 2, 1};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListReverseTest, ReverseMultipleTimes) {
  s21::list<int> lst = {1, 2, 3};

  // Первый реверс
  lst.reverse();
  s21::list<int> expected1 = {3, 2, 1};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected1.begin()));

  // Второй реверс - должен вернуть исходный порядок
  lst.reverse();
  s21::list<int> expected2 = {1, 2, 3};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected2.begin()));

  // Третий реверс
  lst.reverse();
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected1.begin()));
}

TEST(ListReverseTest, ReverseWithStrings) {
  s21::list<std::string> lst = {"apple", "banana", "cherry"};

  lst.reverse();

  EXPECT_EQ(lst.size(), 3);
  EXPECT_EQ(lst.front(), "cherry");
  EXPECT_EQ(lst.back(), "apple");

  s21::list<std::string> expected = {"cherry", "banana", "apple"};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListReverseTest, ReverseLargeList) {
  s21::list<int> lst;
  const int size = 1000;

  // Заполняем список числами от 1 до 1000
  for (int i = 1; i <= size; ++i) {
    lst.push_back(i);
  }

  lst.reverse();

  EXPECT_EQ(lst.size(), size);
  EXPECT_EQ(lst.front(), size);
  EXPECT_EQ(lst.back(), 1);

  // Проверяем что порядок полностью обратный
  int expected_value = size;
  for (auto it = lst.begin(); it != lst.end(); ++it) {
    EXPECT_EQ(*it, expected_value);
    --expected_value;
  }
}

TEST(ListReverseTest, ReverseAfterModifications) {
  s21::list<int> lst = {1, 2, 3};

  // Добавляем элементы
  lst.push_back(4);
  lst.push_front(0);
  // Теперь: {0, 1, 2, 3, 4}

  lst.reverse();
  // Должно стать: {4, 3, 2, 1, 0}

  EXPECT_EQ(lst.size(), 5);
  EXPECT_EQ(lst.front(), 4);
  EXPECT_EQ(lst.back(), 0);

  s21::list<int> expected = {4, 3, 2, 1, 0};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListReverseTest, IteratorValidityAfterReverse) {
  s21::list<int> lst = {1, 2, 3, 4, 5};

  auto it1 = lst.begin();  // Указывает на 1
  auto it2 = lst.begin();
  std::advance(it2, 2);    // Указывает на 3
  auto it3 = --lst.end();  // Указывает на 5

  lst.reverse();

  // Итераторы должны остаться валидными, но указывать на те же данные
  EXPECT_EQ(*it1, 1);  // Но теперь это последний элемент
  EXPECT_EQ(*it2, 3);  // Остался на середине
  EXPECT_EQ(*it3, 5);  // Но теперь это первый элемент
}

TEST(ListReverseTest, ReverseWithCustomStruct) {
  struct Point {
    int x, y;
    bool operator==(const Point& other) const {
      return x == other.x && y == other.y;
    }
  };

  s21::list<Point> lst = {{1, 2}, {3, 4}, {5, 6}};

  lst.reverse();

  EXPECT_EQ(lst.size(), 3);
  EXPECT_EQ(lst.front().x, 5);
  EXPECT_EQ(lst.front().y, 6);
  EXPECT_EQ(lst.back().x, 1);
  EXPECT_EQ(lst.back().y, 2);

  s21::list<Point> expected = {{5, 6}, {3, 4}, {1, 2}};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListReverseTest, ReverseComparedToStdList) {
  std::list<int> std_lst = {1, 2, 3, 4, 5};
  s21::list<int> s21_lst = {1, 2, 3, 4, 5};

  std_lst.reverse();
  s21_lst.reverse();

  EXPECT_EQ(s21_lst.size(), std_lst.size());
  EXPECT_TRUE(std::equal(s21_lst.begin(), s21_lst.end(), std_lst.begin()));
}

TEST(ListReverseTest, ReversePreservesElements) {
  s21::list<int> original = {1, 2, 3, 4, 5};
  s21::list<int> lst = original;

  // Сохраняем копию элементов
  std::vector<int> elements_before(lst.begin(), lst.end());

  lst.reverse();

  std::vector<int> elements_after(lst.begin(), lst.end());

  // Элементы должны сохраниться, только порядок изменился
  std::reverse(elements_before.begin(), elements_before.end());
  EXPECT_EQ(elements_after, elements_before);
}

TEST(ListReverseTest, ReverseThenPushOperations) {
  s21::list<int> lst = {1, 2, 3};

  lst.reverse();  // Становится {3, 2, 1}

  // Операции после реверса должны работать корректно
  lst.push_back(4);   // {3, 2, 1, 4}
  lst.push_front(0);  // {0, 3, 2, 1, 4}

  EXPECT_EQ(lst.size(), 5);
  EXPECT_EQ(lst.front(), 0);
  EXPECT_EQ(lst.back(), 4);

  s21::list<int> expected = {0, 3, 2, 1, 4};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListReverseTest, ReverseEmptyThenAdd) {
  s21::list<int> lst;

  lst.reverse();  // Реверс пустого списка

  EXPECT_TRUE(lst.empty());

  // Добавляем элементы после реверса пустого списка
  lst.push_back(1);
  lst.push_back(2);
  lst.push_back(3);

  EXPECT_EQ(lst.size(), 3);

  // Проверяем что список работает нормально
  s21::list<int> expected = {1, 2, 3};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}