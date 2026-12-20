#include "degree_mst.hpp"

#include <algorithm>
#include <limits>
#include <numeric>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace task_05 {
namespace {

constexpr int kInf = std::numeric_limits<int>::max();

class Dsu {
 public:
  explicit Dsu(int n) : parent_(n + 1), rank_(n + 1, 0) {
    std::iota(parent_.begin(), parent_.end(), 0);
  }

  int Find(int v) {
    if (parent_[v] == v) {
      return v;
    }
    return parent_[v] = Find(parent_[v]);
  }

  bool Unite(int a, int b) {
    a = Find(a);
    b = Find(b);
    if (a == b) {
      return false;
    }
    if (rank_[a] < rank_[b]) {
      std::swap(a, b);
    }
    parent_[b] = a;
    if (rank_[a] == rank_[b]) {
      ++rank_[a];
    }
    return true;
  }

 private:
  std::vector<int> parent_;
  std::vector<int> rank_;
};

struct TreeEdge {
  int u;
  int v;
  int weight;
  bool active;
};

}  // namespace

std::optional<int> FindDegreeConstrainedMst(int n, int s, int max_degree,
                                            const std::vector<Edge>& edges) {
  if (n < 1 || s < 1 || s > n || max_degree < 0 || max_degree >= n) {
    throw std::invalid_argument("invalid graph parameters");
  }
  for (const auto& edge : edges) {
    if (edge.u < 1 || edge.u > n || edge.v < 1 || edge.v > n) {
      throw std::invalid_argument("vertex index out of range");
    }
  }

  if (n == 1) {
    return 0;
  }
  if (max_degree == 0) {
    return std::nullopt;
  }

  // Для каждой вершины v != s храним самое дешёвое ребро (s, v), чтобы
  // сразу отсечь лишние кратные рёбра из s.
  std::vector<int> min_s_edge(n + 1, kInf);
  std::vector<Edge> other_edges;
  other_edges.reserve(edges.size());

  for (const auto& edge : edges) {
    if (edge.u == edge.v) {
      continue;  // Петли не могут входить в остовное дерево.
    }
    if (edge.u == s) {
      min_s_edge[edge.v] = std::min(min_s_edge[edge.v], edge.weight);
    } else if (edge.v == s) {
      min_s_edge[edge.u] = std::min(min_s_edge[edge.u], edge.weight);
    } else {
      other_edges.push_back(edge);
    }
  }

  // Шаг 1: минимальный остовный лес на V \ {s} алгоритмом Крускала.
  std::sort(other_edges.begin(), other_edges.end(),
            [](const Edge& a, const Edge& b) { return a.weight < b.weight; });

  Dsu dsu(n);
  std::vector<TreeEdge> tree_edges;
  tree_edges.reserve(n - 1);
  int total_weight = 0;

  for (const auto& edge : other_edges) {
    if (dsu.Unite(edge.u, edge.v)) {
      tree_edges.push_back({edge.u, edge.v, edge.weight, true});
      total_weight += edge.weight;
    }
  }

  // Шаг 2: для каждой компоненты связности ищем минимальное ребро из s.
  std::vector<int> best_vertex(n + 1, -1);
  for (int v = 1; v <= n; ++v) {
    if (v == s || min_s_edge[v] == kInf) {
      continue;
    }
    const int root = dsu.Find(v);
    if (best_vertex[root] == -1 ||
        min_s_edge[v] < min_s_edge[best_vertex[root]]) {
      best_vertex[root] = v;
    }
  }

  std::vector<bool> connected_to_s(n + 1, false);
  int deg_s = 0;
  for (int v = 1; v <= n; ++v) {
    if (v == s || dsu.Find(v) != v) {
      continue;
    }
    if (best_vertex[v] == -1) {
      return std::nullopt;  // Компонента не связана с вершиной s.
    }
    const int target = best_vertex[v];
    tree_edges.push_back({s, target, min_s_edge[target], true});
    total_weight += min_s_edge[target];
    connected_to_s[target] = true;
    ++deg_s;
  }

  if (deg_s > max_degree) {
    return std::nullopt;
  }

  // Шаг 3: пока deg_s < max_degree, пытаемся улучшить вес заменой одного ребра.
  while (deg_s < max_degree) {
    std::vector<std::vector<std::pair<int, int>>> adj(n + 1);
    for (int i = 0; i < static_cast<int>(tree_edges.size()); ++i) {
      if (!tree_edges[i].active) {
        continue;
      }
      adj[tree_edges[i].u].push_back({tree_edges[i].v, i});
      adj[tree_edges[i].v].push_back({tree_edges[i].u, i});
    }

    // max_edge_idx[v] — индекс самого тяжёлого ребра на пути s..v в дереве,
    // не инцидентного самой вершине s.
    std::vector<int> max_edge_idx(n + 1, -1);
    std::vector<bool> visited(n + 1, false);
    std::queue<int> q;
    visited[s] = true;
    q.push(s);

    while (!q.empty()) {
      const int u = q.front();
      q.pop();
      for (const auto& [v, edge_idx] : adj[u]) {
        if (visited[v]) {
          continue;
        }
        visited[v] = true;
        if (u == s) {
          max_edge_idx[v] = -1;
        } else {
          const int prev = max_edge_idx[u];
          if (prev == -1 ||
              tree_edges[edge_idx].weight > tree_edges[prev].weight) {
            max_edge_idx[v] = edge_idx;
          } else {
            max_edge_idx[v] = prev;
          }
        }
        q.push(v);
      }
    }

    int best_delta = 0;
    int best_v = -1;
    for (int v = 1; v <= n; ++v) {
      if (v == s || connected_to_s[v] || min_s_edge[v] == kInf ||
          max_edge_idx[v] == -1) {
        continue;
      }
      const int delta = min_s_edge[v] - tree_edges[max_edge_idx[v]].weight;
      if (delta < best_delta) {
        best_delta = delta;
        best_v = v;
      }
    }

    if (best_v == -1) {
      break;
    }

    tree_edges[max_edge_idx[best_v]].active = false;
    tree_edges.push_back({s, best_v, min_s_edge[best_v], true});
    connected_to_s[best_v] = true;
    total_weight += best_delta;
    ++deg_s;
  }

  return total_weight;
}

}  // namespace task_05