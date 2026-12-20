#include <gtest/gtest.h>

#include <stdexcept>
#include <utility>
#include <vector>

#include "lca.hpp"

namespace task_08 {
namespace {

TEST(LcaSolver, SingleVertex) {
  LcaSolver solver(1, {});
  EXPECT_EQ(solver.Query(1, 1), 1);
}

TEST(LcaSolver, BalancedBinaryTree) {
  const std::vector<std::pair<int, int>> edges = {{1, 2}, {1, 3}, {2, 4},
                                                  {2, 5}, {3, 6}, {3, 7}};
  LcaSolver solver(7, edges, /*root=*/1);

  EXPECT_EQ(solver.Query(4, 5), 2);
  EXPECT_EQ(solver.Query(4, 6), 1);
  EXPECT_EQ(solver.Query(4, 2), 2);
  EXPECT_EQ(solver.Query(2, 4), 2);
  EXPECT_EQ(solver.Query(6, 7), 3);
  EXPECT_EQ(solver.Query(5, 5), 5);
}

TEST(LcaSolver, CustomRoot) {
  const std::vector<std::pair<int, int>> edges = {{1, 2}, {2, 3}, {2, 4}};
  LcaSolver solver(4, edges, /*root=*/2);

  EXPECT_EQ(solver.Query(1, 3), 2);
  EXPECT_EQ(solver.Query(3, 4), 2);
  EXPECT_EQ(solver.Query(1, 4), 2);
}

TEST(LcaSolver, DeepChainDoesNotOverflowStack) {
  constexpr int kN = 100000;
  std::vector<std::pair<int, int>> edges;
  edges.reserve(static_cast<std::size_t>(kN - 1));
  for (int i = 1; i < kN; ++i) {
    edges.push_back({i, i + 1});
  }
  LcaSolver solver(kN, edges, /*root=*/1);

  EXPECT_EQ(solver.Query(kN, kN - 1), kN - 1);
  EXPECT_EQ(solver.Query(50000, kN), 50000);
  EXPECT_EQ(solver.Query(1, kN), 1);
}

TEST(LcaSolver, InvalidInputThrows) {
  EXPECT_THROW(LcaSolver(0, {}), std::invalid_argument);
  EXPECT_THROW(LcaSolver(3, {{1, 2}}), std::invalid_argument);
  EXPECT_THROW(LcaSolver(3, {{1, 2}, {2, 1}}), std::invalid_argument);

  LcaSolver solver(3, {{1, 2}, {2, 3}});
  EXPECT_THROW(solver.Query(0, 1), std::out_of_range);
  EXPECT_THROW(solver.Query(1, 4), std::out_of_range);
}

}  // namespace
}  // namespace task_08