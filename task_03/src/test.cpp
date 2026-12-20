#include <gtest/gtest.h>

#include <stdexcept>
#include <utility>
#include <vector>

#include "network_analysis.hpp"

namespace task_03 {
namespace {

using BridgeList = std::vector<std::pair<int, int>>;

TEST(NetworkAnalysis, SingleEdge) {
  const auto res = FindCriticalElements(2, {{1, 2}});
  EXPECT_TRUE(res.articulation_points.empty());
  EXPECT_EQ(res.bridges, (BridgeList{{1, 2}}));
}

TEST(NetworkAnalysis, SimpleCycleHasNoCriticalElements) {
  const auto res = FindCriticalElements(4, {{1, 2}, {2, 3}, {3, 4}, {4, 1}});
  EXPECT_TRUE(res.articulation_points.empty());
  EXPECT_TRUE(res.bridges.empty());
}

TEST(NetworkAnalysis, BowGraph) {
  const std::vector<Edge> edges = {{1, 2}, {2, 3}, {3, 1},
                                   {3, 4}, {4, 5}, {5, 3}};
  const auto res = FindCriticalElements(5, edges);
  EXPECT_EQ(res.articulation_points, (std::vector<int>{3}));
  EXPECT_TRUE(res.bridges.empty());
}

TEST(NetworkAnalysis, TwoCyclesConnectedByBridge) {
  const std::vector<Edge> edges = {{1, 2}, {2, 3}, {3, 1}, {3, 4},
                                   {4, 5}, {5, 6}, {6, 4}};
  const auto res = FindCriticalElements(6, edges);
  EXPECT_EQ(res.articulation_points, (std::vector<int>{3, 4}));
  EXPECT_EQ(res.bridges, (BridgeList{{3, 4}}));
}

TEST(NetworkAnalysis, StarGraphRootIsArticulationPoint) {
  const std::vector<Edge> edges = {{1, 2}, {1, 3}, {1, 4}, {1, 5}};
  const auto res = FindCriticalElements(5, edges);
  EXPECT_EQ(res.articulation_points, (std::vector<int>{1}));
  EXPECT_EQ(res.bridges, (BridgeList{{1, 2}, {1, 3}, {1, 4}, {1, 5}}));
}

TEST(NetworkAnalysis, DisconnectedComponents) {
  const std::vector<Edge> edges = {{1, 2}, {2, 3}, {4, 5}, {5, 6}};
  const auto res = FindCriticalElements(6, edges);
  EXPECT_EQ(res.articulation_points, (std::vector<int>{2, 5}));
  EXPECT_EQ(res.bridges, (BridgeList{{1, 2}, {2, 3}, {4, 5}, {5, 6}}));
}

TEST(NetworkAnalysis, MultiEdgesIgnoredPerSpec) {
  const std::vector<Edge> edges = {{1, 2}, {1, 2}, {2, 3}, {2, 3}};
  const auto res = FindCriticalElements(3, edges);
  EXPECT_EQ(res.articulation_points, (std::vector<int>{2}));
  EXPECT_EQ(res.bridges, (BridgeList{{1, 2}, {2, 3}}));
}

TEST(NetworkAnalysis, SelfLoopDoesNotBreakGraph) {
  const std::vector<Edge> edges = {{1, 1}, {1, 2}, {2, 3}};
  const auto res = FindCriticalElements(3, edges);
  EXPECT_EQ(res.articulation_points, (std::vector<int>{2}));
  EXPECT_EQ(res.bridges, (BridgeList{{1, 2}, {2, 3}}));
}

TEST(NetworkAnalysis, DeepChainDoesNotOverflowStack) {
  constexpr int kVertices = 100000;
  std::vector<Edge> edges;
  edges.reserve(kVertices - 1);
  for (int i = 1; i < kVertices; ++i) {
    edges.push_back({i, i + 1});
  }
  const auto res = FindCriticalElements(kVertices, edges);
  EXPECT_EQ(static_cast<int>(res.articulation_points.size()), kVertices - 2);
  EXPECT_EQ(static_cast<int>(res.bridges.size()), kVertices - 1);
}

TEST(NetworkAnalysis, InvalidInputThrows) {
  EXPECT_THROW(FindCriticalElements(0, {}), std::invalid_argument);
  EXPECT_THROW(FindCriticalElements(2, {{0, 1}}), std::invalid_argument);
  EXPECT_THROW(FindCriticalElements(2, {{1, 3}}), std::invalid_argument);
}

}  // namespace
}  // namespace task_03