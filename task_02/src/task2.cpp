#include "task2.hpp"

#include <algorithm>

namespace {

void dfs1(int v, const std::vector<std::vector<int>>& graph,
          std::vector<char>& used, std::vector<int>& order) {
  used[v] = true;

  for (int to : graph[v]) {
    if (!used[to]) {
      dfs1(to, graph, used, order);
    }
  }

  order.push_back(v);
}

void dfs2(int v, const std::vector<std::vector<int>>& reversed,
          std::vector<int>& component, int id) {
  component[v] = id;

  for (int to : reversed[v]) {
    if (component[to] == -1) {
      dfs2(to, reversed, component, id);
    }
  }
}

}  // namespace

int solve(int n, const std::vector<std::vector<int>>& graph) {
  std::vector<std::vector<int>> reversed(n + 1);
  for (int a = 1; a <= n; ++a) {
    for (int b : graph[a]) {
      reversed[b].push_back(a);  // построение реверснутого графа
    }
  }

  std::vector<char> used(n + 1, false);
  std::vector<int> order;
  order.reserve(n);

  for (int v = 1; v <= n; ++v) {
    if (!used[v]) {
      dfs1(v, graph, used, order);
    }
  }

  std::vector<int> component(n + 1, -1);
  int count = 0;

  for (auto it = order.rbegin(); it != order.rend(); ++it) {
    int v = *it;
    if (component[v] == -1) {
      dfs2(v, reversed, component, count);
      ++count;
    }
  }

  if (count == 1) {
    return 0;
  }

  std::vector<char> has_in(count, false);
  std::vector<char> has_out(count, false);

  for (int v = 1; v <= n; ++v) {
    for (int to : graph[v]) {
      int from = component[v];
      int dest = component[to];

      if (from != dest) {
        has_out[from] = true;
        has_in[dest] = true;
      }
    }
  }

  int sources = 0;
  int sinks = 0;

  for (int id = 0; id < count; ++id) {
    if (!has_in[id]) {
      ++sources;
    }
    if (!has_out[id]) {
      ++sinks;
    }
  }

  return std::max(sources, sinks);
}
