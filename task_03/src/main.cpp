#include <iostream>
#include <vector>

#include "graph_trace.hpp"
#include "network_analysis.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int m = 0;
  if (!(std::cin >> n >> m) || n < 1 || m < 0) {
    return 1;
  }

  std::vector<task_03::Edge> edges(m);
  for (auto& edge : edges) {
    if (!(std::cin >> edge.u >> edge.v) || edge.u < 1 || edge.u > n ||
        edge.v < 1 || edge.v > n) {
      return 1;
    }
  }

  graph_trace::Recorder trace;
  const auto result = task_03::FindCriticalElements(n, edges, &trace);
  trace.Finish();

  std::cout << result.articulation_points.size() << '\n';
  if (result.articulation_points.empty()) {
    std::cout << "-\n";
  } else {
    for (std::size_t i = 0; i < result.articulation_points.size(); ++i) {
      if (i > 0) {
        std::cout << ' ';
      }
      std::cout << result.articulation_points[i];
    }
    std::cout << '\n';
  }

  std::cout << result.bridges.size() << '\n';
  if (result.bridges.empty()) {
    std::cout << "-\n";
  } else {
    for (std::size_t i = 0; i < result.bridges.size(); ++i) {
      if (i > 0) {
        std::cout << "; ";
      }
      std::cout << result.bridges[i].first << ' ' << result.bridges[i].second;
    }
    std::cout << '\n';
  }

  return 0;
}