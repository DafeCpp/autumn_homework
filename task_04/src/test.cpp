#include <gtest/gtest.h>

#include <cstdint>

#include "graph.hpp"

void ExpectDistances(
    const std::optional<std::vector<std::vector<int64_t>>>& dist,
    const std::optional<std::vector<std::vector<int64_t>>>& expected) {
  if (!expected) {
    EXPECT_TRUE(!dist);
    return;
  }
  for (size_t i = 0; i < expected->size(); ++i) {
    for (size_t j = 0; j < (*expected)[i].size(); ++j) {
      int64_t got = (*dist)[i][j];
      int64_t want = (*expected)[i][j];
      if (want == Graph::kInf)
        ASSERT_EQ(got, Graph::kInf);
      else
        EXPECT_EQ(got, want);
    }
  }
}

TEST(JohnsonGraph, SingleVertexNoEdges) {
  Graph g(1, {});
  ExpectDistances(g.distances, std::vector<std::vector<int64_t>>{{0}});
}

TEST(JohnsonGraph, TwoVerticesNoEdges) {
  Graph g(2, {});
  ExpectDistances(g.distances, std::vector<std::vector<int64_t>>{
                                   {0, Graph::kInf}, {Graph::kInf, 0}});
}

TEST(JohnsonGraph, SingleVertexNegativeLoop) {
  std::vector<Edge> edges = {{0, 0, -5}};
  Graph g(1, edges);
  ExpectDistances(g.distances, std::nullopt);
}

TEST(JohnsonGraph, SingleVertexPositiveLoop) {
  std::vector<Edge> edges = {{0, 0, 7}};
  Graph g(1, edges);
  ExpectDistances(g.distances, std::vector<std::vector<int64_t>>{{0}});
}

TEST(JohnsonGraph, SimpleChain) {
  std::vector<Edge> edges = {{0, 1, 1}, {1, 2, 2}};
  Graph g(3, edges);
  ExpectDistances(
      g.distances,
      std::vector<std::vector<int64_t>>{
          {0, 1, 3}, {Graph::kInf, 0, 2}, {Graph::kInf, Graph::kInf, 0}});
}

TEST(JohnsonGraph, SimpleCyclePositive) {
  std::vector<Edge> edges = {{0, 1, 1}, {1, 2, 2}, {2, 0, 3}};
  Graph g(3, edges);
  ExpectDistances(g.distances, std::vector<std::vector<int64_t>>{
                                   {0, 1, 3}, {5, 0, 2}, {3, 4, 0}});
}

TEST(JohnsonGraph, SimpleCycleNegative) {
  std::vector<Edge> edges = {{0, 1, 1}, {1, 2, 2}, {2, 0, -4}};
  Graph g(3, edges);
  ExpectDistances(g.distances, std::nullopt);
}

TEST(JohnsonGraph, DisconnectedComponents) {
  std::vector<Edge> edges = {{0, 1, 5}, {2, 3, 7}};
  Graph g(4, edges);
  ExpectDistances(g.distances, std::vector<std::vector<int64_t>>{
                                   {0, 5, Graph::kInf, Graph::kInf},
                                   {Graph::kInf, 0, Graph::kInf, Graph::kInf},
                                   {Graph::kInf, Graph::kInf, 0, 7},
                                   {Graph::kInf, Graph::kInf, Graph::kInf, 0}});
}

TEST(JohnsonGraph, MultipleEdgesSameDirection) {
  std::vector<Edge> edges = {{0, 1, 5}, {0, 1, 2}};
  Graph g(2, edges);
  ExpectDistances(g.distances,
                  std::vector<std::vector<int64_t>>{{0, 2}, {Graph::kInf, 0}});
}

TEST(JohnsonGraph, MultipleEdgesWithNegative) {
  std::vector<Edge> edges = {{0, 1, 3}, {0, 1, -1}};
  Graph g(2, edges);
  ExpectDistances(g.distances,
                  std::vector<std::vector<int64_t>>{{0, -1}, {Graph::kInf, 0}});
}

TEST(JohnsonGraph, NegativeEdgesNoCycle) {
  std::vector<Edge> edges = {{0, 1, -5}, {1, 2, -3}, {0, 2, 0}};
  Graph g(3, edges);
  ExpectDistances(
      g.distances,
      std::vector<std::vector<int64_t>>{
          {0, -5, -8}, {Graph::kInf, 0, -3}, {Graph::kInf, Graph::kInf, 0}});
}

TEST(JohnsonGraph, ZeroWeightCycle) {
  std::vector<Edge> edges = {{0, 1, 1}, {1, 2, -1}, {2, 0, 0}};
  Graph g(3, edges);
  ExpectDistances(g.distances, std::vector<std::vector<int64_t>>{
                                   {0, 1, 0}, {-1, 0, -1}, {0, 1, 0}});
}

TEST(JohnsonGraph, PositiveSelfLoop) {
  std::vector<Edge> edges = {{0, 0, 10}, {0, 1, 3}};
  Graph g(2, edges);
  ExpectDistances(g.distances,
                  std::vector<std::vector<int64_t>>{{0, 3}, {Graph::kInf, 0}});
}

TEST(JohnsonGraph, ZeroSelfLoop) {
  std::vector<Edge> edges = {{0, 0, 0}, {0, 1, 2}};
  Graph g(2, edges);
  ExpectDistances(g.distances,
                  std::vector<std::vector<int64_t>>{{0, 2}, {Graph::kInf, 0}});
}

TEST(JohnsonGraph, NegativeSelfLoop) {
  std::vector<Edge> edges = {{1, 1, -1}};
  Graph g(2, edges);
  ExpectDistances(g.distances, std::nullopt);
}

TEST(JohnsonGraph, TwoNegativeCycles) {
  std::vector<Edge> edges = {{0, 1, -1}, {1, 0, -1}, {2, 3, -2}, {3, 2, -2}};
  Graph g(4, edges);
  ExpectDistances(g.distances, std::nullopt);
}

TEST(JohnsonGraph, LargeWeightsExactOutput) {
  std::vector<Edge> edges = {
      {0, 1, 1000000},
      {1, 2, 1},
  };
  Graph g(3, edges);
  ASSERT_TRUE(g.distances.has_value());
  EXPECT_EQ((*g.distances)[0], (std::vector<int64_t>{0, 1000000, 1000001}));
}
