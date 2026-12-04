#include <gtest/gtest.h>

#include <vector>

#include "task2.hpp"

std::vector<std::vector<int>> BuildGraph(
    int n, const std::vector<std::pair<int, int>>& edges) {
  std::vector<std::vector<int>> graph(n + 1);
  for (const auto& [from, to] : edges) {
    graph[from].push_back(to);
  }
  return graph;
}

TEST(StrongConnectivityTest, SampleTest) {
  // 1 -> 2 (1 исток, 1 сток)
  auto graph = BuildGraph(2, {{1, 2}});
  ASSERT_EQ(solve(2, graph), 1);
}

TEST(StrongConnectivityTest, SingleVertex) {
  auto graph = BuildGraph(1, {});
  ASSERT_EQ(solve(1, graph), 0);
}

TEST(StrongConnectivityTest, AlreadyStronglyConnected) {
  // Цикл 1 -> 2 -> 3 -> 1
  auto graph = BuildGraph(3, {{1, 2}, {2, 3}, {3, 1}});
  ASSERT_EQ(solve(3, graph), 0);
}

TEST(StrongConnectivityTest, IsolatedVertices) {
  // 4 вершины без дорог: 4 истока и 4 стока
  auto graph = BuildGraph(4, {});
  ASSERT_EQ(solve(4, graph), 4);
}

TEST(StrongConnectivityTest, TwoDisjointCycles) {
  auto graph = BuildGraph(4, {{1, 2}, {2, 1}, {3, 4}, {4, 3}});
  ASSERT_EQ(solve(4, graph), 2);
}

TEST(StrongConnectivityTest, MoreSourcesThanSinks) {
  auto graph = BuildGraph(4, {{1, 4}, {2, 4}, {3, 4}});
  ASSERT_EQ(solve(4, graph), 3);
}

TEST(StrongConnectivityTest, MoreSinksThanSources) {
  auto graph = BuildGraph(4, {{1, 2}, {1, 3}, {1, 4}});
  ASSERT_EQ(solve(4, graph), 3);
}

TEST(StrongConnectivityTest, LoopsAndMultipleEdges) {
  // Петли (1 -> 1, 2 -> 2) и кратные рёбра (1 -> 2 дважды)
  auto graph = BuildGraph(2, {{1, 1}, {1, 2}, {1, 2}, {2, 2}});
  ASSERT_EQ(solve(2, graph), 1);
}
