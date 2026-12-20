#include "topo_sort.hpp"

#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

#include "graph_trace.hpp"

namespace task_01 {
namespace {

enum class Color { kWhite, kGray, kBlack };

struct Edge {
  int to;
  int id;
};

struct Frame {
  int vertex;
  std::size_t next_edge;
};

}  // namespace

std::optional<std::vector<int>> FindInstallOrder(
    int n, const std::vector<Dependency>& dependencies,
    const std::shared_ptr<graph_trace::Recorder>& trace) {
  if (n < 1) {
    throw std::invalid_argument("n must be positive");
  }

  const bool record = trace && trace->IsEnabled();
  if (record) {
    trace->Graph(n, /*directed=*/true, /*first=*/0);
  }

  std::vector<std::vector<Edge>> adj(n);
  for (int i = 0; i < static_cast<int>(dependencies.size()); ++i) {
    const auto [from, to] = dependencies[i];
    if (from < 0 || from >= n || to < 0 || to >= n) {
      throw std::invalid_argument("vertex index out of range");
    }
    if (record) {
      trace->AddEdge(i, from, to);
    }
    adj[from].push_back({to, i});
  }

  std::vector<Color> color(n, Color::kWhite);
  std::vector<int> order;
  order.reserve(n);

  // Явный стек вместо рекурсии, чтобы не словить stack overflow при n = 2e5.
  std::vector<Frame> stack;

  for (int start = 0; start < n; ++start) {
    if (color[start] != Color::kWhite) {
      continue;
    }

    color[start] = Color::kGray;
    stack.push_back({start, 0});
    if (record) {
      trace->Node(start, "active");
      trace->Step("Вход в вершину " + std::to_string(start));
    }

    while (!stack.empty()) {
      const int u = stack.back().vertex;
      std::size_t& edge_idx = stack.back().next_edge;

      if (edge_idx == adj[u].size()) {
        color[u] = Color::kBlack;
        order.push_back(u);
        stack.pop_back();
        if (record) {
          trace->Node(u, "done");
          trace->Step("Выход из вершины " + std::to_string(u));
        }
        continue;
      }

      const auto [v, edge_id] = adj[u][edge_idx++];
      if (color[v] == Color::kGray) {
        if (record) {
          trace->Edge(edge_id, "back");
          trace->Step("Цикл: обратное ребро " + std::to_string(u) + " -> " +
                      std::to_string(v));
        }
        return std::nullopt;
      }

      if (color[v] == Color::kWhite) {
        color[v] = Color::kGray;
        stack.push_back({v, 0});
        if (record) {
          trace->Edge(edge_id, "tree");
          trace->Node(v, "active");
          trace->Step("Переход " + std::to_string(u) + " -> " +
                      std::to_string(v));
        }
      } else if (record) {
        trace->Edge(edge_id, "non_tree");
      }
    }
  }

  if (record) {
    trace->Step("Порядок установки найден");
  }
  return order;
}

}  // namespace task_01