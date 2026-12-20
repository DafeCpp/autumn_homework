#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "max_flow.hpp"

namespace task_06 {
namespace {

TEST(MaxFlow, SimplePathAndParallelPipe) {
  // s=1, t=3: 1->2 (5), 2->3 (3), 1->3 (2) => поток 5.
  const std::vector<Pipe> pipes = {{1, 2, 5}, {2, 3, 3}, {1, 3, 2}};
  EXPECT_EQ(MaxFlow(3, 1, 3, pipes), 5);
  EXPECT_EQ(MaxFlowAutoEndpoints(3, pipes), 5);
}

TEST(MaxFlow, UsesReverseResidualEdge) {
  // Пример из лекции 10: без отмены потока по обратному ребру нашёлся бы 1.
  const std::vector<Pipe> pipes = {{1, 2, 1}, {1, 3, 1}, {2, 4, 1}, {2, 5, 1},
                                   {3, 4, 1}, {4, 6, 1}, {5, 6, 1}};
  EXPECT_EQ(MaxFlow(6, 1, 6, pipes), 2);
}

TEST(MaxFlow, ParallelAndOppositeEdges) {
  const std::vector<Pipe> pipes = {
      {1, 2, 3}, {1, 2, 4}, {2, 1, 2}, {2, 3, 5}, {1, 1, 10}};
  EXPECT_EQ(MaxFlow(3, 1, 3, pipes), 5);
}

TEST(MaxFlow, DisconnectedSinkGivesZero) {
  const std::vector<Pipe> pipes = {{1, 2, 10}, {3, 4, 10}};
  EXPECT_EQ(MaxFlow(4, 1, 4, pipes), 0);
}

TEST(MaxFlow, AutoDetectsNonTrivialSourceAndSink) {
  // Исток = 6 (in_degree = 0), сток = 3 (out_degree = 0).
  const std::vector<Pipe> pipes = {{6, 1, 10}, {6, 4, 5}, {1, 3, 7}, {4, 3, 8}};
  EXPECT_EQ(MaxFlowAutoEndpoints(6, pipes), 12);
}

TEST(MaxFlow, SingleVertex) { EXPECT_EQ(MaxFlowAutoEndpoints(1, {}), 0); }

TEST(MaxFlow, InvalidInputThrows) {
  EXPECT_THROW(MaxFlow(0, 1, 1, {}), std::invalid_argument);
  EXPECT_THROW(MaxFlow(2, 1, 2, {{1, 2, -5}}), std::invalid_argument);
  EXPECT_THROW(MaxFlow(2, 1, 3, {}), std::invalid_argument);
}

}  // namespace
}  // namespace task_06