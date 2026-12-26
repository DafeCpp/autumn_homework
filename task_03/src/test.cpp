#include <gtest/gtest.h>

#include <algorithm>
#include <utility>
#include <vector>

#include "my_graph.hpp"

std::pair<std::vector<int>, std::vector<std::pair<int, int>>>
FindVulnerabilities(int n, const std::vector<std::pair<int, int>>& raw_edges) {
  std::vector<std::pair<int, int>> clean_edges;
  clean_edges.reserve(raw_edges.size());

  for (auto [u, v] : raw_edges) {
    --u;
    --v;
    if (u == v) {
      continue;  // игнорируем петли
    }
    if (u > v) {
      std::swap(u, v);
    }
    clean_edges.emplace_back(u, v);
  }

  std::sort(clean_edges.begin(), clean_edges.end());
  clean_edges.erase(std::unique(clean_edges.begin(), clean_edges.end()),
                    clean_edges.end());

  std::vector<std::vector<int>> adj(n);
  for (const auto& [u, v] : clean_edges) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  Graph g(adj);
  std::vector<int> is_cut(n, 0);
  std::vector<std::pair<int, int>> bridges;
  g.BridgeFull(is_cut, bridges);

  std::vector<int> cut_vertices;
  for (int i = 0; i < n; ++i) {
    if (is_cut[i] == 1) {
      cut_vertices.push_back(i + 1);
    }
  }

  for (auto& [u, v] : bridges) {
    if (u > v) {
      std::swap(u, v);
    }
    ++u;
    ++v;
  }
  std::sort(bridges.begin(), bridges.end());

  return {cut_vertices, bridges};
}

TEST(NetworkVulnerabilitiesTest, SampleSingleEdge) {
  auto [cuts, bridges] = FindVulnerabilities(2, {{1, 2}});

  EXPECT_TRUE(cuts.empty());
  std::vector<std::pair<int, int>> expected_bridges = {{1, 2}};
  EXPECT_EQ(bridges, expected_bridges);
}

TEST(NetworkVulnerabilitiesTest, SimpleChain) {
  auto [cuts, bridges] = FindVulnerabilities(4, {{1, 2}, {2, 3}, {3, 4}});

  std::vector<int> expected_cuts = {2, 3};
  std::vector<std::pair<int, int>> expected_bridges = {{1, 2}, {2, 3}, {3, 4}};

  EXPECT_EQ(cuts, expected_cuts);
  EXPECT_EQ(bridges, expected_bridges);
}

TEST(NetworkVulnerabilitiesTest, CycleNoVulnerabilities) {
  auto [cuts, bridges] =
      FindVulnerabilities(4, {{1, 2}, {2, 3}, {3, 4}, {4, 1}});

  EXPECT_TRUE(cuts.empty());
  EXPECT_TRUE(bridges.empty());
}

TEST(NetworkVulnerabilitiesTest, BowtieCutVertexWithoutBridges) {
  auto [cuts, bridges] =
      FindVulnerabilities(5, {{1, 2}, {2, 3}, {3, 1}, {3, 4}, {4, 5}, {5, 3}});

  std::vector<int> expected_cuts = {3};
  EXPECT_EQ(cuts, expected_cuts);
  EXPECT_TRUE(bridges.empty());
}

TEST(NetworkVulnerabilitiesTest, StarGraph) {
  auto [cuts, bridges] =
      FindVulnerabilities(5, {{1, 2}, {1, 3}, {1, 4}, {1, 5}});

  std::vector<int> expected_cuts = {1};
  std::vector<std::pair<int, int>> expected_bridges = {
      {1, 2}, {1, 3}, {1, 4}, {1, 5}};

  EXPECT_EQ(cuts, expected_cuts);
  EXPECT_EQ(bridges, expected_bridges);
}

TEST(NetworkVulnerabilitiesTest, DisconnectedComponents) {
  auto [cuts, bridges] =
      FindVulnerabilities(6, {{1, 2}, {2, 3}, {3, 1}, {4, 5}, {5, 6}});

  std::vector<int> expected_cuts = {5};
  std::vector<std::pair<int, int>> expected_bridges = {{4, 5}, {5, 6}};

  EXPECT_EQ(cuts, expected_cuts);
  EXPECT_EQ(bridges, expected_bridges);
}

TEST(NetworkVulnerabilitiesTest, LoopsAndMultiEdgesIgnored) {
  auto [cuts, bridges] =
      FindVulnerabilities(3, {{1, 1}, {2, 2}, {1, 2}, {2, 1}, {2, 3}});

  std::vector<int> expected_cuts = {2};
  std::vector<std::pair<int, int>> expected_bridges = {{1, 2}, {2, 3}};

  EXPECT_EQ(cuts, expected_cuts);
  EXPECT_EQ(bridges, expected_bridges);
}

TEST(NetworkVulnerabilitiesTest, IsolatedVertices) {
  auto [cuts, bridges] = FindVulnerabilities(4, {});

  EXPECT_TRUE(cuts.empty());
  EXPECT_TRUE(bridges.empty());
}
