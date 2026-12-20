#include "network_analysis.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "graph_trace.hpp"

namespace task_03 {
namespace {

struct AdjEdge {
  int to;
  int id;
};

struct Frame {
  int vertex;
  int parent;
  int parent_edge_id;
  std::size_t next_edge;
  int children;
};

}  // namespace

CriticalElements FindCriticalElements(int n, const std::vector<Edge>& edges,
                                      graph_trace::Recorder* trace) {
  if (n < 1) {
    throw std::invalid_argument("n must be positive");
  }

  const bool record = trace != nullptr && trace->IsEnabled();
  if (record) {
    trace->Graph(n, /*directed=*/false, /*first=*/1);
  }

  std::vector<std::vector<AdjEdge>> adj(n + 1);
  for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
    const auto [u, v] = edges[i];
    if (u < 1 || u > n || v < 1 || v > n) {
      throw std::invalid_argument("vertex index out of range");
    }
    if (record) {
      trace->AddEdge(i, u, v);
    }
    if (u == v) {
      continue;  // Петли не влияют на связность.
    }
    adj[u].push_back({v, i});
    adj[v].push_back({u, i});
  }

  std::vector<int> tin(n + 1, 0);
  std::vector<int> low(n + 1, 0);
  std::vector<bool> is_cut(n + 1, false);
  std::vector<std::pair<int, int>> bridges;
  int timer = 0;

  std::vector<Frame> stack;
  for (int start = 1; start <= n; ++start) {
    if (tin[start] != 0) {
      continue;
    }

    tin[start] = low[start] = ++timer;
    stack.push_back({start, 0, -1, 0, 0});
    if (record) {
      trace->Node(start, "active");
      trace->Value(start, "tin", tin[start]);
      trace->Value(start, "low", low[start]);
      trace->Step("Старт DFS из вершины " + std::to_string(start));
    }

    while (!stack.empty()) {
      const int u = stack.back().vertex;
      const int parent = stack.back().parent;
      std::size_t& edge_idx = stack.back().next_edge;

      if (edge_idx < adj[u].size()) {
        const auto [v, edge_id] = adj[u][edge_idx++];
        if (v == parent) {
          continue;
        }

        if (tin[v] == 0) {
          ++stack.back().children;
          tin[v] = low[v] = ++timer;
          stack.push_back({v, u, edge_id, 0, 0});
          if (record) {
            trace->Edge(edge_id, "tree");
            trace->Node(v, "active");
            trace->Value(v, "tin", tin[v]);
            trace->Value(v, "low", low[v]);
            trace->Step("Переход по ребру дерева " + std::to_string(u) + " - " +
                        std::to_string(v));
          }
        } else {
          low[u] = std::min(low[u], tin[v]);
          if (record && tin[v] < tin[u]) {
            trace->Edge(edge_id, "back");
            trace->Value(u, "low", low[u]);
            trace->Step("Обратное ребро " + std::to_string(u) + " - " +
                        std::to_string(v));
          }
        }
        continue;
      }

      // Все рёбра вершины u обработаны: возвращаемся к родителю.
      const Frame finished = stack.back();
      stack.pop_back();

      if (finished.parent == 0) {
        if (finished.children > 1) {
          is_cut[u] = true;
        }
      } else {
        const int p = finished.parent;
        low[p] = std::min(low[p], low[u]);
        if (p != start && low[u] >= tin[p]) {
          is_cut[p] = true;
        }
        if (low[u] > tin[p]) {
          bridges.push_back({std::min(p, u), std::max(p, u)});
          if (record) {
            trace->Edge(finished.parent_edge_id, "bridge");
          }
        }
        if (record) {
          trace->Value(p, "low", low[p]);
        }
      }

      if (record) {
        trace->Node(u, is_cut[u] ? "cut" : "done");
        trace->Step("Выход из вершины " + std::to_string(u));
      }
    }
  }

  CriticalElements result;
  for (int v = 1; v <= n; ++v) {
    if (is_cut[v]) {
      result.articulation_points.push_back(v);
    }
  }
  std::sort(bridges.begin(), bridges.end());
  result.bridges = std::move(bridges);

  if (record) {
    trace->Step("Найдено точек сочленения: " +
                std::to_string(result.articulation_points.size()) +
                ", мостов: " + std::to_string(result.bridges.size()));
  }
  return result;
}

}  // namespace task_03