#include <gtest/gtest.h>
#include <time.h>

#include <map>

#include "../includes/s21_map.h"
TEST(MapTest, Constructor_default) {
  s21::map<int, int> m;
  EXPECT_EQ(m.size(), 0);
  EXPECT_EQ(m.empty(), 1);

  s21::map<std::string, int> m1;
  EXPECT_EQ(m1.size(), 0);
  EXPECT_EQ(m1.empty(), 1);

  s21::map<int, std::string> m2;
  EXPECT_EQ(m2.size(), 0);
  EXPECT_EQ(m2.empty(), 1);

  s21::map<int, std::pair<int, std::string>> m4;
  EXPECT_EQ(m4.size(), 0);
  EXPECT_EQ(m4.empty(), 1);
}

TEST(MapTest, Constructor_list) {
  std::map<int, int> M({{1, 10}, {1, 20}, {5, 50}, {8, 80}, {0, 10}});
  s21::map<int, int> m({{1, 10}, {1, 20}, {5, 50}, {8, 80}, {0, 10}});
  auto iter = M.begin();
  std::cout << "s21::map\tstd::map" << std::endl;
  for (auto& it : m) {
    EXPECT_EQ(it.first, iter->first);
    EXPECT_EQ(it.second, iter->second);
    std::cout << it.first << " - " << it.second << "\t  ::\t" << iter->first
              << " - " << iter->second << std::endl;
    iter++;
  }
  EXPECT_EQ(m.size(), M.size());
  EXPECT_EQ(m.empty(), M.empty());

  std::map<int, std::string> M1(
      {{1, "apple"}, {1, "APPLE"}, {5, "bread"}, {8, "salt"}, {0, "sugar"}});
  s21::map<int, std::string> m1(
      {{1, "apple"}, {1, "APPLE"}, {5, "bread"}, {8, "salt"}, {0, "sugar"}});
  auto iter1 = M1.begin();
  std::cout << "s21::map\tstd::map" << std::endl;
  for (auto& it : m1) {
    EXPECT_EQ(it.first, iter1->first);
    EXPECT_EQ(it.second, iter1->second);
    std::cout << it.first << " - " << it.second << "\t  ::\t" << iter1->first
              << " - " << iter1->second << std::endl;
    iter1++;
  }
  EXPECT_EQ(m1.size(), M1.size());
  EXPECT_EQ(m1.empty(), M1.empty());

  std::map<std::string, int> M2({{"apple", 70},
                                 {"APPLE", 70},
                                 {"bread", 50},
                                 {"salt", 10},
                                 {"sugar", 60},
                                 {"sugar", 70}});
  s21::map<std::string, int> m2({{"apple", 70},
                                 {"APPLE", 70},
                                 {"bread", 50},
                                 {"salt", 10},
                                 {"sugar", 60},
                                 {"sugar", 70}});
  auto iter2 = M2.begin();
  std::cout << "s21::map\tstd::map" << std::endl;
  for (auto& it : m2) {
    EXPECT_EQ(it.first, iter2->first);
    EXPECT_EQ(it.second, iter2->second);
    std::cout << it.first << " - " << it.second << "\t  ::\t" << iter2->first
              << " - " << iter2->second << std::endl;
    iter2++;
  }
  EXPECT_EQ(m2.size(), 5);
  EXPECT_EQ(m2.empty(), false);
}

TEST(MapTest, Constructors_copy_move_op) {
  s21::map<int, std::string> M(
      {{1, "apple"}, {1, "APPLE"}, {5, "bread"}, {8, "salt"}, {0, "sugar"}});
  s21::map<int, std::string> m = M;
  auto iter = M.begin();
  std::cout << "copy\torig" << std::endl;
  for (auto& it : m) {
    EXPECT_EQ(it.first, iter->first);
    EXPECT_EQ(it.second, iter->second);
    std::cout << it.first << " - " << it.second << "\t  ::\t" << iter->first
              << " - " << iter->second << std::endl;
    iter++;
  }
  EXPECT_EQ(m.size(), M.size());
  EXPECT_EQ(m.empty(), M.empty());

  s21::map<int, std::string> m1 = std::move(M);
  EXPECT_EQ(m1.size(), 4);
  EXPECT_EQ(m1.empty(), false);
  EXPECT_EQ(M.empty(), true);
  EXPECT_EQ(M.size(), 0);

  s21::map<int, std::string> m2 = std::move(M);
  EXPECT_EQ(m2.size(), 0);
  EXPECT_EQ(m2.empty(), true);
  EXPECT_EQ(M.empty(), true);
  EXPECT_EQ(M.size(), 0);

  m2 = std::move(m);
  for (auto& it : m) {
    EXPECT_EQ(it.first, iter->first);
    EXPECT_EQ(it.second, iter->second);
  }
  EXPECT_EQ(m2.size(), 4);
  EXPECT_EQ(m2.empty(), false);
  EXPECT_EQ(m.empty(), true);
  EXPECT_EQ(m.size(), 0);

  s21::map<int, std::string> M1({{8, "apple"},
                                 {2, "banana"},
                                 {3, "bread"},
                                 {4, "orange"},
                                 {7, "limone"},
                                 {10, "ananas"},
                                 {11, "fruit"}});
  M1 = std::move(M1);
  EXPECT_EQ(M1.size(), 7);
  EXPECT_EQ(M1.empty(), false);

  s21::map<int, std::string> M2({{10, "apple"}});
  M2 = std::move(M1);
  EXPECT_EQ(M2.size(), 7);
  EXPECT_EQ(M2.empty(), false);
}

TEST(MapTest, ElementAccess) {
  std::map<int, std::string> M({{8, "apple"},
                                {2, "banana"},
                                {3, "bread"},
                                {4, "orange"},
                                {7, "limone"},
                                {10, "ananas"},
                                {11, "fruit"}});
  s21::map<int, std::string> m({{8, "apple"},
                                {2, "banana"},
                                {3, "bread"},
                                {4, "orange"},
                                {7, "limone"},
                                {10, "ananas"},
                                {11, "fruit"}});
  EXPECT_EQ(m.size(), M.size());
  EXPECT_EQ(m.size(), 7);
  EXPECT_EQ(m[2], M[2]);
  EXPECT_EQ(m[0], M[0]);
  EXPECT_EQ(m.size(), M.size());
  EXPECT_EQ(m.size(), 8);

  EXPECT_EQ(m.at(8), M.at(8));
  EXPECT_THROW(m.at(12), std::out_of_range);
}

TEST(MapTest, Iterator_begin_end_max_size_lookup) {
  std::map<int, std::string> M({{8, "apple"},
                                {2, "banana"},
                                {3, "bread"},
                                {4, "orange"},
                                {7, "limone"},
                                {10, "ananas"},
                                {11, "fruit"}});
  s21::map<int, std::string> m({{8, "apple"},
                                {2, "banana"},
                                {3, "bread"},
                                {4, "orange"},
                                {7, "limone"},
                                {10, "ananas"},
                                {11, "fruit"}});
  auto iter_M = M.begin();
  auto iter_m = m.begin();
  EXPECT_EQ(iter_m->first, iter_M->first);
  EXPECT_EQ(iter_m->second, iter_M->second);
  EXPECT_EQ(m.end(), nullptr);
  EXPECT_GT(m.max_size(), 0);
  EXPECT_EQ(m.contains(11), true);
  EXPECT_EQ(m.contains(111), false);
}

TEST(MapTest, Modifiers) {
  std::map<int, std::string> M({{8, "apple"},
                                {2, "banana"},
                                {3, "bread"},
                                {4, "orange"},
                                {7, "limone"},
                                {10, "ananas"},
                                {11, "fruit"}});
  s21::map<int, std::string> m({{8, "apple"},
                                {2, "banana"},
                                {3, "bread"},
                                {4, "orange"},
                                {7, "limone"},
                                {10, "ananas"},
                                {11, "fruit"}});
  EXPECT_EQ(m.empty(), 0);

  m.insert({8, "aaaaaaa"});
  EXPECT_EQ(m.size(), 7);
  EXPECT_EQ(m[8], "apple");
  m.insert({0, "aaaaaaa"});
  EXPECT_EQ(m.size(), 8);
  EXPECT_EQ(m[0], "aaaaaaa");

  m.insert(0, "bbbbb");
  EXPECT_EQ(m.size(), 8);
  EXPECT_EQ(m[0], "aaaaaaa");
  m.insert(1, "");
  EXPECT_EQ(m.size(), 9);
  EXPECT_EQ(m[1], "");

  m.insert_or_assign(3, "BREAD");
  EXPECT_EQ(m.size(), 9);
  EXPECT_EQ(m.at(3), "BREAD");
  m.insert_or_assign(15, "empty");
  EXPECT_EQ(m.size(), 10);
  EXPECT_EQ(m.at(15), "empty");

  M.insert({0, "aaaaaaa"});
  M.insert({1, ""});
  M.insert_or_assign(3, "BREAD");
  M.insert_or_assign(15, "empty");
  for (auto iter = M.begin(); iter != M.end();) {
    if (iter->first == 4) {
      M.erase(iter);
      iter = M.end();
    } else {
      iter++;
    }
  }

  m.erase(m.find(4));
  EXPECT_THROW(m.at(12), std::out_of_range);
  EXPECT_EQ(m.size(), 9);
  m.erase(m.find(100));
  EXPECT_EQ(m.size(), 9);

  auto iter = M.begin();
  std::cout << "s21::map\tstd::map" << std::endl;
  for (auto& it : m) {
    EXPECT_EQ(it.first, iter->first);
    EXPECT_EQ(it.second, iter->second);
    std::cout << it.first << " - " << it.second << "\t  ::\t" << iter->first
              << " - " << iter->second << std::endl;
    iter++;
  }

  s21::map<int, std::string> m1(
      {{75, "one"}, {23, "two"}, {49, "three"}, {97, "four"}, {13, "five"}});
  m1.swap(m);
  EXPECT_EQ(m1.size(), 9);
  EXPECT_EQ(m.size(), 5);

  s21::map<int, std::string> m2;
  m2.swap(m1);
  EXPECT_EQ(m2.size(), 9);
  EXPECT_EQ(m2.empty(), false);
  EXPECT_EQ(m1.size(), 0);
  EXPECT_EQ(m1.empty(), true);
  EXPECT_EQ(m2.size(), 9);
  EXPECT_EQ(m1.size(), 0);
  m2.swap(m1);
  EXPECT_EQ(m1.size(), 9);
  EXPECT_EQ(m2.size(), 0);
  m1.swap(m1);
  EXPECT_EQ(m1.size(), 9);

  EXPECT_GT(m.size(), 0);
  EXPECT_EQ(m.empty(), false);
  m.clear();
  EXPECT_EQ(m.empty(), true);
  EXPECT_EQ(m.size(), 0);
  s21::map<int, std::string> mm;
  EXPECT_EQ(mm.empty(), true);
  mm.clear();
  EXPECT_EQ(mm.empty(), true);

  s21::map<int, std::string> a({{10, "one"}, {15, "two"}, {5, "three"}});
  m.merge(mm);
  EXPECT_EQ(m.empty(), 1);
  EXPECT_EQ(mm.empty(), 1);
  EXPECT_EQ(m.size(), 0);
  EXPECT_EQ(mm.size(), 0);

  a.merge(mm);
  EXPECT_EQ(a.empty(), 0);
  EXPECT_EQ(mm.empty(), 1);
  EXPECT_EQ(a.size(), 3);
  EXPECT_EQ(mm.size(), 0);

  m.merge(a);
  EXPECT_EQ(m.empty(), 0);
  EXPECT_EQ(a.empty(), 1);
  EXPECT_EQ(m.size(), 3);
  EXPECT_EQ(a.size(), 0);
  EXPECT_EQ(m.at(5), "three");
  EXPECT_EQ(m.at(10), "one");
  EXPECT_EQ(m.at(15), "two");

  s21::map<int, std::string> b({{20, "four"}});
  a.merge(b);
  EXPECT_EQ(b.empty(), 1);
  EXPECT_EQ(a.contains(20), 1);

  s21::map<int, std::string> c({{20, "seven"}, {0, "five"}, {25, "six"}});
  a.merge(c);
  EXPECT_EQ(a.contains(0), 1);
  EXPECT_EQ(a.contains(20), 1);
  EXPECT_EQ(a.at(20), "four");
  EXPECT_EQ(a.contains(25), 1);
  EXPECT_EQ(c.contains(20), 1);
  EXPECT_EQ(c.contains(0), 0);
  EXPECT_EQ(c.contains(25), 0);
  EXPECT_EQ(c.size(), 1);
  EXPECT_EQ(a.size(), 3);
}

TEST(MapTest, BigTree) {
  srand(time(NULL));
  std::map<int, int> M;
  s21::map<int, int> m;
  int x = 0;
  for (int i = 0; i < 5000; i++) {
    x = rand() % 10;
    M.insert_or_assign(i * x + x, i * x + x);
    m.insert_or_assign(i * x + x, i * x + x);
  }
  std::cout << M.size() << " " << m.size() << std::endl;
  auto iter = M.begin();
  auto iter_m = m.begin();
  int y = 0;
  int size = m.size() - 1;
  for (int i{}; i < size; i++) {
    iter = M.begin();
    iter_m = m.begin();
    for (int ii{}; ii < 1; ii++) {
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
    EXPECT_EQ(it.first, iter->first);
    iter++;
  }
}

TEST(MapTest, Iterators) {
  s21::map<int, std::string> days({{5, "friday"},
                                   {7, "sunday"},
                                   {1, "monday"},
                                   {3, "wednesday"},
                                   {6, "saturday"},
                                   {4, "thursday"},
                                   {2, "tuesday"}});

  s21::MapConstIterator c_it = days.c_begin();
  EXPECT_EQ(c_it->second, "monday");
  c_it++;
  c_it--;
  EXPECT_EQ((c_it++)->second, "monday");
  EXPECT_EQ(c_it->second, "tuesday");
  EXPECT_EQ((++c_it)->second, "wednesday");
  ++c_it;
  ++c_it;
  ++c_it;
  c_it++;
  s21::MapConstIterator c_iter = c_it++;
  EXPECT_EQ(c_it, nullptr);
  c_iter--;
  c_iter--;
  --c_iter;
  --c_iter;
  EXPECT_EQ(c_iter->second, "wednesday");
  --c_iter;
  --c_iter;
  --c_iter;
  EXPECT_EQ(c_iter, nullptr);

  for (s21::MapConstIterator c_it2 = days.c_begin(); c_it2 != days.c_end();
       c_it2++) {
  }

  s21::MapIterator it = days.begin();
  EXPECT_EQ(it->second, "monday");
  it++;
  it--;
  EXPECT_EQ((it++)->second, "monday");
  EXPECT_EQ(it->second, "tuesday");
  EXPECT_EQ((++it)->second, "wednesday");
  ++it;
  ++it;
  ++it;
  it++;
  s21::MapIterator iter = it++;
  EXPECT_EQ(it, nullptr);
  iter--;
  iter--;
  --iter;
  --iter;
  EXPECT_EQ(iter->second, "wednesday");
  --iter;
  --iter;
  --iter;
  EXPECT_EQ(iter, nullptr);

  for (s21::MapIterator it2 = days.begin(); it2 != days.end(); it2++) {
  }
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
