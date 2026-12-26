#pragma once

#include <cstdint>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

struct Edge {
  int from;
  int to;
  int64_t weight;
};

constexpr int64_t kInf = std::numeric_limits<int64_t>::max() / 4;
// Johnson возвращает false, если есть отрицательный цикл, в противном случае -
// заполняет dist по-новому
inline bool Johnson(int n, const std::vector<Edge>& edges,
                    std::vector<std::vector<int64_t>>& dist) {
  int q = n;
  std::vector<Edge> fb_edges = edges;
  fb_edges.reserve(edges.size() + n);
  for (int v = 0; v < n; ++v) {
    fb_edges.push_back({q, v, 0});
  }

  // Форд-Беллман с фиктивной вершиной
  std::vector<int64_t> h(n + 1, kInf);
  h[q] = 0;

  for (int iter = 0; iter <= n; ++iter) {
    bool changed = false;
    for (const auto& edge : fb_edges) {
      if (h[edge.from] != kInf && h[edge.from] + edge.weight < h[edge.to]) {
        h[edge.to] = h[edge.from] + edge.weight;
        changed = true;
        if (iter == n) {
          return false;
        }
      }
    }
    if (!changed) {
      break;
    }
  }

  // Новый список смежности
  std::vector<std::vector<std::pair<int, int64_t>>> adj(n);
  for (const auto& edge : edges) {
    int64_t new_weight = edge.weight + h[edge.from] - h[edge.to];
    adj[edge.from].emplace_back(edge.to, new_weight);
  }

  // Дейкстра
  dist.assign(n, std::vector<int64_t>(n, kInf));

  using State = std::pair<int64_t, int>;
  for (int start = 0; start < n; ++start) {
    std::vector<int64_t> d_prime(n, kInf);
    d_prime[start] = 0;

    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
    pq.emplace(0, start);

    while (!pq.empty()) {
      auto [du, u] = pq.top();
      pq.pop();

      if (du != d_prime[u]) {
        continue;
      }

      for (const auto& [v, w_prime] : adj[u]) {
        if (du + w_prime < d_prime[v]) {
          d_prime[v] = du + w_prime;
          pq.emplace(d_prime[v], v);
        }
      }
    }

    for (int v = 0; v < n; ++v) {
      if (d_prime[v] != kInf) {
        dist[start][v] = d_prime[v] - h[start] + h[v];
      }
    }
  }

  return true;
}
