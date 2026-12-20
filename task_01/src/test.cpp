#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "topo_sort.hpp"

namespace task_01 {
namespace {

bool IsValidOrder(int n, const std::vector<Dependency>& deps,
                  const std::vector<int>& order) {
  if (static_cast<int>(order.size()) != n) {
    return false;
  }
  std::vector<int> pos(n, -1);
  for (int i = 0; i < n; ++i) {
    const int v = order[i];
    if (v < 0 || v >= n || pos[v] != -1) {
      return false;
    }
    pos[v] = i;
  }
  for (const auto& [from, to] : deps) {
    if (pos[to] >= pos[from]) {
      return false;
    }
  }
  return true;
}

TEST(TopoSort, ExampleChain) {
  const std::vector<Dependency> deps = {{0, 1}, {1, 2}};
  const auto order = FindInstallOrder(3, deps);
  ASSERT_TRUE(order.has_value());
  EXPECT_EQ(*order, (std::vector<int>{2, 1, 0}));
}

TEST(TopoSort, ExampleCycle) {
  const std::vector<Dependency> deps = {{0, 1}, {1, 2}, {2, 0}, {3, 1}};
  EXPECT_FALSE(FindInstallOrder(4, deps).has_value());
}

TEST(TopoSort, SelfLoopIsCycle) {
  EXPECT_FALSE(FindInstallOrder(1, {{0, 0}}).has_value());
}

TEST(TopoSort, IsolatedVertices) {
  const auto order = FindInstallOrder(4, {});
  ASSERT_TRUE(order.has_value());
  EXPECT_TRUE(IsValidOrder(4, {}, *order));
}

TEST(TopoSort, DiamondAndDisconnectedComponents) {
  const std::vector<Dependency> deps = {{0, 1}, {0, 2}, {1, 3}, {2, 3}, {4, 5}};
  const auto order = FindInstallOrder(6, deps);
  ASSERT_TRUE(order.has_value());
  EXPECT_TRUE(IsValidOrder(6, deps, *order));
}

TEST(TopoSort, DuplicateDependencies) {
  const std::vector<Dependency> deps = {{0, 1}, {0, 1}, {1, 2}};
  const auto order = FindInstallOrder(3, deps);
  ASSERT_TRUE(order.has_value());
  EXPECT_TRUE(IsValidOrder(3, deps, *order));
}

TEST(TopoSort, DeepChainDoesNotOverflowStack) {
  constexpr int kVertices = 100000;
  std::vector<Dependency> deps;
  deps.reserve(kVertices - 1);
  for (int i = 0; i < kVertices - 1; ++i) {
    deps.push_back({i, i + 1});
  }
  const auto order = FindInstallOrder(kVertices, deps);
  ASSERT_TRUE(order.has_value());
  EXPECT_TRUE(IsValidOrder(kVertices, deps, *order));
}

TEST(TopoSort, InvalidInputThrows) {
  EXPECT_THROW(FindInstallOrder(0, {}), std::invalid_argument);
  EXPECT_THROW(FindInstallOrder(2, {{0, 2}}), std::invalid_argument);
  EXPECT_THROW(FindInstallOrder(2, {{-1, 0}}), std::invalid_argument);
}

}  // namespace
}  // namespace task_01