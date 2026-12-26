#pragma once

#include <algorithm>
#include <cmath>
#include <vector>

class LCATree {
  int n;
  int max_log;
  std::vector<std::vector<int>> adj;
  std::vector<std::vector<int>> up;
  std::vector<int> depth;

  void Dfs(int v, int p, int d) {
    depth[v] = d;
    up[v][0] = p;

    for (int k = 1; k <= max_log; k++) {
      int mid_ancestor = up[v][k - 1];
      up[v][k] = up[mid_ancestor][k - 1];
    }

    for (int to : adj[v]) {
      if (to != p) {
        Dfs(to, v, d + 1);
      }
    }
  }

 public:
  explicit LCATree(int n) : n(n), adj(n), depth(n, 0) {
    max_log = (n > 1) ? static_cast<int>(std::log2(n)) + 1 : 1;
    up.assign(n, std::vector<int>(max_log + 1, 0));
  }

  void AddEdge(int u, int v) {
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  void Build(int root = 0) { Dfs(root, root, 0); }

  int GetLCA(int u, int v) const {
    if (depth[u] < depth[v]) {
      std::swap(u, v);
    }

    int diff = depth[u] - depth[v];
    for (int k = max_log; k >= 0; k--) {
      if ((diff >> k) & 1) {
        u = up[u][k];
      }
    }

    if (u == v) {
      return u;
    }

    for (int k = max_log; k >= 0; k--) {
      if (up[u][k] != up[v][k]) {
        u = up[u][k];
        v = up[v][k];
      }
    }

    return up[u][0];
  }
};
