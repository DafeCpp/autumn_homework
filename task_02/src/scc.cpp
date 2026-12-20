#include "scc.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <vector>

#include "graph_trace.hpp"

namespace task_02 {
namespace {

struct Frame {
  int vertex;
  std::size_t next_edge;
};

}  // namespace

int MinEdgesToStronglyConnect(int n, const std::vector<Edge>& edges,
                              graph_trace::Recorder* trace) {
  if (n < 1) {
    throw std::invalid_argument("n must be positive");
  }

  const bool record = trace != nullptr && trace->IsEnabled();
  if (record) {
    trace->Graph(n, /*directed=*/true, /*first=*/1);
  }

  std::vector<std::vector<int>> adj(n + 1);
  std::vector<std::vector<int>> rev_adj(n + 1);

  for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
    const auto [from, to] = edges[i];
    if (from < 1 || from > n || to < 1 || to > n) {
      throw std::invalid_argument("vertex index out of range");
    }
    if (record) {
      trace->AddEdge(i, from, to);
    }
    adj[from].push_back(to);
    rev_adj[to].push_back(from);
  }

  // Первый проход Косарайю: порядок выхода вершин в исходном графе.
  std::vector<bool> visited(n + 1, false);
  std::vector<int> order;
  order.reserve(n);
  std::vector<Frame> stack;

  for (int start = 1; start <= n; ++start) {
    if (visited[start]) {
      continue;
    }
    visited[start] = true;
    stack.push_back({start, 0});

    while (!stack.empty()) {
      const int u = stack.back().vertex;
      std::size_t& edge_idx = stack.back().next_edge;

      if (edge_idx == adj[u].size()) {
        order.push_back(u);
        stack.pop_back();
        continue;
      }

      const int v = adj[u][edge_idx++];
      if (!visited[v]) {
        visited[v] = true;
        stack.push_back({v, 0});
      }
    }
  }

  // Второй проход Косарайю: выделение КСС в транспонированном графе.
  std::vector<int> comp(n + 1, -1);
  int comp_count = 0;
  std::vector<int> dfs_stack;

  for (auto it = order.rbegin(); it != order.rend(); ++it) {
    const int start = *it;
    if (comp[start] != -1) {
      continue;
    }

    comp[start] = comp_count;
    dfs_stack.push_back(start);

    while (!dfs_stack.empty()) {
      const int u = dfs_stack.back();
      dfs_stack.pop_back();

      if (record) {
        trace->Node(u, "done");
        trace->Value(u, "scc", comp_count);
      }

      for (const int v : rev_adj[u]) {
        if (comp[v] == -1) {
          comp[v] = comp_count;
          dfs_stack.push_back(v);
        }
      }
    }

    if (record) {
      trace->Step("Выделена КСС #" + std::to_string(comp_count));
    }
    ++comp_count;
  }

  if (comp_count <= 1) {
    if (record) {
      trace->Step("Граф уже сильно связный: добавлять рёбра не нужно");
    }
    return 0;
  }

  std::vector<bool> has_in(comp_count, false);
  std::vector<bool> has_out(comp_count, false);

  for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
    const int cu = comp[edges[i].from];
    const int cv = comp[edges[i].to];
    if (cu != cv) {
      has_out[cu] = true;
      has_in[cv] = true;
      if (record) {
        trace->Edge(i, "tree");
      }
    }
  }

  int sources = 0;
  int sinks = 0;
  for (int c = 0; c < comp_count; ++c) {
    if (!has_in[c]) {
      ++sources;
    }
    if (!has_out[c]) {
      ++sinks;
    }
  }

  const int answer = std::max(sources, sinks);
  if (record) {
    trace->Step("КСС: " + std::to_string(comp_count) + ", истоков: " +
                std::to_string(sources) + ", стоков: " + std::to_string(sinks) +
                ", ответ: " + std::to_string(answer));
  }
  return answer;
}

}  // namespace task_02