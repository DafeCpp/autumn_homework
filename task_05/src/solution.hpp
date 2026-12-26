#pragma once

#include <algorithm>
#include <utility>
#include <vector>

#include "dsu.hpp"
struct Edge {
  int u, v, weight;
  bool used = false;
  Edge(int u, int v, int w) : u(u), v(v), weight(w) {}
};

inline void DfsMaxEdge(int s, int prev, int curr,
                       const std::vector<std::vector<std::pair<int, int>>>& adj,
                       std::vector<int>& parent_edge,
                       std::vector<int>& best_edge_on_path,
                       const std::vector<Edge>& mst) {
  if (curr != s && prev != s) {
    best_edge_on_path[curr] = best_edge_on_path[prev];
    if (best_edge_on_path[curr] == -1 ||
        mst[parent_edge[curr]].weight > mst[best_edge_on_path[curr]].weight) {
      best_edge_on_path[curr] = parent_edge[curr];
    }
  }

  for (const auto& [next_node, edge_idx] : adj[curr]) {
    if (next_node == prev) continue;
    parent_edge[next_node] = edge_idx;
    DfsMaxEdge(s, curr, next_node, adj, parent_edge, best_edge_on_path, mst);
  }
}

inline long long SolveDegreeConstrainedMST(int n, int s, int d,
                                           const std::vector<Edge>& raw_edges) {
  if (n == 1) {
    return 0;
  }
  s--;

  std::vector<Edge> edges_from_s;
  std::vector<Edge> other_edges;

  for (const auto& e : raw_edges) {
    int u = e.u - 1;
    int v = e.v - 1;
    if (u == v) continue;
    if (u == s) {
      edges_from_s.emplace_back(u, v, e.weight);
    } else if (v == s) {
      edges_from_s.emplace_back(v, u, e.weight);
    } else {
      other_edges.emplace_back(u, v, e.weight);
    }
  }

  std::sort(other_edges.begin(), other_edges.end(),
            [](const Edge& a, const Edge& b) { return a.weight < b.weight; });
  std::sort(edges_from_s.begin(), edges_from_s.end(),
            [](const Edge& a, const Edge& b) { return a.weight < b.weight; });

  long long tree_weight = 0;
  std::vector<Edge> mst;
  DSU my_dsu(n);

  for (const Edge& edge : other_edges) {
    if (my_dsu.unite(edge.u, edge.v)) {
      tree_weight += edge.weight;
      mst.push_back(edge);
    }
  }

  int deg_s = 0;
  for (Edge& edge : edges_from_s) {
    if (my_dsu.unite(edge.u, edge.v)) {
      tree_weight += edge.weight;
      mst.push_back(edge);
      deg_s++;
      edge.used = true;
    }
  }

  if (static_cast<int>(mst.size()) != n - 1 || deg_s > d) {
    return -1;
  }

  while (deg_s < d) {
    std::vector<std::vector<std::pair<int, int>>> adj(n);
    for (int i = 0; i < static_cast<int>(mst.size()); i++) {
      adj[mst[i].u].push_back({mst[i].v, i});
      adj[mst[i].v].push_back({mst[i].u, i});
    }

    std::vector<int> parent_edge(n, -1);
    std::vector<int> best_edge_on_path(n, -1);
    DfsMaxEdge(s, -1, s, adj, parent_edge, best_edge_on_path, mst);

    int best_gain = 0;
    int best_s_idx = -1;
    int best_mst_idx = -1;

    for (int j = 0; j < static_cast<int>(edges_from_s.size()); j++) {
      if (edges_from_s[j].used) continue;

      int target_v = edges_from_s[j].v;
      int heavy_edge_idx = best_edge_on_path[target_v];

      if (heavy_edge_idx != -1) {
        int gain = mst[heavy_edge_idx].weight - edges_from_s[j].weight;
        if (gain > best_gain) {
          best_gain = gain;
          best_s_idx = j;
          best_mst_idx = heavy_edge_idx;
        }
      }
    }

    if (best_gain <= 0) {
      break;
    }

    tree_weight -= best_gain;
    mst[best_mst_idx] = edges_from_s[best_s_idx];
    edges_from_s[best_s_idx].used = true;
    deg_s++;
  }

  return tree_weight;
}
