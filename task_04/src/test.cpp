#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <vector>

#include "johnson.hpp"

namespace task_04 {
namespace {

// Эталонный Флойд-Уоршелл для сверки ответов в тестах на небольших графах.
DistanceMatrix FloydReference(int n, const std::vector<Edge>& edges) {
  DistanceMatrix dist(n + 1, std::vector<std::int64_t>(n + 1, kInf));
  for (int i = 1; i <= n; ++i) {
    dist[i][i] = 0;
  }
  for (const auto& edge : edges) {
    dist[edge.from][edge.to] = std::min(dist[edge.from][edge.to], edge.weight);
  }
  for (int k = 1; k <= n; ++k) {
    for (int i = 1; i <= n; ++i) {
      if (dist[i][k] == kInf) {
        continue;
      }
      for (int j = 1; j <= n; ++j) {
        if (dist[k][j] == kInf) {
          continue;
        }
        dist[i][j] = std::min(dist[i][j], dist[i][k] + dist[k][j]);
      }
    }
  }
  return dist;
}

TEST(Johnson, LectureExampleWithNegativeEdge) {
  const std::vector<Edge> edges = {
      {1, 2, 2}, {1, 3, 5}, {3, 2, -4}, {2, 4, 3}, {3, 4, 6}};
  const auto res = JohnsonAllPairsShortestPaths(4, edges);
  ASSERT_TRUE(res.has_value());
  EXPECT_EQ((*res)[1], (std::vector<std::int64_t>{kInf, 0, 1, 5, 4}));
  EXPECT_EQ((*res)[2], (std::vector<std::int64_t>{kInf, kInf, 0, kInf, 3}));
  EXPECT_EQ((*res)[3], (std::vector<std::int64_t>{kInf, kInf, -4, 0, -1}));
  EXPECT_EQ((*res)[4], (std::vector<std::int64_t>{kInf, kInf, kInf, kInf, 0}));
}

TEST(Johnson, NegativeCycleDetected) {
  const std::vector<Edge> edges = {{1, 2, 1}, {2, 3, -2}, {3, 1, -1}};
  EXPECT_FALSE(JohnsonAllPairsShortestPaths(3, edges).has_value());
}

TEST(Johnson, IsolatedNegativeCycleDetected) {
  const std::vector<Edge> edges = {{1, 2, 1}, {2, 3, 2}, {4, 5, -3}, {5, 4, 2}};
  EXPECT_FALSE(JohnsonAllPairsShortestPaths(5, edges).has_value());
}

TEST(Johnson, NegativeSelfLoopIsNegativeCycle) {
  EXPECT_FALSE(JohnsonAllPairsShortestPaths(2, {{1, 1, -1}}).has_value());
}

TEST(Johnson, ZeroWeightCycleIsAllowed) {
  const std::vector<Edge> edges = {{1, 2, 1}, {2, 3, -1}, {3, 1, 0}};
  const auto res = JohnsonAllPairsShortestPaths(3, edges);
  ASSERT_TRUE(res.has_value());
  EXPECT_EQ(*res, FloydReference(3, edges));
}

TEST(Johnson, ParallelEdgesAndNonNegativeLoops) {
  const std::vector<Edge> edges = {
      {1, 2, 5}, {1, 2, -1}, {2, 3, 2}, {2, 2, 0}, {3, 3, 7}};
  const auto res = JohnsonAllPairsShortestPaths(3, edges);
  ASSERT_TRUE(res.has_value());
  EXPECT_EQ(*res, FloydReference(3, edges));
}

TEST(Johnson, DisconnectedComponentsWithInf) {
  const std::vector<Edge> edges = {{1, 2, -3}, {3, 4, 7}};
  const auto res = JohnsonAllPairsShortestPaths(4, edges);
  ASSERT_TRUE(res.has_value());
  EXPECT_EQ((*res)[1][2], -3);
  EXPECT_EQ((*res)[1][3], kInf);
  EXPECT_EQ((*res)[3][4], 7);
  EXPECT_EQ((*res)[4][1], kInf);
}

TEST(Johnson, SingleVertex) {
  const auto res = JohnsonAllPairsShortestPaths(1, {});
  ASSERT_TRUE(res.has_value());
  EXPECT_EQ((*res)[1][1], 0);
}

TEST(Johnson, MatchesFloydOnComplexGraph) {
  const std::vector<Edge> edges = {
      {1, 4, -16}, {2, 7, 10}, {2, 4, -4}, {7, 1, 17},  {4, 1, 29},
      {1, 4, -16}, {3, 5, -8}, {3, 2, -7}, {3, 2, -10}, {6, 2, -23},
      {1, 4, -2},  {7, 6, 42}, {8, 6, 20}, {4, 3, 29},  {2, 5, 10},
      {6, 8, -2},  {2, 2, 13}, {3, 6, 13}, {8, 7, -16}, {2, 6, 35}};
  const auto res = JohnsonAllPairsShortestPaths(8, edges);
  ASSERT_TRUE(res.has_value());
  EXPECT_EQ(*res, FloydReference(8, edges));
}

TEST(Johnson, InvalidInputThrows) {
  EXPECT_THROW(JohnsonAllPairsShortestPaths(0, {}), std::invalid_argument);
  EXPECT_THROW(JohnsonAllPairsShortestPaths(2, {{0, 1, 1}}),
               std::invalid_argument);
  EXPECT_THROW(JohnsonAllPairsShortestPaths(2, {{1, 3, 1}}),
               std::invalid_argument);
}

}  // namespace
}  // namespace task_04