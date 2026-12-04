#include <gtest/gtest.h>

#include "MST.hpp"

TEST(Test, SingleVertex) {
  std::vector<std::vector<VertexWeight>> graph = {
      {},
  };
  MST mst(0, 0, graph);
  ASSERT_EQ(mst.tree_weight, 0);
}

TEST(Test, DegreeLimit1) {
  std::vector<std::vector<VertexWeight>> graph = {
      {{1, 1}, {2, 4}},
      {{0, 1}, {2, 2}, {3, 3}},
      {{1, 2}, {0, 4}},
      {{1, 3}},
  };
  MST mst(1, 2, graph);
  ASSERT_EQ(mst.tree_weight, 8);
}

TEST(Test, DegreeLimitNotBinding) {
  std::vector<std::vector<VertexWeight>> graph = {
      {{1, 1}, {2, 4}},
      {{0, 1}, {2, 2}, {3, 3}},
      {{1, 2}, {0, 4}},
      {{1, 3}},
  };
  MST mst(1, 3, graph);
  ASSERT_EQ(mst.tree_weight, 6);
}

TEST(Test, ImpossibleTree) {
  std::vector<std::vector<VertexWeight>> graph = {
      {{1, 1}},
      {{0, 1}, {2, 2}, {3, 3}},
      {{1, 2}},
      {{1, 3}},
  };
  MST mst(1, 2, graph);
  ASSERT_EQ(mst.tree_weight, -1);
}

TEST(Test, ImpossibleZeroDegree) {
  std::vector<std::vector<VertexWeight>> graph = {
      {{1, 5}},
      {{0, 5}},
  };
  MST mst(0, 0, graph);
  ASSERT_EQ(mst.tree_weight, -1);
}

TEST(Test, Loop) {
  std::vector<std::vector<VertexWeight>> graph = {
      {{1, 1}, {2, 10}},
      {{0, 1}, {2, 2}},
      {{1, 2}, {0, 10}, {2, 3}},
  };
  MST mst(1, 1, graph);
  ASSERT_EQ(mst.tree_weight, 11);
}

TEST(Test, ParallelEdges) {
  std::vector<std::vector<VertexWeight>> graph = {
      {{1, 5}, {1, 3}},
      {{0, 5}, {0, 3}},
  };
  MST mst(0, 1, graph);
  ASSERT_EQ(mst.tree_weight, 3);
}

TEST(Test, TwoExchanges) {
  std::vector<std::vector<VertexWeight>> graph = {
      {{1, 1}, {2, 2}, {3, 3}},
      {{0, 1}, {2, 4}},
      {{0, 2}, {1, 4}, {3, 4}},
      {{0, 3}, {2, 4}},
  };
  MST mst(0, 1, graph);
  ASSERT_EQ(mst.tree_weight, 9);
}

TEST(Test, ImpossibleAfterExchange) {
  std::vector<std::vector<VertexWeight>> graph = {
      {{1, 1}, {2, 2}, {3, 3}},
      {{0, 1}, {2, 10}},
      {{0, 2}, {1, 10}},
      {{0, 3}},
  };
  MST mst(0, 1, graph);
  ASSERT_EQ(mst.tree_weight, -1);
}

TEST(Test, SIsLeaf) {
  std::vector<std::vector<VertexWeight>> graph = {
      {{1, 1}},
      {{0, 1}, {2, 5}, {3, 9}},
      {{1, 5}, {3, 2}},
      {{1, 9}, {2, 2}},
  };
  MST mst(3, 1, graph);
  ASSERT_EQ(mst.tree_weight, 8);
}

TEST(Test, ExchangeExpensive) {
  std::vector<std::vector<VertexWeight>> graph = {
      {{1, 1}, {2, 5}},
      {{0, 1}, {2, 2}},
      {{1, 2}, {0, 5}},
  };
  MST mst(1, 1, graph);
  ASSERT_EQ(mst.tree_weight, 6);
}

TEST(Test, ExchangeToOtherComponent) {
  std::vector<std::vector<VertexWeight>> graph = {
      {{1, 1}, {2, 2}},
      {{0, 1}, {2, 3}},
      {{0, 2}, {1, 3}, {3, 4}},
      {{2, 4}},
  };
  MST mst(0, 1, graph);
  ASSERT_EQ(mst.tree_weight, 8);
}
