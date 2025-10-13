#include <gtest/gtest.h>

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  // ::testing::GTEST_FLAG(filter) = "S21VectorTest.MoveOperator";
  // ::testing::GTEST_FLAG(filter) = "IteratorTest.*";
  // ::testing::GTEST_FLAG(filter) = "ConstIteratorTest.*";
  // ::testing::GTEST_FLAG(filter) = "QueueTest*";

  return RUN_ALL_TESTS();
}