#include <gtest/gtest.h>

#include "RMQ.hpp"

TEST(RMQTest, SingleElement) {
  RMQ rmq(std::vector<int>{5});
  EXPECT_EQ(rmq.GetMinimum(0, 0), 5);
}

TEST(RMQTest, SingleElementUpdateThenQuery) {
  RMQ rmq(std::vector<int>{5});
  rmq.UpdateTable(0, -3);
  EXPECT_EQ(rmq.GetMinimum(0, 0), -3);
}

TEST(RMQTest, TwoElements) {
  RMQ rmq(std::vector<int>{7, 2});
  EXPECT_EQ(rmq.GetMinimum(0, 0), 7);
  EXPECT_EQ(rmq.GetMinimum(1, 1), 2);
  EXPECT_EQ(rmq.GetMinimum(0, 1), 2);
}

TEST(RMQTest, BasicArray) {
  RMQ rmq(std::vector<int>{5, 3, 7, 3, 2});
  EXPECT_EQ(rmq.GetMinimum(1, 4), 2);
  EXPECT_EQ(rmq.GetMinimum(0, 2), 3);
  EXPECT_EQ(rmq.GetMinimum(2, 2), 7);
  EXPECT_EQ(rmq.GetMinimum(3, 4), 2);
  EXPECT_EQ(rmq.GetMinimum(0, 4), 2);
}

TEST(RMQTest, IncreasingArray) {
  RMQ rmq(std::vector<int>{1, 2, 3, 4, 5});
  EXPECT_EQ(rmq.GetMinimum(0, 4), 1);
  EXPECT_EQ(rmq.GetMinimum(1, 4), 2);
  EXPECT_EQ(rmq.GetMinimum(2, 4), 3);
  EXPECT_EQ(rmq.GetMinimum(3, 4), 4);
  EXPECT_EQ(rmq.GetMinimum(4, 4), 5);
}

TEST(RMQTest, DecreasingArray) {
  RMQ rmq(std::vector<int>{5, 4, 3, 2, 1});
  EXPECT_EQ(rmq.GetMinimum(0, 4), 1);
  EXPECT_EQ(rmq.GetMinimum(0, 3), 2);
  EXPECT_EQ(rmq.GetMinimum(0, 2), 3);
  EXPECT_EQ(rmq.GetMinimum(0, 1), 4);
  EXPECT_EQ(rmq.GetMinimum(0, 0), 5);
}

TEST(RMQTest, AllEqual) {
  RMQ rmq(std::vector<int>(10, 42));
  EXPECT_EQ(rmq.GetMinimum(0, 9), 42);
  EXPECT_EQ(rmq.GetMinimum(3, 7), 42);
}

TEST(RMQTest, NegativeValues) {
  RMQ rmq(std::vector<int>{-5, -1, -8, -2});
  EXPECT_EQ(rmq.GetMinimum(0, 3), -8);
  EXPECT_EQ(rmq.GetMinimum(0, 1), -5);
  EXPECT_EQ(rmq.GetMinimum(1, 2), -8);
}

TEST(RMQTest, ExtremeValues) {
  RMQ rmq(std::vector<int>{INT_MAX, INT_MIN, 0});
  EXPECT_EQ(rmq.GetMinimum(0, 2), INT_MIN);
  EXPECT_EQ(rmq.GetMinimum(0, 0), INT_MAX);
  EXPECT_EQ(rmq.GetMinimum(2, 2), 0);
}

TEST(RMQTest, UpdateMakesValueSmaller) {
  RMQ rmq(std::vector<int>{5, 3, 7, 3, 2});
  rmq.UpdateTable(2, -1);
  EXPECT_EQ(rmq.GetMinimum(0, 2), -1);
  EXPECT_EQ(rmq.GetMinimum(2, 4), -1);
  EXPECT_EQ(rmq.GetMinimum(0, 4), -1);
  EXPECT_EQ(rmq.GetMinimum(3, 4), 2);
}

TEST(RMQTest, UpdateMakesValueLarger) {
  RMQ rmq(std::vector<int>{5, 3, 7, 3, 2});
  rmq.UpdateTable(1, 10);
  EXPECT_EQ(rmq.GetMinimum(0, 2), 5);
  EXPECT_EQ(rmq.GetMinimum(0, 4), 2);
  EXPECT_EQ(rmq.GetMinimum(1, 1), 10);
}

TEST(RMQTest, MultipleUpdates) {
  RMQ rmq(std::vector<int>{5, 3, 7, 3, 2});
  rmq.UpdateTable(4, 100);
  EXPECT_EQ(rmq.GetMinimum(2, 4), 3);
  rmq.UpdateTable(0, -4);
  EXPECT_EQ(rmq.GetMinimum(0, 4), -4);
  rmq.UpdateTable(0, 0);
  EXPECT_EQ(rmq.GetMinimum(0, 4), 0);
  rmq.UpdateTable(3, 1);
  EXPECT_EQ(rmq.GetMinimum(0, 4), 0);
  EXPECT_EQ(rmq.GetMinimum(3, 4), 1);
}

TEST(RMQTest, UpdateBackToOriginalValue) {
  RMQ rmq(std::vector<int>{5, 3, 7});
  rmq.UpdateTable(1, 3);
  EXPECT_EQ(rmq.GetMinimum(0, 2), 3);
}

TEST(RMQTest, TwoElementsArray) {
  RMQ rmq(std::vector<int>{1, 2});
  EXPECT_EQ(rmq.GetMinimum(0, 1), 1);
  rmq.UpdateTable(0, 5);
  EXPECT_EQ(rmq.GetMinimum(0, 1), 2);
}

TEST(RMQTest, FromTask) {
  RMQ rmq(std::vector<int>{5, 3, 7, 3, 2});
  EXPECT_EQ(rmq.GetMinimum(1, 4), 2);
  rmq.UpdateTable(2, 1);
  EXPECT_EQ(rmq.GetMinimum(0, 2), 1);
  EXPECT_EQ(rmq.GetMinimum(2, 2), 1);
  rmq.UpdateTable(4, 10);
  EXPECT_EQ(rmq.GetMinimum(3, 4), 3);
}