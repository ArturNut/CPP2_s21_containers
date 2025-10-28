#include <gtest/gtest.h>
#include <time.h>

#include <set>

#include "../includes/s21_set.h"

TEST(SetTest, Constructor_default) {
  s21::set<int> m;
  EXPECT_EQ(m.size(), 0);
  EXPECT_EQ(m.empty(), 1);

  s21::set<std::string> m1;
  EXPECT_EQ(m1.size(), 0);
  EXPECT_EQ(m1.empty(), 1);

  s21::set<std::pair<int, std::string>> m4;
  EXPECT_EQ(m4.size(), 0);
  EXPECT_EQ(m4.empty(), 1);
}

TEST(setTest, Constructor_list) {
  std::set<int> M({10, 20, 50, 80, 10});
  s21::set<int> m({10, 20, 50, 80, 10});
  auto iter = M.begin();
  for (auto& it : m) {
    EXPECT_EQ(it, *iter);
    iter++;
  }
  EXPECT_EQ(m.size(), M.size());
  EXPECT_EQ(m.empty(), M.empty());

  std::set<std::string> M1(
      {"apple", "APPLE", "bread", "salt", "sugar", "salt", "salt"});
  s21::set<std::string> m1(
      {"apple", "APPLE", "bread", "salt", "sugar", "salt", "salt"});
  auto iter1 = M1.begin();
  for (auto& it : m1) {
    EXPECT_EQ(it, *iter1);
    iter1++;
  }
  EXPECT_EQ(m1.size(), M1.size());
  EXPECT_EQ(m1.size(), 5);
  EXPECT_EQ(m1.empty(), M1.empty());
}

TEST(setTest, Constructors_copy_move_op) {
  s21::set<std::string> M(
      {"apple", "APPLE", "bread", "salt", "sugar", "salt", "sugar"});
  s21::set<std::string> m = M;
  auto iter = M.begin();
  for (auto& it : m) {
    EXPECT_EQ(it, *iter);
    iter++;
  }
  EXPECT_EQ(m.size(), M.size());
  EXPECT_EQ(m.empty(), M.empty());

  s21::set<std::string> m1 = std::move(M);
  EXPECT_EQ(m1.size(), 5);
  EXPECT_EQ(m1.empty(), false);
  EXPECT_EQ(M.empty(), true);
  EXPECT_EQ(M.size(), 0);

  s21::set<std::string> m2 = std::move(M);
  EXPECT_EQ(m2.size(), 0);
  EXPECT_EQ(m2.empty(), true);
  EXPECT_EQ(M.empty(), true);
  EXPECT_EQ(M.size(), 0);

  m2 = std::move(m);
  for (auto& it : m) {
    EXPECT_EQ(it, *iter);
  }
  EXPECT_EQ(m2.size(), 5);
  EXPECT_EQ(m2.empty(), false);
  EXPECT_EQ(m.empty(), true);
  EXPECT_EQ(m.size(), 0);

  s21::set<int> M1({8, 2, 3, 4, 7, 10, 11, 8, 2});
  M1 = std::move(M1);
  EXPECT_EQ(M1.size(), 7);
  EXPECT_EQ(M1.empty(), false);

  s21::set<int> M2({10});
  M2 = std::move(M1);
  EXPECT_EQ(M2.size(), 7);
  EXPECT_EQ(M2.empty(), false);
}

TEST(setTest, Iterator_begin_end_max_size_lookup_find) {
  std::set<int> M({8, 2, 3, 4, 7, 10, 11});
  s21::set<int> m({8, 2, 3, 4, 7, 10, 11});
  auto iter_M = M.begin();
  auto iter_m = m.begin();
  EXPECT_EQ(*iter_m, *iter_M);
  iter_m++;
  ++iter_m;
  EXPECT_EQ(*iter_m++, 4);
  EXPECT_EQ(*++iter_m, 8);
  iter_m++;
  ++iter_m;
  iter_m++;
  ++iter_m;
  EXPECT_EQ(m.end(), iter_m);
  iter_m = m.begin();
  iter_m--;
  EXPECT_EQ(m.end(), iter_m);
  iter_m = m.begin();
  iter_m++;
  ++iter_m;
  EXPECT_EQ(*iter_m--, 4);
  EXPECT_EQ(*--iter_m, 2);
  EXPECT_GT(m.max_size(), 0);
  EXPECT_EQ(m.contains(11), true);
  EXPECT_EQ(m.contains(111), false);
  EXPECT_EQ(*(m.find(7)), 7);
}

TEST(SetTest, Clear) {
  s21::set<std::string> m(
      {"apple", "banana", "bread", "orange", "limone", "ananas", "fruit"});
  m.clear();
  EXPECT_EQ(m.empty(), true);
  EXPECT_EQ(m.size(), 0);
  EXPECT_EQ(m.begin(), m.end());
  s21::set<std::string> M;
  M.clear();
  EXPECT_EQ(m.empty(), true);
  EXPECT_EQ(m.size(), 0);
  EXPECT_EQ(m.begin(), m.end());
}

TEST(SetTest, insert) {
  s21::set<std::string> m(
      {"apple", "banana", "bread", "orange", "limone", "ananas", "fruit"});
  auto pair = m.insert("banana");
  EXPECT_FALSE(pair.second);
  EXPECT_EQ(m.size(), 7);
  pair = m.insert("avacado");
  EXPECT_TRUE(pair.second);
  EXPECT_EQ(m.size(), 8);

  s21::set<int> M;
  auto pair_ = M.insert(5);
  EXPECT_EQ(M.size(), 1);
  EXPECT_TRUE(pair_.second);
}

TEST(SetTest, erase) {
  s21::set<std::string> m(
      {"apple", "banana", "bread", "orange", "limone", "pineapple", "avacado"});
  m.erase(m.find("bread"));
  EXPECT_EQ(m.size(), 6);
  m.erase(m.find("aaaaa"));
  EXPECT_EQ(m.size(), 6);
  EXPECT_EQ(m.find("aaaaa"), m.end());

  s21::set<int> M;
  M.erase(M.find(5));
  EXPECT_EQ(M.size(), 0);
  EXPECT_TRUE(M.empty());
}

TEST(SetTest, swap) {
  s21::set<std::string> m(
      {"apple", "banana", "bread", "orange", "limone", "pineapple", "fruit"});
  s21::set<std::string> c_m(m);
  s21::set<std::string> M({"apple", "limone"});
  m.swap(M);
  EXPECT_EQ(m.size(), 2);
  EXPECT_EQ(M.size(), 7);
  auto it = c_m.begin();
  for (auto& i : M) {
    EXPECT_EQ(i, *it);
    it++;
  }

  s21::set<std::string> a;
  s21::set<std::string> b;
  b.swap(a);
  EXPECT_TRUE(a.empty());
  EXPECT_TRUE(b.empty());
  EXPECT_EQ(a.size(), 0);
  EXPECT_EQ(b.size(), 0);

  s21::set<int> a1({0});
  s21::set<int> b1;
  b1.swap(a1);
  EXPECT_TRUE(a1.empty());
  EXPECT_FALSE(b1.empty());
  EXPECT_EQ(a1.size(), 0);
  EXPECT_EQ(b1.size(), 1);

  s21::set<int> a2;
  s21::set<int> b2({5, 9});
  b2.swap(a2);
  EXPECT_FALSE(a2.empty());
  EXPECT_TRUE(b2.empty());
  EXPECT_EQ(a2.size(), 2);
  EXPECT_EQ(b2.size(), 0);

  s21::set<int> a3({7, 3, 1});
  a3.swap(a3);
  EXPECT_FALSE(a3.empty());
  EXPECT_EQ(a3.size(), 3);
}

TEST(SetTest, merge) {
  s21::set<std::string> m(
      {"apple", "banana", "bread", "orange", "limone", "pineapple", "fruit"});
  s21::set<std::string> c_m({"apple", "banana", "bread", "orange", "limone",
                             "pineapple", "fruit", "tomato"});
  s21::set<std::string> M({"apple", "limone", "tomato"});
  m.merge(M);
  EXPECT_EQ(m.size(), 8);
  EXPECT_EQ(M.size(), 2);
  auto it = c_m.begin();
  for (auto& i : m) {
    EXPECT_EQ(i, *it);
    it++;
  }
  it = M.begin();
  EXPECT_EQ(*it++, "apple");
  EXPECT_EQ(*it++, "limone");
  EXPECT_EQ(it, M.end());

  s21::set<std::string> a;
  s21::set<std::string> b;
  b.merge(a);
  EXPECT_TRUE(a.empty());
  EXPECT_TRUE(b.empty());
  EXPECT_EQ(a.size(), 0);
  EXPECT_EQ(b.size(), 0);

  s21::set<int> a1({0});
  s21::set<int> b1;
  b1.merge(a1);
  EXPECT_TRUE(a1.empty());
  EXPECT_FALSE(b1.empty());
  EXPECT_EQ(a1.size(), 0);
  EXPECT_EQ(b1.size(), 1);

  s21::set<int> a2;
  s21::set<int> b2({5, 9});
  b2.merge(a2);
  EXPECT_TRUE(a2.empty());
  EXPECT_FALSE(b2.empty());
  EXPECT_EQ(a2.size(), 0);
  EXPECT_EQ(b2.size(), 2);

  s21::set<int> a3({7, 3, 1});
  a3.merge(a3);
  EXPECT_FALSE(a3.empty());
  EXPECT_EQ(a3.size(), 3);

  s21::set<int> a4({4});
  s21::set<int> b4({5, 9});
  b4.merge(a4);
  EXPECT_TRUE(a4.empty());
  EXPECT_FALSE(b4.empty());
  EXPECT_EQ(a4.size(), 0);
  EXPECT_EQ(b4.size(), 3);
}

TEST(setTest, BigTree) {
  srand(time(NULL));
  std::set<int> M;
  s21::set<int> m;
  int x = 0;
  for (int i = 0; i < 5000; i++) {
    x = rand() % 10;
    M.insert(i * x + x);
    m.insert(i * x + x);
  }
  auto iter = M.begin();
  auto iter_m = m.begin();
  int y = 0;
  int size = m.size() - 100;
  for (int i{}; i < size; i++) {
    iter = M.begin();
    iter_m = m.begin();
    x = rand() % 10;
    for (int ii{}; ii < x; ii++) {
      iter++;
      iter_m++;
    }
    M.erase(iter);
    m.erase(iter_m);
    y++;
  }
  EXPECT_EQ(m.size(), M.size());
  iter = M.begin();
  for (auto it : m) {
    EXPECT_EQ(it, *iter);
    iter++;
  }
}

TEST(setTest, ConstIterators) {
  s21::set<std::string> days({"friday", "sunday", "monday", "wednesday",
                              "saturday", "thursday", "tuesday"});

  s21::SetConstIterator c_it = days.c_begin();
  EXPECT_EQ(*c_it, "friday");
  c_it++;
  c_it--;
  EXPECT_EQ(*c_it++, "friday");
  EXPECT_EQ(*c_it, "monday");
  EXPECT_EQ(*++c_it, "saturday");
  ++c_it;
  ++c_it;
  ++c_it;
  c_it++;
  s21::SetConstIterator c_iter = c_it++;
  EXPECT_EQ(c_it, days.c_end());
  c_iter--;
  c_iter--;
  --c_iter;
  --c_iter;
  EXPECT_EQ(*c_iter, "saturday");
  --c_iter;
  --c_iter;
  --c_iter;
  EXPECT_EQ(c_iter, days.c_end());

  for (s21::SetConstIterator c_it2 = days.c_begin(); c_it2 != days.c_end();
       c_it2++) {
  }
}

TEST(SetTest, Insert_Many) {
  s21::set<int> m;
  std::vector<std::pair<s21::SetIterator<int>, bool>> result;
  result =
      m.insert_many(4, 3, 8, 99, 55, 74, 63, 15, 0, 15, 19, 22, 28, 92, 45);
  std::set<int> M({4, 3, 8, 99, 55, 74, 63, 15, 0, 15, 19, 22, 28, 92, 45});
  auto iter = M.begin();
  for (auto& it : m) {
    EXPECT_EQ(it, *iter);
    iter++;
  }
  EXPECT_EQ(m.size(), 14);
  m.insert_many();
  EXPECT_EQ(m.size(), 14);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
