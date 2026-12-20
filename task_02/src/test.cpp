#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "scc.hpp"

namespace task_02 {
namespace {

TEST(Scc, ReadmeExamples) {
  EXPECT_EQ(MinEdgesToStronglyConnect(2, {{1, 2}}), 1);
  EXPECT_EQ(MinEdgesToStronglyConnect(4, {{1, 2}, {3, 2}, {2, 4}}), 2);
  EXPECT_EQ(MinEdgesToStronglyConnect(5, {{1, 2}, {3, 2}, {2, 4}, {2, 5}}), 2);
}

TEST(Scc, AlreadyStronglyConnected) {
  EXPECT_EQ(MinEdgesToStronglyConnect(1, {}), 0);
  EXPECT_EQ(MinEdgesToStronglyConnect(1, {{1, 1}}), 0);
  EXPECT_EQ(MinEdgesToStronglyConnect(3, {{1, 2}, {2, 3}, {3, 1}}), 0);
}

TEST(Scc, DisconnectedVertices) {
  EXPECT_EQ(MinEdgesToStronglyConnect(2, {}), 2);
  EXPECT_EQ(MinEdgesToStronglyConnect(5, {}), 5);
}

TEST(Scc, ThreeSccsChainWithIsolated) {
  const std::vector<Edge> edges = {{1, 2}, {2, 1}, {3, 4},
                                   {4, 3}, {2, 3}, {4, 5}};
  EXPECT_EQ(MinEdgesToStronglyConnect(6, edges), 2);
}

TEST(Scc, DuplicateEdgesAndSelfLoops) {
  const std::vector<Edge> edges = {{1, 1}, {1, 2}, {1, 2}, {2, 2}, {2, 3}};
  EXPECT_EQ(MinEdgesToStronglyConnect(3, edges), 1);
}

TEST(Scc, LongChainNoStackOverflow) {
  constexpr int kVertices = 100000;
  std::vector<Edge> edges;
  edges.reserve(kVertices - 1);
  for (int i = 1; i < kVertices; ++i) {
    edges.push_back({i, i + 1});
  }
  EXPECT_EQ(MinEdgesToStronglyConnect(kVertices, edges), 1);
}

TEST(Scc, InvalidInputThrows) {
  EXPECT_THROW(MinEdgesToStronglyConnect(0, {}), std::invalid_argument);
  EXPECT_THROW(MinEdgesToStronglyConnect(2, {{0, 1}}), std::invalid_argument);
  EXPECT_THROW(MinEdgesToStronglyConnect(2, {{1, 3}}), std::invalid_argument);
}

}  // namespace
}  // namespace task_02