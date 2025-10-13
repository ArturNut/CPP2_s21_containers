#include <gtest/gtest.h>

#include <algorithm>

#include "../../includes/s21_list.h"

TEST(ListSpliceTest, SpliceEntireListToEmpty) {
  s21::list<int> source = {1, 2, 3};
  s21::list<int> destination;
  EXPECT_TRUE(destination.empty());
  EXPECT_EQ(destination.size(), 0);
  EXPECT_EQ(destination.begin(), s21::list<int>::iterator());
  EXPECT_EQ(destination.end(), s21::list<int>::iterator());

  EXPECT_FALSE(source.empty());
  EXPECT_EQ(source.size(), 3);
  EXPECT_EQ(source.front(), 1);
  EXPECT_EQ(source.back(), 3);

  destination.splice(destination.begin(), source);

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(source.size(), 0);
  EXPECT_EQ(destination.size(), 3);
  EXPECT_EQ(destination.front(), 1);
  EXPECT_EQ(destination.back(), 3);
}

TEST(ListSpliceTest, SpliceEntireListToBeginning) {
  s21::list<int> source = {4, 5, 6};
  s21::list<int> destination = {1, 2, 3};

  destination.splice(destination.begin(), source);

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(destination.size(), 6);

  s21::list<int> expected = {4, 5, 6, 1, 2, 3};
  EXPECT_TRUE(
      std::equal(destination.begin(), destination.end(), expected.begin()));
}

TEST(ListSpliceTest, SpliceEntireListToMiddle) {
  s21::list<int> source = {4, 5};
  s21::list<int> destination = {1, 2, 3, 6};

  auto pos = destination.begin();
  std::advance(pos, 2);  // Позиция перед элементом 3
  EXPECT_EQ(*pos, 3);

  destination.splice(pos, source);

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(destination.size(), 6);

  s21::list<int> expected = {1, 2, 4, 5, 3, 6};

  EXPECT_EQ(*(destination.begin()), 1);
  EXPECT_EQ(*(++destination.begin()), 2);
  EXPECT_EQ(*(++ ++destination.begin()), 4);
  EXPECT_EQ(*(++ ++ ++destination.begin()), 5);
  EXPECT_EQ(*(++ ++ ++ ++destination.begin()), 3);
  EXPECT_EQ(*(++ ++ ++ ++ ++destination.begin()), 6);
  EXPECT_EQ(destination.back(), 6);

  EXPECT_TRUE(
      std::equal(destination.begin(), destination.end(), expected.begin()));
}

TEST(ListSpliceTest, SpliceEntireListToEnd) {
  s21::list<int> source = {4, 5, 6};
  s21::list<int> destination = {1, 2, 3};

  destination.splice(destination.end(), source);

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(destination.size(), 6);

  s21::list<int> expected = {1, 2, 3, 4, 5, 6};
  EXPECT_TRUE(
      std::equal(destination.begin(), destination.end(), expected.begin()));
}

TEST(ListSpliceTest, SpliceSingleElement) {
  s21::list<int> source = {42};
  s21::list<int> destination = {1, 2, 3};

  destination.splice(destination.begin(), source, source.begin());

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(destination.size(), 4);
  EXPECT_EQ(destination.front(), 42);
}

TEST(ListSpliceTest, SpliceElementRange) {
  s21::list<int> source = {1, 2, 3, 4, 5};
  s21::list<int> destination = {10, 20};

  auto first = source.begin();
  std::advance(first, 1);  // Элемент 2
  auto last = source.begin();
  std::advance(last, 4);  // Элемент 5 (не включается)

  EXPECT_EQ(*first, 2);
  EXPECT_EQ(*last, 5);

  destination.splice(destination.end(), source, first, last);

  EXPECT_EQ(source.front(), 1);
  EXPECT_EQ(source.back(), 5);
  EXPECT_EQ(source.size(), 2);  // Остались 1 и 5
  EXPECT_EQ(destination.size(), 5);

  EXPECT_EQ(*(destination.begin()), 10);
  EXPECT_EQ(*(++destination.begin()), 20);
  EXPECT_EQ(*(++ ++destination.begin()), 2);
  EXPECT_EQ(*(++ ++ ++destination.begin()), 3);
  EXPECT_EQ(*(++ ++ ++ ++destination.begin()), 4);

  EXPECT_EQ(*(source.begin()), 1);
  EXPECT_EQ(*(++source.begin()), 5);

  s21::list<int> expected_source = {1, 5};
  s21::list<int> expected_destination = {10, 20, 2, 3, 4};
  EXPECT_TRUE(
      std::equal(source.begin(), source.end(), expected_source.begin()));
  EXPECT_TRUE(std::equal(destination.begin(), destination.end(),
                         expected_destination.begin()));
}

TEST(ListSpliceTest, SpliceFromEmptyList) {
  s21::list<int> source;
  s21::list<int> destination = {1, 2, 3};

  destination.splice(destination.begin(), source);

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(destination.size(), 3);  // Не изменился
}

TEST(ListSpliceTest, SpliceToEmptyListWithRange) {
  s21::list<int> source = {1, 2, 3};
  s21::list<int> destination;

  destination.splice(destination.begin(), source, source.begin(), source.end());

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(destination.size(), 3);
  EXPECT_EQ(destination.front(), 1);
  EXPECT_EQ(destination.back(), 3);
}

TEST(ListSpliceTest, SpliceSelf) {
  s21::list<int> lst = {1, 2, 3, 4, 5};

  // Splice самого в себя - должно остаться без изменений
  lst.splice(lst.begin(), lst);

  EXPECT_EQ(lst.size(), 5);
  s21::list<int> expected = {1, 2, 3, 4, 5};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSpliceTest, SpliceRangeFromSelf) {
  s21::list<int> lst = {1, 2, 3, 4, 5};

  auto first = lst.begin();
  std::advance(first, 1);  // Элемент 2
  auto last = lst.begin();
  std::advance(last, 4);  // Элемент 5

  lst.splice(lst.begin(), lst, first, last);

  EXPECT_EQ(lst.size(), 5);
  s21::list<int> expected = {2, 3, 4, 1, 5};
  EXPECT_TRUE(std::equal(lst.begin(), lst.end(), expected.begin()));
}

TEST(ListSpliceTest, SpliceMultipleTimes) {
  s21::list<int> source1 = {1, 2};
  s21::list<int> source2 = {3, 4};
  s21::list<int> destination = {5, 6};

  destination.splice(destination.begin(), source1);
  destination.splice(destination.end(), source2);

  EXPECT_TRUE(source1.empty());
  EXPECT_TRUE(source2.empty());
  EXPECT_EQ(destination.size(), 6);

  s21::list<int> expected = {1, 2, 5, 6, 3, 4};
  EXPECT_TRUE(
      std::equal(destination.begin(), destination.end(), expected.begin()));
}

TEST(ListSpliceTest, SpliceWithStrings) {
  s21::list<std::string> source = {"hello", "world"};
  s21::list<std::string> destination = {"test"};

  destination.splice(destination.begin(), source);

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(destination.size(), 3);
  EXPECT_EQ(destination.front(), "hello");
  EXPECT_EQ(destination.back(), "test");
}

TEST(ListSpliceTest, IteratorValidityAfterSplice) {
  s21::list<int> source = {1, 2, 3};
  s21::list<int> destination = {4, 5};

  auto source_it = source.begin();
  auto dest_it = destination.begin();
  ++dest_it;  // Указывает на 5

  destination.splice(dest_it, source);

  EXPECT_EQ(*(destination.begin()), 4);
  EXPECT_EQ(*(++destination.begin()), 1);
  EXPECT_EQ(*(++ ++destination.begin()), 2);
  EXPECT_EQ(*(++ ++ ++destination.begin()), 3);
  EXPECT_EQ(*(++ ++ ++ ++destination.begin()), 5);

  // Итераторы должны остаться валидными
  EXPECT_EQ(*source_it, 1);  // Теперь в destination
  EXPECT_EQ(*dest_it, 5);    // Остался на своем месте
}

TEST(ListSpliceTest, SpliceEmptyRange) {
  s21::list<int> source = {1, 2, 3};
  s21::list<int> destination = {4, 5};

  auto first = source.begin();
  auto last = source.begin();  // Пустой диапазон

  destination.splice(destination.begin(), source, first, last);

  EXPECT_EQ(source.size(), 3);       // Не изменился
  EXPECT_EQ(destination.size(), 2);  // Не изменился
}

TEST(ListSpliceTest, SpliceSingleElementToDifferentPosition) {
  s21::list<int> source = {1, 2, 3, 4, 5};
  s21::list<int> destination = {10, 20, 30};

  auto element_to_move = source.begin();
  std::advance(element_to_move, 2);  // Элемент 3

  destination.splice(destination.begin(), source, element_to_move);

  EXPECT_EQ(source.size(), 4);
  EXPECT_EQ(destination.size(), 4);
  EXPECT_EQ(destination.front(), 3);
  EXPECT_EQ(*(++source.begin()), 2);  // Теперь 1,2,4,5
}

TEST(ListSpliceTest, MassSplicePerformance) {
  s21::list<int> source;
  s21::list<int> destination;

  // Заполняем списки
  for (int i = 0; i < 1000; ++i) {
    source.push_back(i);
    destination.push_back(i + 1000);
  }

  destination.splice(destination.begin(), source);

  EXPECT_TRUE(source.empty());
  EXPECT_EQ(destination.size(), 2000);
  EXPECT_EQ(destination.front(), 0);
  EXPECT_EQ(destination.back(), 1999);
}