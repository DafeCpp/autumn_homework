#include "lca.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

namespace task_08 {
namespace {

struct Frame {
  int vertex;
  int parent;
  std::size_t next_edge;
};

}  // namespace

LcaSolver::LcaSolver(int n, const std::vector<std::pair<int, int>>& edges,
                     int root)
    : n_(n), first_(n + 1, -1), depth_(n + 1, 0) {
  if (n < 1 || root < 1 || root > n) {
    throw std::invalid_argument("invalid vertex count or root");
  }
  if (edges.size() != static_cast<std::size_t>(n - 1)) {
    throw std::invalid_argument("tree must have exactly n - 1 edges");
  }

  std::vector<std::vector<int>> adj(n + 1);
  for (const auto& [u, v] : edges) {
    if (u < 1 || u > n || v < 1 || v > n) {
      throw std::invalid_argument("vertex index out of range");
    }
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  // Эйлеров обход на явном стеке, чтобы избежать stack overflow на бамбуке.
  euler_.reserve(static_cast<std::size_t>(2 * n - 1));
  std::vector<Frame> stack;
  stack.push_back({root, 0, 0});
  first_[root] = 0;
  euler_.push_back(root);

  while (!stack.empty()) {
    const int u = stack.back().vertex;
    const int parent = stack.back().parent;
    std::size_t& edge_idx = stack.back().next_edge;

    if (edge_idx < adj[u].size()) {
      const int v = adj[u][edge_idx++];
      if (v == parent) {
        continue;
      }
      if (first_[v] != -1) {
        throw std::invalid_argument("input graph contains a cycle");
      }
      depth_[v] = depth_[u] + 1;
      first_[v] = static_cast<int>(euler_.size());
      euler_.push_back(v);
      stack.push_back({v, u, 0});
      continue;
    }

    stack.pop_back();
    if (!stack.empty()) {
      euler_.push_back(parent);
    }
  }

  const int len = static_cast<int>(euler_.size());
  if (len != 2 * n - 1) {
    throw std::invalid_argument("input graph is not connected");
  }

  log2_.assign(static_cast<std::size_t>(len + 1), 0);
  for (int i = 2; i <= len; ++i) {
    log2_[i] = log2_[i >> 1] + 1;
  }

  const int max_k = log2_[len] + 1;
  st_.assign(static_cast<std::size_t>(max_k),
             std::vector<int>(static_cast<std::size_t>(len)));
  for (int i = 0; i < len; ++i) {
    st_[0][i] = i;
  }

  for (int k = 1; k < max_k; ++k) {
    const int half = 1 << (k - 1);
    const int limit = len - (1 << k) + 1;
    for (int i = 0; i < limit; ++i) {
      const int left_idx = st_[k - 1][i];
      const int right_idx = st_[k - 1][i + half];
      st_[k][i] = depth_[euler_[left_idx]] <= depth_[euler_[right_idx]]
                      ? left_idx
                      : right_idx;
    }
  }
}

int LcaSolver::Query(int u, int v) const {
  if (u < 1 || u > n_ || v < 1 || v > n_) {
    throw std::out_of_range("vertex index out of range");
  }

  int l = first_[u];
  int r = first_[v];
  if (l > r) {
    std::swap(l, r);
  }

  const int k = log2_[r - l + 1];
  const int left_idx = st_[k][l];
  const int right_idx = st_[k][r - (1 << k) + 1];
  return depth_[euler_[left_idx]] <= depth_[euler_[right_idx]]
             ? euler_[left_idx]
             : euler_[right_idx];
}

}  // namespace task_08