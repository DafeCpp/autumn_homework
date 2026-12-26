#include <gtest/gtest.h>

#include <cstdint>
#include <vector>

#include "johnson.hpp"

TEST(JohnsonTest, Sample1LectureGraphWithNegativeEdgesAndInf) {
  int n = 4;
  std::vector<Edge> edges = {
      {0, 1, 2}, {0, 2, 5}, {2, 1, -4}, {1, 3, 3}, {2, 3, 6}};

  std::vector<std::vector<int64_t>> actual;
  ASSERT_TRUE(Johnson(n, edges, actual));

  std::vector<std::vector<int64_t>> expected = {{0, 1, 5, 4},
                                                {kInf, 0, kInf, 3},
                                                {kInf, -4, 0, -1},
                                                {kInf, kInf, kInf, 0}};

  EXPECT_EQ(actual, expected);
}

TEST(JohnsonTest, Sample2NegativeCycle) {
  int n = 3;
  std::vector<Edge> edges = {{0, 1, 1}, {1, 2, -2}, {2, 0, -1}};

  std::vector<std::vector<int64_t>> dist;
  EXPECT_FALSE(Johnson(n, edges, dist));
}

TEST(JohnsonTest, IsolatedNegativeCycle) {
  int n = 5;
  std::vector<Edge> edges = {
      {0, 1, 2},
      {1, 2, 3},  // обычная компонента
      {3, 4, 1},
      {4, 3, -3}  // изолированный отрицательный цикл
  };

  std::vector<std::vector<int64_t>> dist;
  EXPECT_FALSE(Johnson(n, edges, dist));
}

TEST(JohnsonTest, NegativeSelfLoop) {
  int n = 3;
  std::vector<Edge> edges = {{0, 1, 5}, {1, 1, -1}, {1, 2, 2}};

  std::vector<std::vector<int64_t>> dist;
  EXPECT_FALSE(Johnson(n, edges, dist));
}

TEST(JohnsonTest, ZeroWeightCycleIsValid) {
  int n = 3;
  std::vector<Edge> edges = {{0, 1, 4}, {1, 2, -6}, {2, 0, 2}};

  std::vector<std::vector<int64_t>> actual;
  ASSERT_TRUE(Johnson(n, edges, actual));

  std::vector<std::vector<int64_t>> expected = {
      {0, 4, -2}, {-4, 0, -6}, {2, 6, 0}};

  EXPECT_EQ(actual, expected);
}

TEST(JohnsonTest, ParallelEdgesAndNonNegativeLoops) {
  int n = 3;
  std::vector<Edge> edges = {
      {0, 1, 10}, {0, 1, 3}, {0, 1, 7},  // кратные дуги: лучшая 3
      {0, 0, 0},  {1, 1, 5},  // нулевая и положительная петли
      {1, 2, -2}, {0, 2, 5}};

  std::vector<std::vector<int64_t>> actual;
  ASSERT_TRUE(Johnson(n, edges, actual));

  std::vector<std::vector<int64_t>> expected = {
      {0, 3, 1}, {kInf, 0, -2}, {kInf, kInf, 0}};

  EXPECT_EQ(actual, expected);
}

TEST(JohnsonTest, SingleVertexGraph) {
  std::vector<std::vector<int64_t>> dist1;
  ASSERT_TRUE(Johnson(1, {}, dist1));
  std::vector<std::vector<int64_t>> expected = {{0}};
  EXPECT_EQ(dist1, expected);

  std::vector<std::vector<int64_t>> dist2;
  ASSERT_TRUE(Johnson(1, {{0, 0, 4}}, dist2));
  EXPECT_EQ(dist2, expected);
}

TEST(JohnsonTest, LargeWeights64Bit) {
  int n = 4;
  std::vector<Edge> edges = {
      {0, 1, 1000000}, {1, 2, -1000000}, {2, 3, -1000000}, {0, 3, 1000000}};

  std::vector<std::vector<int64_t>> actual;
  ASSERT_TRUE(Johnson(n, edges, actual));

  std::vector<std::vector<int64_t>> expected = {{0, 1000000, 0, -1000000},
                                                {kInf, 0, -1000000, -2000000},
                                                {kInf, kInf, 0, -1000000},
                                                {kInf, kInf, kInf, 0}};

  EXPECT_EQ(actual, expected);
}
