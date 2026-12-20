#include <iostream>
#include <vector>

#include "graph_trace.hpp"
#include "scc.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int m = 0;
  if (!(std::cin >> n >> m) || n < 1 || m < 0) {
    return 1;
  }

  std::vector<task_02::Edge> edges(m);
  for (auto& edge : edges) {
    if (!(std::cin >> edge.from >> edge.to) || edge.from < 1 || edge.from > n ||
        edge.to < 1 || edge.to > n) {
      return 1;
    }
  }

  graph_trace::Recorder trace;
  const int result = task_02::MinEdgesToStronglyConnect(n, edges, &trace);
  trace.Finish();

  std::cout << result << '\n';
  return 0;
}