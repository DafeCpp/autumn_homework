#include <cstdint>
#include <iostream>
#include <vector>

#include "johnson.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int m = 0;
  if (!(std::cin >> n >> m) || n < 1 || m < 0) {
    return 1;
  }

  std::vector<task_04::Edge> edges(m);
  for (auto& edge : edges) {
    if (!(std::cin >> edge.from >> edge.to >> edge.weight) || edge.from < 1 ||
        edge.from > n || edge.to < 1 || edge.to > n) {
      return 1;
    }
  }

  const auto matrix = task_04::JohnsonAllPairsShortestPaths(n, edges);
  if (!matrix.has_value()) {
    std::cout << "NEGATIVE CYCLE\n";
    return 0;
  }

  for (int i = 1; i <= n; ++i) {
    for (int j = 1; j <= n; ++j) {
      if (j > 1) {
        std::cout << ' ';
      }
      if ((*matrix)[i][j] == task_04::kInf) {
        std::cout << "INF";
      } else {
        std::cout << (*matrix)[i][j];
      }
    }
    std::cout << '\n';
  }

  return 0;
}